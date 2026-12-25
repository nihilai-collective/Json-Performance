# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the Clang 24.0.0 compiler).  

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
* **simdjson (reflection):** Not in this run, since this toolchain does not support P2996 static reflection yet.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. The Partial tests always use two-stage parsing.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4096.88 | 0.173827 | 23.6114ms | 905 | 30 | 4.02299 | 210.667 | 0 | 0.52663 | 1(Win) | true |
| Glaze | 2249.13 | 0.963275 | 42.945ms | 905 | 4890 | 66815.7 | 383.738 | 0.580306 | 1.02404 | 2(Loss) | true |
| simdjson (ondemand) | 519.37 | 0.0456814 | 159.97ms | 905 | 40 | 23.0506 | 1661.78 | 0.0968778 | 4.69414 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2876.2 | 0.116739 | 33.4732ms | 905 | 80 | 9.81709 | 300.075 | 0.0333139 | 0.786699 | 1(Win) | true |
| Glaze | 199.739 | 0.029822 | 421.833ms | 905 | 160 | 265.685 | 4321.02 | 0.196519 | 12.3191 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4290.7 | 0.203233 | 33.8221ms | 905 | 80 | 13.3696 | 201.15 | 0.0621041 | 0.501561 | 1(Win) | true |
| Glaze | 1083.15 | 0.0563766 | 86.0619ms | 905 | 160 | 32.2877 | 796.819 | 0.0493908 | 2.2115 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1376.65 | 0.0865339 | 125.619ms | 1811 | 30 | 35.3575 | 1254.57 | 0.238556 | 1.76151 | 1(Win) | true |
| Glaze | 1006.44 | 0.0524937 | 174.74ms | 1811 | 40 | 32.459 | 1716.05 | 0.130943 | 2.42617 | 2(Loss) | true |
| simdjson (ondemand) | 417.245 | 0.133891 | 424.278ms | 1811 | 30 | 921.459 | 4139.3 | 0.123361 | 5.89856 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 434.586 | 0.153146 | 480.313ms | 1997 | 4890 | 220255 | 4382.3 | 0.534487 | 5.66347 | 1(Win) | true |
| Glaze | 286.745 | 0.265256 | 600.977ms | 1798 | 80 | 20128.4 | 5979.9 | 0.0857773 | 8.59489 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1236.53 | 0.0233561 | 162.249ms | 1997 | 320 | 41.4091 | 1540.18 | 0.045834 | 1.9694 | 1(Win) | true |
| Glaze | 616.669 | 0.153114 | 290.44ms | 1798 | 160 | 2900.18 | 2780.59 | 0.0816589 | 3.97846 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2132 | 0.0396358 | 62.2737ms | 1313 | 640 | 34.6824 | 587.323 | 0.0290065 | 1.11081 | 1(Win) | true |
| Glaze | 1081.44 | 0.0523127 | 119.188ms | 1313 | 80 | 29.3513 | 1157.88 | 0.0756266 | 2.23925 | 2(Loss) | true |
| simdjson (ondemand) | 383.2 | 0.0380905 | 334.245ms | 1313 | 40 | 61.9686 | 3267.68 | 0.197522 | 6.40979 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1246.18 | 0.167953 | 104.851ms | 1313 | 160 | 455.688 | 1004.81 | 0.0186637 | 1.93444 | 1(Win) | true |
| Glaze | 284.634 | 0.124155 | 441.086ms | 1313 | 160 | 4773.14 | 4399.25 | 0.13059 | 8.64595 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2508.86 | 0.0334937 | 57.1298ms | 1313 | 640 | 17.8848 | 499.102 | 0.0830305 | 0.936004 | 1(Win) | true |
| Glaze | 1088.63 | 0.372855 | 123.797ms | 1313 | 2560 | 47086 | 1150.23 | 0.165287 | 2.20094 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1857.06 | 0.100941 | 219.626ms | 4215 | 30 | 143.22 | 2164.57 | 0.00153993 | 1.31816 | 1(Win) | true |
| Glaze | 1159.91 | 0.108044 | 348.135ms | 4215 | 30 | 420.599 | 3465.57 | 0.105915 | 2.11924 | 2(Loss) | true |
| simdjson (ondemand) | 892.474 | 0.234306 | 459.792ms | 4215 | 1280 | 142555 | 4504.04 | 0.24695 | 2.7578 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3394.8 | 0.294048 | 121.18ms | 4215 | 2560 | 31034.6 | 1184.09 | 0.043268 | 0.713427 | 1(Win) | true |
| Glaze | 1546.99 | 0.0417936 | 261.288ms | 4215 | 40 | 47.1737 | 2598.43 | 0.151282 | 1.58419 | 2(Loss) | true |
| simdjson (ondemand) | 1022.36 | 0.20178 | 393.792ms | 4215 | 2560 | 161131 | 3931.8 | 0.027284 | 2.40367 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3650.03 | 0.219025 | 132.357ms | 4215 | 4890 | 28451.1 | 1101.29 | 0.0319104 | 0.661571 | 1(Win) | true |
| Glaze | 852.389 | 0.178557 | 466.308ms | 4215 | 40 | 2836.18 | 4715.85 | 0.20079 | 2.88883 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8538.55 | 0.0844166 | 54.3306ms | 4215 | 160 | 25.2698 | 470.775 | 0.143586 | 0.273818 | 1(Win) | true |
| Glaze | 2461.6 | 0.0983159 | 174.842ms | 4215 | 40 | 103.102 | 1632.97 | 0.0515685 | 0.989395 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2082.93 | 0.189033 | 58.7181ms | 1213 | 40 | 44.0865 | 555.375 | 0.0225023 | 1.1338 | 1(Win) | true |
| Glaze | 1147.87 | 0.0391396 | 103.368ms | 1213 | 320 | 49.7872 | 1007.78 | 0.000930267 | 2.1031 | 2(Loss) | true |
| simdjson (ondemand) | 374.929 | 0.0376721 | 317.597ms | 1213 | 40 | 54.041 | 3085.4 | 0.0615424 | 6.52995 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1246.19 | 0.0663567 | 96.2797ms | 1213 | 80 | 30.3538 | 928.275 | 0.0943498 | 1.92954 | 1(Win) | true |
| Glaze | 253.688 | 0.114994 | 457.792ms | 1213 | 4890 | 134457 | 4559.96 | 0.2646 | 9.69752 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2429.46 | 0.0293319 | 55.0684ms | 1213 | 1280 | 24.9686 | 476.159 | 0.00639846 | 0.961897 | 1(Win) | true |
| Glaze | 1008.4 | 0.400004 | 122.359ms | 1213 | 320 | 6738.07 | 1147.17 | 0.220866 | 2.39771 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1818.3 | 0.179922 | 4963.14ms | 94653 | 640 | 5.10607e+06 | 49644.2 | 0.0633405 | 1.36087 | 1(Win) | true |
| Jsonifier (two-stage) | 1674.91 | 0.204373 | 5461.21ms | 94653 | 320 | 3.88223e+06 | 53894.3 | 0.313676 | 1.47742 | 2(Loss) | true |
| Glaze | 1470.76 | 0.0965931 | 6254.1ms | 94653 | 1280 | 4.49873e+06 | 61375.3 | 0.0366768 | 1.68263 | 3(Loss) | true |
| simdjson (ondemand) | 1422.55 | 0.123907 | 6387.49ms | 94653 | 2560 | 1.5826e+07 | 63455.4 | 0.241257 | 1.73968 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2754.84 | 0.034439 | 4625.78ms | 94653 | 30 | 3820.33 | 32767.1 | 0.0579513 | 0.897998 | 1(Win) | true |
| Jsonifier (two-stage) | 2492.92 | 0.268043 | 5062.14ms | 94653 | 160 | 1.50724e+06 | 36209.8 | 0.372196 | 0.992401 | 2(Loss) | true |
| Glaze | 1996.02 | 0.0647361 | 5875.78ms | 94653 | 4890 | 4.19124e+06 | 45224.2 | 0.0325615 | 1.23967 | 3(Loss) | true |
| simdjson (ondemand) | 1924.64 | 0.161945 | 5919.3ms | 94653 | 1280 | 7.38438e+06 | 46901.3 | 0.128974 | 1.28565 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21763.2 | 0.0297009 | 424.18ms | 94653 | 40 | 60.7051 | 4147.75 | 0.0188822 | 0.11306 | 1(Win) | true |
| Glaze | 5572.98 | 0.136415 | 1619.89ms | 94653 | 2560 | 1.24984e+06 | 16197.5 | 0.0477902 | 0.443549 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21134 | 0.0414386 | 419.455ms | 94653 | 40 | 125.307 | 4271.23 | 0.324729 | 0.116452 | 1(Win) | true |
| Glaze | 6207.41 | 0.0441831 | 1479.18ms | 94653 | 40 | 1651.28 | 14542 | 0.0137552 | 0.398178 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2088.11 | 0.0867426 | 5737.76ms | 124597 | 640 | 1.55938e+06 | 56905.4 | 0.0672621 | 1.18511 | 1(Win) | true |
| Jsonifier (two-stage) | 1887.92 | 0.158561 | 6453.7ms | 124597 | 320 | 3.18705e+06 | 62939.5 | 0.31031 | 1.31081 | 2(Loss) | true |
| simdjson (ondemand) | 1815.76 | 0.0728577 | 6638.32ms | 124597 | 4890 | 1.11162e+07 | 65440.7 | 0.0784268 | 1.36296 | 3(Loss) | true |
| Glaze | 1709.22 | 0.0650816 | 6984.84ms | 124597 | 2560 | 5.24055e+06 | 69520.1 | 0.064961 | 1.44795 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2964.31 | 0.0828845 | 5347.93ms | 124597 | 1280 | 1.41295e+06 | 40085.2 | 0.0907484 | 0.834677 | 1(Win) | true |
| Jsonifier (two-stage) | 2582.33 | 0.100991 | 5949.81ms | 124597 | 1280 | 2.7642e+06 | 46014.7 | 0.0125655 | 0.958184 | 2(Loss) | true |
| simdjson (ondemand) | 2496.38 | 0.13527 | 6018.24ms | 124597 | 320 | 1.32662e+06 | 47599 | 0.0137195 | 0.991206 | 3(Loss) | true |
| Glaze | 2244.13 | 0.158276 | 6576.38ms | 124597 | 160 | 1.12375e+06 | 52949.3 | 0.00156992 | 1.1027 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19709.2 | 0.0352984 | 657.218ms | 136037 | 40 | 215.946 | 6582.45 | 0.00227884 | 0.125152 | 1(Win) | true |
| Glaze | 6244.62 | 0.0738471 | 2097.89ms | 136076 | 4890 | 1.15167e+06 | 20781.4 | 0.0421287 | 0.395975 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19843.8 | 0.210261 | 655.207ms | 136037 | 1280 | 241874 | 6537.8 | 0.193361 | 0.12428 | 1(Win) | true |
| Glaze | 6546.23 | 0.332072 | 1927.3ms | 136076 | 80 | 346685 | 19824 | 0.280562 | 0.377694 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 928.422 | 0.101416 | 7381.88ms | 2251027 | 40 | 2.1996e+08 | 2.31225e+06 | 0.0646003 | 2.66664 | 1(Win) | true |
| Jsonifier (two-stage) | 923.01 | 0.0440189 | 7249.07ms | 2251027 | 80 | 8.38526e+07 | 2.32581e+06 | 0.0682469 | 2.68225 | 2(Loss) | true |
| Glaze | 787.474 | 0.0476258 | 8519.59ms | 2251027 | 80 | 1.34854e+08 | 2.72612e+06 | 0.0663943 | 3.14394 | 3(Loss) | true |
| simdjson (ondemand) | 783.09 | 0.0419923 | 8565.38ms | 2251027 | 40 | 5.30075e+07 | 2.74138e+06 | 0.0343471 | 3.16154 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1123.64 | 0.0684567 | 7222.41ms | 2251027 | 160 | 2.73689e+08 | 1.91053e+06 | 0.376508 | 2.20333 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1111.7 | 0.943674 | 7314.79ms | 2251027 | 40 | 1.32829e+10 | 1.93105e+06 | 0.0476984 | 2.22701 | 1(Tie) | true |
| Glaze | 945.388 | 0.034026 | 8515.5ms | 2251027 | 30 | 1.79096e+07 | 2.27076e+06 | 0.427538 | 2.61879 | 3(Loss) | true |
| simdjson (ondemand) | 942.038 | 0.0525504 | 8477.13ms | 2251027 | 80 | 1.14727e+08 | 2.27883e+06 | 0.0649092 | 2.62809 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1683.63 | 0.122822 | 7463.74ms | 2090326 | 160 | 3.38382e+08 | 1.18404e+06 | 1.02537 | 1.47047 | 1(Win) | true |
| Glaze | 1035.13 | 0.0238945 | 6055.65ms | 2090234 | 30 | 6.35217e+06 | 1.92576e+06 | 0.240672 | 2.39174 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1707.28 | 0.0675046 | 7449.48ms | 2090326 | 40 | 2.4851e+07 | 1.16764e+06 | 0.0424887 | 1.4501 | 1(Win) | true |
| Glaze | 1013.04 | 0.132456 | 6001.52ms | 2090234 | 40 | 2.71728e+08 | 1.96773e+06 | 0.467798 | 2.44386 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1986.07 | 0.364508 | 8087.78ms | 5373214 | 30 | 2.65347e+09 | 2.58012e+06 | 0.213157 | 1.24657 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1980.94 | 0.0904196 | 8165.45ms | 5373214 | 30 | 1.64125e+08 | 2.58681e+06 | 0.199567 | 1.2498 | 1(Tie) | true |
| simdjson (ondemand) | 1762.14 | 0.0435155 | 9091.97ms | 5373214 | 160 | 2.5621e+08 | 2.90799e+06 | 0.324493 | 1.40498 | 3(Loss) | true |
| Glaze | 1613.47 | 0.0637043 | 9920.36ms | 5373214 | 40 | 1.63735e+08 | 3.17594e+06 | 0.067396 | 1.53444 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2351.78 | 0.0300065 | 8071.67ms | 5373214 | 160 | 6.83953e+07 | 2.1789e+06 | 0.03664 | 1.05272 | 1(Win) | true |
| Jsonifier (two-stage) | 2311.32 | 0.234219 | 8058.35ms | 5373214 | 160 | 4.31431e+09 | 2.21704e+06 | 1.51184 | 1.07115 | 2(Loss) | true |
| simdjson (ondemand) | 2110.91 | 0.0642382 | 8929.93ms | 5373214 | 80 | 1.94538e+08 | 2.42752e+06 | 0.168664 | 1.17284 | 3(Loss) | true |
| Glaze | 1882.2 | 0.0486281 | 9854.79ms | 5373214 | 80 | 1.40218e+08 | 2.72251e+06 | 0.0896983 | 1.31537 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4776.16 | 0.0911137 | 8455.94ms | 6661989 | 40 | 5.87595e+07 | 1.33023e+06 | 0.0920759 | 0.518353 | 1(Win) | true |
| Glaze | 3339.45 | 0.0749731 | 5931.26ms | 6661897 | 30 | 6.10348e+07 | 1.90249e+06 | 0.0753019 | 0.741365 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4822.01 | 0.0766527 | 8566.86ms | 6661989 | 30 | 3.06004e+07 | 1.31758e+06 | 0.0828874 | 0.513423 | 1(Win) | true |
| Glaze | 3585.31 | 0.0475956 | 5514.95ms | 6661897 | 80 | 5.69073e+07 | 1.77203e+06 | 0.163735 | 0.690521 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2029.92 | 0.42336 | 5982.12ms | 500299 | 30 | 2.9706e+07 | 235045 | 0.0538188 | 1.21945 | 1(Win) | true |
| Jsonifier (two-stage) | 1754.67 | 0.181149 | 7015.61ms | 500299 | 80 | 1.94102e+07 | 271916 | 0.546172 | 1.41073 | 2(Loss) | true |
| Glaze | 1439.01 | 0.142956 | 8534.22ms | 500299 | 160 | 3.59466e+07 | 331564 | 0.224369 | 1.72029 | 3(Loss) | true |
| simdjson (ondemand) | 1368.53 | 0.193162 | 8882.31ms | 500299 | 30 | 1.36056e+07 | 348640 | 0.184782 | 1.8088 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2560.6 | 0.285659 | 5738.75ms | 500299 | 30 | 8.49949e+06 | 186332 | 0.221439 | 0.966734 | 1(Win) | true |
| Jsonifier (two-stage) | 2075.05 | 0.544384 | 6591.23ms | 500299 | 30 | 4.70038e+07 | 229933 | 0.0346308 | 1.19296 | 2(Loss) | true |
| Glaze | 1659.58 | 0.0994141 | 8179.36ms | 500299 | 160 | 1.30701e+07 | 287496 | 0.0114167 | 1.49168 | 3(Loss) | true |
| simdjson (ondemand) | 1644.84 | 0.143954 | 8117.84ms | 500299 | 320 | 5.57969e+07 | 290073 | 0.292484 | 1.50504 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9786.44 | 0.237543 | 4956.16ms | 500299 | 160 | 2.14592e+06 | 48753.4 | 0.0644027 | 0.252838 | 1(Win) | true |
| Glaze | 3914.49 | 0.151885 | 6276ms | 500299 | 320 | 1.0967e+07 | 121886 | 0.0463146 | 0.632265 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9751.79 | 0.256971 | 4797.91ms | 500299 | 160 | 2.52917e+06 | 48926.6 | 0.355643 | 0.253707 | 1(Win) | true |
| Glaze | 4044.37 | 0.0769468 | 6039.61ms | 500299 | 2560 | 2.1095e+07 | 117972 | 0.139906 | 0.612012 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3573.39 | 0.0771926 | 7814ms | 1151920 | 640 | 3.60424e+07 | 307427 | 0.0163882 | 0.69273 | 1(Win) | true |
| Jsonifier | 3476.26 | 0.060134 | 8029.67ms | 1151920 | 1280 | 4.62243e+07 | 316017 | 0.207168 | 0.712115 | 2(Loss) | true |
| simdjson (ondemand) | 2818.36 | 0.0475328 | 9850.37ms | 1151920 | 1280 | 4.39389e+07 | 389786 | 0.193278 | 0.878353 | 3(Loss) | true |
| Glaze | 2465.01 | 0.178475 | 5734.18ms | 1151920 | 640 | 4.04895e+08 | 445659 | 0.00392836 | 1.00429 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4270.69 | 0.112436 | 7509.38ms | 1151920 | 320 | 2.67675e+07 | 257232 | 0.340948 | 0.579644 | 1(Win) | true |
| Jsonifier | 4106.13 | 0.264506 | 7735.98ms | 1151920 | 640 | 3.20501e+08 | 267540 | 0.121559 | 0.602892 | 2(Loss) | true |
| simdjson (ondemand) | 3452.64 | 0.0679357 | 9008.19ms | 1151920 | 1280 | 5.98067e+07 | 318179 | 0.216487 | 0.717004 | 3(Loss) | true |
| Glaze | 2610.7 | 0.101243 | 5791.2ms | 1151920 | 160 | 2.90389e+07 | 420790 | 0.213418 | 0.948169 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13784.6 | 0.0530177 | 5116.9ms | 1439562 | 2560 | 7.13762e+06 | 99594.5 | 0.0529493 | 0.17954 | 1(Win) | true |
| Glaze | 5165.43 | 0.063999 | 6928.04ms | 1439584 | 1280 | 3.70354e+07 | 265785 | 0.0159185 | 0.479225 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15852.4 | 0.113223 | 8567.92ms | 1439562 | 1280 | 1.23068e+07 | 86603.5 | 0.171413 | 0.156122 | 1(Win) | true |
| Glaze | 6158.96 | 0.108783 | 5871.44ms | 1439584 | 160 | 9.40815e+06 | 222910 | 0.0364953 | 0.401927 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2306.2 | 0.396318 | 2392.93ms | 56369 | 80 | 682754 | 23310 | 0.102426 | 1.07235 | 1(Win) | true |
| Jsonifier (two-stage) | 1974.96 | 0.282599 | 2699.38ms | 56369 | 320 | 1.89346e+06 | 27219.6 | 0.0653971 | 1.25155 | 2(Loss) | true |
| Glaze | 1650.22 | 0.136646 | 3285.83ms | 56369 | 640 | 1.26815e+06 | 32576 | 0.0740937 | 1.49904 | 3(Loss) | true |
| simdjson (ondemand) | 1439.36 | 0.0855257 | 3734.56ms | 56369 | 2560 | 2.61202e+06 | 37348.3 | 0.310306 | 1.71878 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3021.05 | 0.0934979 | 2206.81ms | 56369 | 2560 | 708614 | 17794.4 | 0.0057979 | 0.818253 | 1(Win) | true |
| Jsonifier (two-stage) | 2684.19 | 0.148618 | 2402.13ms | 56369 | 640 | 566993 | 20027.5 | 0.0399375 | 0.92103 | 2(Loss) | true |
| Glaze | 2110.27 | 0.216542 | 2893.15ms | 56369 | 640 | 1.94746e+06 | 25474.3 | 0.169485 | 1.17202 | 3(Loss) | true |
| simdjson (ondemand) | 1783.8 | 0.0761828 | 3331.13ms | 56369 | 2560 | 1.3494e+06 | 30136.6 | 0.650666 | 1.38669 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16065 | 0.0547572 | 337.845ms | 56369 | 40 | 134.295 | 3346.25 | 0.116185 | 0.152912 | 1(Win) | true |
| Glaze | 3777.91 | 0.127932 | 1439.35ms | 56369 | 2560 | 848351 | 14229.5 | 0.309448 | 0.6541 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16359.6 | 0.171807 | 332.443ms | 56369 | 2560 | 81594.4 | 3286 | 0.0826095 | 0.150143 | 1(Win) | true |
| Glaze | 4001.96 | 0.136279 | 1314.75ms | 56369 | 1280 | 428946 | 13432.8 | 0.267567 | 0.617404 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2784.33 | 0.0590489 | 2836.58ms | 83958 | 4890 | 1.40999e+06 | 28756.9 | 0.18677 | 0.888334 | 1(Win) | true |
| Jsonifier (two-stage) | 2632.38 | 0.302071 | 2990.2ms | 83958 | 320 | 2.70142e+06 | 30416.8 | 0.0354371 | 0.939654 | 2(Loss) | true |
| simdjson (ondemand) | 2091.31 | 0.105294 | 3726.88ms | 83958 | 1280 | 2.08017e+06 | 38286.3 | 0.229361 | 1.18299 | 3(Loss) | true |
| Glaze | 1958 | 0.0781355 | 4144.23ms | 83958 | 2560 | 2.61358e+06 | 40893 | 0.421741 | 1.26347 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3618.23 | 0.107369 | 2591.17ms | 83958 | 2560 | 1.44521e+06 | 22129.2 | 0.0228506 | 0.683426 | 1(Win) | true |
| Jsonifier (two-stage) | 3429.97 | 0.294717 | 2761.97ms | 83958 | 80 | 378655 | 23343.8 | 0.107942 | 0.720985 | 2(Loss) | true |
| simdjson (ondemand) | 2463.7 | 0.325437 | 3517.74ms | 83958 | 320 | 3.57957e+06 | 32499.3 | 0.268657 | 1.00407 | 3(Loss) | true |
| Glaze | 2407.87 | 0.0947192 | 3673.88ms | 83958 | 1280 | 1.26983e+06 | 33252.9 | 0.111228 | 1.02742 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18657.8 | 0.0515005 | 492.812ms | 94370 | 30 | 185.137 | 4823.63 | 0.0553139 | 0.132013 | 1(Win) | true |
| Glaze | 3327.16 | 0.519195 | 2664.6ms | 94370 | 40 | 788937 | 27049.6 | 0.206845 | 0.74335 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19097.9 | 0.04894 | 491.79ms | 94370 | 30 | 159.568 | 4712.47 | 0.0134377 | 0.128938 | 1(Win) | true |
| Glaze | 3660.54 | 0.258095 | 2486.72ms | 94370 | 160 | 644257 | 24586.1 | 0.197197 | 0.675636 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1908.91 | 0.0931472 | 2631.26ms | 53331 | 2560 | 1.57677e+06 | 26643.7 | 0.15245 | 1.2956 | 1(Win) | true |
| Jsonifier (two-stage) | 1774.39 | 0.0797551 | 2907.54ms | 53331 | 4890 | 2.55557e+06 | 28663.6 | 0.514783 | 1.39399 | 2(Loss) | true |
| simdjson (ondemand) | 1577.11 | 0.206695 | 3273.83ms | 53331 | 640 | 2.84365e+06 | 32249.1 | 0.0285633 | 1.56853 | 3(Loss) | true |
| Glaze | 1417.53 | 0.161883 | 3569.25ms | 53331 | 640 | 2.15913e+06 | 35879.7 | 0.361364 | 1.74524 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2768.75 | 0.138525 | 2378.34ms | 53331 | 2560 | 1.65763e+06 | 18369.4 | 0.13839 | 0.89293 | 1(Win) | true |
| Jsonifier (two-stage) | 2383.84 | 0.122946 | 2726.5ms | 53331 | 1280 | 880735 | 21335.5 | 0.0302039 | 1.03724 | 2(Loss) | true |
| simdjson (ondemand) | 2020.74 | 0.191204 | 3121.39ms | 53331 | 320 | 741108 | 25169.2 | 0.0782462 | 1.22392 | 3(Loss) | true |
| Glaze | 1864.97 | 0.44441 | 3398.28ms | 53331 | 160 | 2.35019e+06 | 27271.4 | 0.302309 | 1.32626 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17621.1 | 0.175819 | 319.917ms | 58581 | 4890 | 151945 | 3170.47 | 0.0936724 | 0.13937 | 1(Win) | true |
| Glaze | 6022.53 | 0.0922733 | 935.606ms | 58581 | 4890 | 358275 | 9276.37 | 0.197778 | 0.409944 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18166.6 | 0.0671906 | 312.45ms | 58581 | 80 | 341.563 | 3075.26 | 0.00203231 | 0.135159 | 1(Win) | true |
| Glaze | 6770.51 | 0.126386 | 834.78ms | 58581 | 4890 | 531840 | 8251.55 | 0.0296458 | 0.364455 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2252.9 | 0.0870698 | 2775.67ms | 65103 | 2560 | 1.47399e+06 | 27558.7 | 0.0633685 | 1.0978 | 1(Win) | true |
| Jsonifier | 2224.16 | 0.138581 | 2855.48ms | 65103 | 2560 | 3.83105e+06 | 27914.8 | 0.202184 | 1.1121 | 2(Loss) | true |
| simdjson (ondemand) | 1914.28 | 0.0818458 | 3246.97ms | 65103 | 4890 | 3.44584e+06 | 32433.7 | 0.0406102 | 1.29228 | 3(Loss) | true |
| Glaze | 1619 | 0.26478 | 3896.24ms | 65103 | 640 | 6.59868e+06 | 38349 | 0.364658 | 1.52819 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3028.21 | 0.115424 | 2508.14ms | 65103 | 2560 | 1.43371e+06 | 20502.9 | 0.220846 | 0.816548 | 1(Win) | true |
| Jsonifier (two-stage) | 2928.87 | 0.0552132 | 2576.51ms | 65103 | 4890 | 669879 | 21198.3 | 0.0355061 | 0.844238 | 2(Loss) | true |
| simdjson (ondemand) | 2422.25 | 0.111546 | 3107.03ms | 65103 | 2560 | 2.09272e+06 | 25632 | 0.0917938 | 1.02107 | 3(Loss) | true |
| Glaze | 2024.34 | 0.0890133 | 3656.25ms | 65103 | 2560 | 1.90803e+06 | 30670.3 | 0.0451208 | 1.22197 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17061.9 | 0.0676518 | 476.132ms | 78778 | 30 | 266.217 | 4403.3 | 0.143625 | 0.144313 | 1(Win) | true |
| Glaze | 5260.36 | 0.0733096 | 1441.71ms | 78778 | 4890 | 536055 | 14282 | 0.201903 | 0.4698 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17272.8 | 0.0687588 | 440.156ms | 78778 | 30 | 268.326 | 4349.53 | 0.0291304 | 0.142444 | 1(Win) | true |
| Glaze | 5907.08 | 0.132759 | 1309.79ms | 78778 | 2560 | 729843 | 12718.4 | 0.176572 | 0.418266 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2309.77 | 0.109366 | 498.632ms | 11812 | 30 | 853.482 | 4877.03 | 0.0478204 | 1.06616 | 1(Win) | true |
| Jsonifier (two-stage) | 1966.03 | 0.298113 | 592.852ms | 11812 | 1280 | 373455 | 5729.71 | 0.544737 | 1.25346 | 2(Loss) | true |
| Glaze | 1664.98 | 0.0983646 | 684.219ms | 11812 | 4890 | 216578 | 6765.72 | 0.0368507 | 1.48132 | 3(Loss) | true |
| simdjson (ondemand) | 1292.73 | 0.184855 | 872.943ms | 11812 | 2560 | 664257 | 8713.99 | 0.552262 | 1.90936 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2509.42 | 0.0388884 | 491.369ms | 11812 | 80 | 243.797 | 4489 | 0.46495 | 0.980772 | 1(Win) | true |
| Jsonifier (two-stage) | 2091.99 | 0.045452 | 595.356ms | 11812 | 80 | 479.209 | 5384.74 | 0.181434 | 1.17701 | 2(Loss) | true |
| Glaze | 1793.07 | 0.259299 | 665.521ms | 11812 | 640 | 169837 | 6282.4 | 0.0812202 | 1.37494 | 3(Loss) | true |
| simdjson (ondemand) | 1411.47 | 0.358204 | 862.287ms | 11812 | 320 | 261527 | 7980.92 | 0.178163 | 1.74829 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11967.1 | 0.0960583 | 96.8328ms | 11812 | 80 | 65.4074 | 941.312 | 0.0650264 | 0.200874 | 1(Win) | true |
| Glaze | 2948.28 | 0.200063 | 390.41ms | 11812 | 30 | 1752.92 | 3820.8 | 0.15331 | 0.834084 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12659.2 | 0.0952671 | 93.4193ms | 11812 | 40 | 28.7462 | 889.85 | 0.095613 | 0.189784 | 1(Win) | true |
| Glaze | 3092.81 | 0.291755 | 354.868ms | 11812 | 40 | 4516.86 | 3642.25 | 0.0480703 | 0.794444 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3545.3 | 0.0994771 | 678.395ms | 25388 | 4890 | 225687 | 6829.29 | 0.265098 | 0.695588 | 1(Win) | true |
| Jsonifier (two-stage) | 3417.81 | 0.0374184 | 722.955ms | 25388 | 30 | 210.792 | 7084.03 | 0.373115 | 0.721481 | 2(Loss) | true |
| simdjson (ondemand) | 2699.29 | 0.122508 | 905.002ms | 25388 | 4890 | 590463 | 8969.72 | 0.0562284 | 0.914579 | 3(Loss) | true |
| Glaze | 2410.13 | 0.0348434 | 1001.57ms | 25388 | 40 | 490.092 | 10045.9 | 0.117985 | 1.02444 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3813.18 | 0.116135 | 662.493ms | 25388 | 30 | 1631.29 | 6349.53 | 0.319733 | 0.646412 | 1(Win) | true |
| Jsonifier (two-stage) | 3493 | 0.0469274 | 723.78ms | 25388 | 40 | 423.228 | 6931.55 | 0.142861 | 0.705964 | 2(Loss) | true |
| simdjson (ondemand) | 2903.34 | 0.0696685 | 916.13ms | 25388 | 30 | 1012.64 | 8339.33 | 0.0555291 | 0.84994 | 3(Loss) | true |
| Glaze | 2558.23 | 0.0289466 | 977.132ms | 25388 | 40 | 300.215 | 9464.3 | 0.568025 | 0.965009 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17193.9 | 0.0571239 | 177.487ms | 31235 | 80 | 78.3538 | 1732.47 | 0.110989 | 0.141714 | 1(Win) | true |
| Glaze | 5047.62 | 0.0717044 | 590.051ms | 31235 | 40 | 716.246 | 5901.4 | 0.160672 | 0.488281 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17757.3 | 0.0321292 | 171.071ms | 31235 | 160 | 46.4779 | 1677.51 | 0.17654 | 0.137147 | 1(Win) | true |
| Glaze | 5633.92 | 0.0442648 | 536.457ms | 31235 | 80 | 438.196 | 5287.26 | 0.0848018 | 0.437308 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2800.73 | 0.0922488 | 3696.61ms | 108313 | 1280 | 1.48166e+06 | 36881.5 | 0.0557288 | 0.883363 | 1(Win) | true |
| Jsonifier (two-stage) | 2687.12 | 0.0799189 | 3936.14ms | 108313 | 4890 | 4.61525e+06 | 38440.9 | 0.0794782 | 0.920717 | 2(Loss) | true |
| simdjson (ondemand) | 1670.2 | 0.0958109 | 6067.6ms | 108313 | 640 | 2.24715e+06 | 61845.9 | 0.0413659 | 1.48169 | 3(Loss) | true |
| Glaze | 1637.24 | 0.263373 | 6234.98ms | 108313 | 320 | 8.83541e+06 | 63091 | 0.120054 | 1.51151 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3246.69 | 0.162255 | 3382.03ms | 108313 | 320 | 852754 | 31815.6 | 0.022498 | 0.761941 | 1(Win) | true |
| Jsonifier (two-stage) | 2901.75 | 0.14856 | 3678.32ms | 108313 | 640 | 1.78987e+06 | 35597.5 | 0.160152 | 0.852544 | 2(Loss) | true |
| simdjson (ondemand) | 1887.29 | 0.0603759 | 5682.18ms | 108313 | 2560 | 2.79545e+06 | 54732.1 | 0.169169 | 1.31121 | 3(Loss) | true |
| Glaze | 1752.85 | 0.232514 | 5819.01ms | 108313 | 160 | 3.00392e+06 | 58929.9 | 0.275628 | 1.41179 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16540.6 | 0.169574 | 632.819ms | 108313 | 2560 | 287092 | 6244.97 | 0.0715462 | 0.149063 | 1(Win) | true |
| Glaze | 3810.1 | 0.048542 | 2735.02ms | 108313 | 4890 | 846900 | 27110.9 | 0.0111925 | 0.649186 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16726.9 | 0.146047 | 623.719ms | 108313 | 2560 | 208234 | 6175.39 | 0.0830861 | 0.1474 | 1(Win) | true |
| Glaze | 3951.17 | 0.0560885 | 2620.47ms | 108313 | 4890 | 1.0514e+06 | 26143 | 0.0637471 | 0.625981 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3994.56 | 0.239839 | 4390.14ms | 183677 | 320 | 3.53966e+06 | 43851.6 | 0.0262464 | 0.619419 | 1(Win) | true |
| Jsonifier (two-stage) | 3945.11 | 0.0701753 | 4510.06ms | 183677 | 2560 | 2.48542e+06 | 44401.3 | 0.675394 | 0.627187 | 2(Loss) | true |
| simdjson (ondemand) | 2659.71 | 0.281874 | 6493.93ms | 183677 | 160 | 5.51405e+06 | 65859.7 | 0.0886232 | 0.93046 | 3(Loss) | true |
| Glaze | 2252.16 | 0.0737069 | 7862.37ms | 183677 | 1280 | 4.20665e+06 | 77777.7 | 0.119852 | 1.09893 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4438.58 | 0.116077 | 4116.06ms | 183677 | 640 | 1.34305e+06 | 39464.9 | 0.013317 | 0.557427 | 1(Win) | true |
| Jsonifier (two-stage) | 4170.69 | 0.0853529 | 4351.21ms | 183677 | 4890 | 6.28405e+06 | 41999.8 | 0.230121 | 0.593216 | 2(Loss) | true |
| simdjson (ondemand) | 2867.9 | 0.12316 | 6183.41ms | 183677 | 640 | 3.62159e+06 | 61078.9 | 0.0885798 | 0.862902 | 3(Loss) | true |
| Glaze | 2378.71 | 0.0527717 | 7563.14ms | 183677 | 2560 | 3.86606e+06 | 73640 | 0.0409454 | 1.04045 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19747.9 | 0.216069 | 1041.26ms | 213963 | 1280 | 638015 | 10332.8 | 0.0337555 | 0.125049 | 1(Win) | true |
| Glaze | 3782.51 | 0.0644191 | 5310.27ms | 213963 | 2560 | 3.09162e+06 | 53945.9 | 0.0578493 | 0.65421 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19800 | 0.0805205 | 1025.84ms | 213963 | 30 | 2065.77 | 10305.6 | 0.0164986 | 0.124716 | 1(Win) | true |
| Glaze | 3999.55 | 0.188894 | 5071.5ms | 213963 | 160 | 1.48598e+06 | 51018.5 | 0.0733631 | 0.618687 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 905.448 | 0.0486713 | 6065.48ms | 1834197 | 160 | 1.41459e+08 | 1.93189e+06 | 0.0272725 | 2.73429 | 1(Win) | true |
| Jsonifier (two-stage) | 814.087 | 0.0779309 | 6726.03ms | 1834197 | 80 | 2.24316e+08 | 2.1487e+06 | 0.301303 | 3.04115 | 2(Loss) | true |
| Glaze | 674.449 | 0.0699864 | 8355.99ms | 1834197 | 40 | 1.3179e+08 | 2.59357e+06 | 0.0860342 | 3.67081 | 3(Loss) | true |
| simdjson (ondemand) | 657.158 | 0.118709 | 8271.72ms | 1834197 | 80 | 7.98744e+08 | 2.66181e+06 | 0.236516 | 3.76739 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1035.4 | 0.0886867 | 6055.84ms | 1834197 | 40 | 8.97946e+07 | 1.68942e+06 | 0.182917 | 2.3911 | 1(Win) | true |
| Jsonifier (two-stage) | 905.961 | 0.245002 | 6723.96ms | 1834197 | 40 | 8.95104e+08 | 1.9308e+06 | 0.076806 | 2.73275 | 2(Loss) | true |
| simdjson (ondemand) | 734.711 | 0.153923 | 8098.85ms | 1834197 | 160 | 2.14875e+09 | 2.38084e+06 | 1.05518 | 3.36971 | 3(Loss) | true |
| Glaze | 728.576 | 0.127008 | 8248.14ms | 1834197 | 160 | 1.48772e+09 | 2.40088e+06 | 0.342844 | 3.3981 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1922.06 | 0.0994114 | 5993.59ms | 1922245 | 40 | 3.59597e+07 | 953766 | 0.973481 | 1.28805 | 1(Win) | true |
| Glaze | 672.476 | 0.0385946 | 8162.95ms | 1833577 | 30 | 3.02147e+07 | 2.60029e+06 | 0.0182577 | 3.68155 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1986.55 | 0.0298801 | 5851.2ms | 1922245 | 320 | 2.43294e+07 | 922803 | 0.0646116 | 1.24623 | 1(Win) | true |
| Glaze | 681.686 | 0.0402959 | 8159.45ms | 1833577 | 30 | 3.20533e+07 | 2.56516e+06 | 0.628545 | 3.63183 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2751.68 | 0.17807 | 7829.91ms | 7351818 | 30 | 6.17586e+08 | 2.54799e+06 | 0.226499 | 0.89973 | 1(Win) | true |
| Jsonifier | 2713.33 | 0.213306 | 8084.21ms | 7351818 | 160 | 4.86085e+09 | 2.584e+06 | 0.362975 | 0.912444 | 2(Loss) | true |
| simdjson (ondemand) | 2429.3 | 0.0794444 | 9138.82ms | 7351818 | 40 | 2.10288e+08 | 2.88612e+06 | 0.417611 | 1.01913 | 3(Loss) | true |
| Glaze | 2079.74 | 0.0844002 | 5104.82ms | 7351818 | 30 | 2.42873e+08 | 3.37121e+06 | 0.256729 | 1.19042 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3010.14 | 0.135242 | 7705.27ms | 7351818 | 30 | 2.97687e+08 | 2.32921e+06 | 0.109609 | 0.822469 | 1(Win) | true |
| Jsonifier | 2998.73 | 0.0527114 | 8078.75ms | 7351818 | 40 | 6.07553e+07 | 2.33807e+06 | 0.179133 | 0.825603 | 2(Loss) | true |
| simdjson (ondemand) | 2681.92 | 0.0639515 | 8925.1ms | 7351818 | 40 | 1.11805e+08 | 2.61426e+06 | 0.0957987 | 0.923132 | 3(Loss) | true |
| Glaze | 2221.87 | 0.0369816 | 5152.12ms | 7351818 | 80 | 1.08947e+08 | 3.15556e+06 | 0.584093 | 1.11427 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7958.2 | 0.147159 | 7589.11ms | 10018896 | 320 | 9.98926e+08 | 1.20062e+06 | 0.34354 | 0.311091 | 1(Win) | true |
| Glaze | 3330.71 | 0.0683854 | 8915.8ms | 9930228 | 160 | 6.04911e+08 | 2.8433e+06 | 0.842377 | 0.743252 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8159.7 | 0.0428262 | 7426.99ms | 10018896 | 40 | 1.00593e+07 | 1.17097e+06 | 0.0145819 | 0.303407 | 1(Win) | true |
| Glaze | 3920.9 | 0.134684 | 7616.93ms | 9930228 | 80 | 8.46583e+08 | 2.41531e+06 | 0.255331 | 0.631425 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1475.23 | 0.202945 | 5360.37ms | 650573 | 40 | 2.91399e+07 | 420567 | 0.00443429 | 1.67812 | 1(Win) | true |
| Jsonifier (two-stage) | 1418.79 | 0.18099 | 5554.91ms | 650573 | 320 | 2.00453e+08 | 437298 | 0.114861 | 1.74486 | 2(Loss) | true |
| Glaze | 1340.02 | 0.0986567 | 5908.44ms | 650573 | 160 | 3.33846e+07 | 463006 | 0.0245819 | 1.84743 | 3(Loss) | true |
| simdjson (ondemand) | 1169.72 | 0.138378 | 6815.07ms | 650573 | 30 | 1.61616e+07 | 530413 | 0.104266 | 2.11642 | 4(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1586.05 | 0.144229 | 5324.04ms | 650573 | 80 | 2.54656e+07 | 391183 | 0.115908 | 1.56088 | 1(Win) | true |
| Jsonifier (two-stage) | 1530.84 | 0.209465 | 5539.58ms | 650573 | 640 | 4.61247e+08 | 405290 | 0.0366095 | 1.61715 | 2(Loss) | true |
| simdjson (ondemand) | 1290.22 | 0.0771093 | 6538.97ms | 650573 | 320 | 4.39978e+07 | 480877 | 0.118856 | 1.91877 | 3(Loss) | true |
| Glaze | 1110.38 | 0.136336 | 7506.73ms | 650573 | 40 | 2.32129e+07 | 558759 | 1.19057 | 2.22957 | 4(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1890.99 | 0.0610386 | 8548.91ms | 657773 | 320 | 1.31199e+07 | 331731 | 0.00410331 | 1.30915 | 1(Win) | true |
| Glaze | 975.452 | 0.101751 | 8128.13ms | 642692 | 30 | 1.22629e+07 | 628343 | 0.0202 | 2.53794 | 2(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1883.93 | 0.278749 | 8575.8ms | 657773 | 30 | 2.58446e+07 | 332974 | 0.296986 | 1.31404 | 1(Win) | true |
| Glaze | 997.095 | 0.0338691 | 7859.4ms | 642692 | 320 | 1.38704e+07 | 614705 | 0.152536 | 2.48289 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2246.08 | 0.264794 | 5816.5ms | 1066167 | 40 | 5.74744e+07 | 452689 | 0.213863 | 1.10219 | 1(Win) | true |
| Jsonifier | 2068.2 | 0.0896682 | 6262.4ms | 1066167 | 640 | 1.24372e+08 | 491623 | 0.115562 | 1.19699 | 2(Loss) | true |
| simdjson (ondemand) | 1855.02 | 0.183427 | 7006.62ms | 1066167 | 30 | 3.03252e+07 | 548123 | 0.0798514 | 1.33456 | 3(Loss) | true |
| Glaze | 1840.47 | 0.0713002 | 7033.82ms | 1066167 | 320 | 4.96506e+07 | 552454 | 0.154528 | 1.34511 | 4(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2411.65 | 0.0761033 | 5735.59ms | 1066167 | 160 | 1.64721e+07 | 421611 | 0.307826 | 1.02652 | 1(Win) | true |
| Jsonifier | 2200.4 | 0.0934543 | 6286.76ms | 1066167 | 160 | 2.98378e+07 | 462087 | 0.208482 | 1.12509 | 2(Loss) | true |
| Glaze | 1998.54 | 0.204401 | 6919.3ms | 1066167 | 30 | 3.24423e+07 | 508759 | 0.04193 | 1.23872 | 3(Loss) | true |
| simdjson (ondemand) | 1975.66 | 0.125972 | 6892.52ms | 1066167 | 320 | 1.345e+08 | 514650 | 0.0899075 | 1.25307 | 4(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3402.08 | 0.124258 | 8985.55ms | 1241040 | 160 | 2.98986e+07 | 347889 | 0.0989385 | 0.72767 | 1(Win) | true |
| Glaze | 1731.32 | 0.0818203 | 8306.82ms | 1225970 | 40 | 1.22121e+07 | 675310 | 0.838237 | 1.42992 | 2(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3418.29 | 0.100091 | 9034.02ms | 1241040 | 80 | 9.60792e+06 | 346240 | 0.144211 | 0.724212 | 1(Win) | true |
| Glaze | 1871.69 | 0.0546431 | 8012.96ms | 1225970 | 160 | 1.86415e+07 | 624662 | 0.106443 | 1.3227 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1601.12 | 0.235466 | 7729.02ms | 8588350 | 40 | 5.80347e+09 | 5.11548e+06 | 0.282214 | 1.54627 | 1(Win) | true |
| Jsonifier (two-stage) | 1386.81 | 0.21745 | 8924.09ms | 8588350 | 30 | 4.94799e+09 | 5.90601e+06 | 0.337562 | 1.78522 | 2(Loss) | true |
| Glaze | 1211.03 | 0.397001 | 10182.3ms | 8588350 | 80 | 5.76746e+10 | 6.76325e+06 | 0.104615 | 2.04435 | 3(Loss) | true |
| simdjson (ondemand) | 1162.51 | 0.70891 | 10603ms | 8588350 | 30 | 7.48394e+10 | 7.04552e+06 | 0.275647 | 2.12965 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2439.69 | 0.113423 | 7227.71ms | 8588350 | 30 | 4.34987e+08 | 3.35719e+06 | 0.443289 | 1.01479 | 1(Win) | true |
| Jsonifier (two-stage) | 2190.29 | 0.0838337 | 8174.33ms | 8588350 | 30 | 2.94833e+08 | 3.73946e+06 | 0.752837 | 1.13034 | 2(Loss) | true |
| simdjson (ondemand) | 1819.12 | 0.0634206 | 9389.12ms | 8588350 | 40 | 3.26152e+08 | 4.50245e+06 | 0.125754 | 1.36096 | 3(Loss) | true |
| Glaze | 1678.27 | 0.0567345 | 9506.7ms | 8588350 | 30 | 2.29992e+08 | 4.88032e+06 | 0.432259 | 1.4752 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10956.2 | 0.129214 | 9715.91ms | 8588566 | 80 | 7.46499e+07 | 747582 | 0.394654 | 0.225958 | 1(Win) | true |
| Glaze | 3632.1 | 0.338403 | 6950.92ms | 8588562 | 160 | 9.31783e+09 | 2.25508e+06 | 0.968576 | 0.681557 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10712.5 | 0.207343 | 9759.28ms | 8588566 | 30 | 7.53984e+07 | 764596 | 1.00173 | 0.231101 | 1(Win) | true |
| Glaze | 4908.21 | 0.131569 | 5264.94ms | 8588562 | 80 | 3.85651e+08 | 1.66877e+06 | 0.0541908 | 0.504379 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1785.27 | 0.238837 | 8566.49ms | 10377903 | 30 | 5.25941e+09 | 5.54377e+06 | 2.85044 | 1.38673 | -(Win) | false |
| Jsonifier (two-stage) | 1478.12 | 0.208983 | 9963.75ms | 10377903 | 30 | 5.8741e+09 | 6.69576e+06 | 0.838603 | 1.6749 | 2(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1380.45 | 0.365251 | 5114.73ms | 10377903 | 40 | 2.74297e+10 | 7.16952e+06 | 4.60516 | 1.7934 | -(Loss) | false |
| Glaze | 1342.08 | 0.318934 | 5177.34ms | 10377903 | 30 | 1.65954e+10 | 7.3745e+06 | 0.518721 | 1.84473 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2667.3 | 0.118451 | 7812.44ms | 10377903 | 80 | 1.54542e+09 | 3.71055e+06 | 0.037465 | 0.928188 | 1(Win) | true |
| Jsonifier (two-stage) | 2400.12 | 0.0837339 | 9052.92ms | 10377903 | 30 | 3.57666e+08 | 4.1236e+06 | 1.13701 | 1.03152 | 2(Loss) | true |
| simdjson (ondemand) | 2171.46 | 0.0694465 | 9704.86ms | 10377903 | 40 | 4.00753e+08 | 4.55783e+06 | 0.043858 | 1.14013 | 3(Loss) | true |
| Glaze | 1797.57 | 0.131998 | 10524ms | 10377903 | 80 | 4.22543e+09 | 5.50583e+06 | 0.023879 | 1.37729 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4125.89 | 0.107493 | 7945.7ms | 11078530 | 30 | 2.27307e+08 | 2.56073e+06 | 0.19187 | 0.600011 | 1(Win) | true |
| Glaze | 3518.3 | 0.1908 | 9202.52ms | 11078526 | 30 | 9.84859e+08 | 3.00295e+06 | 0.766464 | 0.703579 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9654.42 | 0.105065 | 7065.64ms | 11078530 | 30 | 3.96596e+07 | 1.09435e+06 | 0.818611 | 0.256421 | 1(Win) | true |
| Glaze | 4677.6 | 0.259727 | 7086.35ms | 11078526 | 40 | 1.37662e+09 | 2.2587e+06 | 0.331461 | 0.529256 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 11963.9 | 0.122852 | 3753.86ms | 466906 | 1280 | 2.676e+06 | 37218.3 | 0.0516951 | 0.20679 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 11944.1 | 0.0827195 | 3740.71ms | 466906 | 2560 | 2.43447e+06 | 37279.9 | 0.242626 | 0.207131 | 1(Tie) | true |
| simdjson (ondemand) | 9030.15 | 0.151703 | 5027.81ms | 466906 | 320 | 1.79064e+06 | 49310 | 0.167532 | 0.274014 | 3(Loss) | true |
| Glaze | 3433.53 | 0.0433237 | 6557.07ms | 466906 | 2560 | 8.08106e+06 | 129685 | 0.217439 | 0.720919 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 12376 | 0.17533 | 3702.73ms | 466906 | 320 | 1.27338e+06 | 35979 | 0.0791974 | 0.199899 | 1(Win) | true |
| Jsonifier | 11859.1 | 0.283887 | 3691.07ms | 466906 | 320 | 3.63576e+06 | 37547.2 | 0.145695 | 0.20861 | 2(Loss) | true |
| simdjson (ondemand) | 9237.9 | 0.453721 | 4925.47ms | 466906 | 80 | 3.82632e+06 | 48201 | 0.0297364 | 0.267857 | 3(Loss) | true |
| Glaze | 3515.38 | 0.104665 | 6355.8ms | 466906 | 320 | 5.62431e+06 | 126665 | 0.264384 | 0.70413 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 12945.9 | 0.232995 | 4837.93ms | 631514 | 320 | 3.75961e+06 | 46521.1 | 0.0560679 | 0.191107 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 12945.6 | 0.135679 | 4653.12ms | 631514 | 640 | 2.54993e+06 | 46522.4 | 0.407198 | 0.191068 | 1(Tie) | true |
| simdjson (ondemand) | 10529.6 | 0.113473 | 5829.29ms | 631514 | 640 | 2.69593e+06 | 57196.8 | 0.0531781 | 0.234997 | 3(Loss) | true |
| Glaze | 4355.23 | 0.192932 | 7173.08ms | 631514 | 80 | 5.69435e+06 | 138284 | 0.0392967 | 0.568366 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 13147.2 | 0.11624 | 4656.11ms | 631514 | 1280 | 3.62925e+06 | 45808.8 | 0.220525 | 0.188197 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 13130.1 | 0.227971 | 4775.09ms | 631514 | 160 | 1.74948e+06 | 45868.6 | 0.0871433 | 0.188443 | 1(Tie) | true |
| simdjson (ondemand) | 10606.3 | 0.154725 | 5753.48ms | 631514 | 2560 | 1.97606e+07 | 56783.2 | 0.193942 | 0.233318 | 3(Loss) | true |
| Glaze | 4355.18 | 0.0742098 | 7125.89ms | 631514 | 640 | 6.73995e+06 | 138286 | 0.185192 | 0.568363 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2025.68 | 0.248186 | 5670.25ms | 466906 | 80 | 2.38101e+07 | 219816 | 0.0205328 | 1.22199 | 1(Win) | true |
| Jsonifier (two-stage) | 1871.37 | 0.1949 | 6018.44ms | 466906 | 80 | 1.72049e+07 | 237941 | 0.407553 | 1.32271 | 2(Loss) | true |
| simdjson (ondemand) | 1779.12 | 0.0824419 | 6483.08ms | 466906 | 640 | 2.72475e+07 | 250279 | 0.157975 | 1.39133 | 3(Loss) | true |
| Glaze | 1733.96 | 0.0845613 | 6612.26ms | 466906 | 320 | 1.50895e+07 | 256798 | 0.0755006 | 1.4276 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2534.95 | 0.085363 | 5279.93ms | 466906 | 1280 | 2.87787e+07 | 175655 | 0.199715 | 0.976508 | 1(Win) | true |
| Jsonifier (two-stage) | 2435.92 | 0.0912122 | 5474.78ms | 466906 | 1280 | 3.55835e+07 | 182796 | 0.0587604 | 1.0162 | 2(Loss) | true |
| simdjson (ondemand) | 2220.56 | 0.0880882 | 5911.83ms | 466906 | 640 | 1.99687e+07 | 200525 | 0.290537 | 1.11478 | 3(Loss) | true |
| Glaze | 2097.64 | 0.118813 | 6324.87ms | 466906 | 160 | 1.01775e+07 | 212275 | 0.0379405 | 1.18013 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18168.1 | 0.213495 | 2523.64ms | 475954 | 1280 | 3.64167e+06 | 24983.7 | 0.272043 | 0.136119 | 1(Win) | true |
| Glaze | 5715.02 | 0.041068 | 7978.83ms | 475954 | 4890 | 5.20249e+06 | 79423.2 | 0.0476282 | 0.433011 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18101.7 | 0.101466 | 2540.95ms | 475954 | 4890 | 3.16547e+06 | 25075.2 | 1.07847 | 0.136615 | 1(Win) | true |
| Glaze | 6289.84 | 0.132149 | 7093.01ms | 475954 | 640 | 5.82048e+06 | 72164.9 | 0.224399 | 0.393459 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2521.43 | 0.105542 | 6154.61ms | 631514 | 320 | 2.03363e+07 | 238856 | 0.2428 | 0.981714 | 1(Win) | true |
| Jsonifier (two-stage) | 2412.98 | 0.158292 | 6260.28ms | 631514 | 160 | 2.49744e+07 | 249591 | 0.304164 | 1.02583 | 2(Loss) | true |
| simdjson (ondemand) | 2321.38 | 0.182318 | 6645.33ms | 631514 | 160 | 3.57975e+07 | 259439 | 0.141432 | 1.06636 | 3(Loss) | true |
| Glaze | 1916.99 | 0.152539 | 8062.86ms | 631514 | 80 | 1.8373e+07 | 314170 | 0.23615 | 1.29132 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3143.58 | 0.0541851 | 5684.75ms | 631514 | 1280 | 1.37939e+07 | 191584 | 0.0404387 | 0.78744 | 1(Win) | true |
| Jsonifier | 3124.18 | 0.0902218 | 5703.8ms | 631514 | 1280 | 3.87192e+07 | 192773 | 0.0493382 | 0.792314 | 2(Loss) | true |
| simdjson (ondemand) | 2860.51 | 0.10353 | 6132.07ms | 631514 | 320 | 1.52043e+07 | 210543 | 0.0402503 | 0.865395 | 3(Loss) | true |
| Glaze | 2290.88 | 0.128846 | 7601.11ms | 631514 | 160 | 1.83578e+07 | 262894 | 0.310816 | 1.08059 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9173.02 | 0.1597 | 7506.09ms | 716365 | 320 | 4.52693e+06 | 74477 | 0.0262806 | 0.269791 | 1(Win) | true |
| Glaze | 4686.81 | 0.0803893 | 7490.83ms | 716365 | 1280 | 1.75761e+07 | 145766 | 0.0911915 | 0.528071 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9166.16 | 0.0773012 | 7578.54ms | 716365 | 2560 | 8.4978e+06 | 74532.7 | 0.00512752 | 0.270003 | 1(Win) | true |
| Glaze | 5491.5 | 0.090538 | 6356.7ms | 716365 | 2560 | 3.24779e+07 | 124407 | 0.0805929 | 0.450746 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1144.14 | 0.167975 | 5459.45ms | 532959 | 80 | 4.45458e+07 | 444237 | 0.423359 | 2.16368 | 1(Win) | true |
| Jsonifier (two-stage) | 1002.22 | 0.13167 | 6344.77ms | 532959 | 640 | 2.85374e+08 | 507141 | 0.732774 | 2.47009 | 2(Loss) | true |
| simdjson (ondemand) | 928.2 | 0.13108 | 7051.4ms | 532959 | 80 | 4.12159e+07 | 547586 | 0.311963 | 2.6671 | 3(Loss) | true |
| Glaze | 892.102 | 0.109204 | 7348.94ms | 532959 | 160 | 6.19374e+07 | 569743 | 0.270857 | 2.77501 | 4(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1785.32 | 0.106306 | 5237.54ms | 532959 | 320 | 2.93104e+07 | 284693 | 0.864307 | 1.38658 | 1(Win) | true |
| Jsonifier (two-stage) | 1412.49 | 0.0555277 | 6146.55ms | 532959 | 640 | 2.55516e+07 | 359840 | 0.133558 | 1.75263 | 2(Loss) | true |
| simdjson (ondemand) | 1322.8 | 0.144627 | 6495.48ms | 532959 | 40 | 1.23526e+07 | 384237 | 0.00558652 | 1.87148 | 3(Loss) | true |
| Glaze | 1157.32 | 0.280468 | 7254.22ms | 532959 | 80 | 1.21378e+08 | 439179 | 0.140096 | 2.13906 | 4(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12433.4 | 0.0945593 | 4380.36ms | 565748 | 1280 | 2.15517e+06 | 43394.2 | 0.09145 | 0.198934 | 1(Win) | true |
| Glaze | 3950.54 | 0.149551 | 6910.48ms | 565748 | 320 | 1.33494e+07 | 136574 | 0.0906313 | 0.626505 | 2(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12495.4 | 0.183335 | 4312.85ms | 565748 | 2560 | 1.60426e+07 | 43179 | 0.143802 | 0.197957 | 1(Win) | true |
| Glaze | 5010.17 | 0.0700261 | 5530.86ms | 565748 | 1280 | 7.27899e+06 | 107689 | 0.0370106 | 0.493988 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1393.11 | 0.0974301 | 5970.42ms | 704785 | 160 | 3.5355e+07 | 482472 | 0.151629 | 1.77701 | 1(Win) | true |
| Jsonifier (two-stage) | 1275.89 | 0.193996 | 6770.5ms | 704785 | 80 | 8.3553e+07 | 526797 | 0.0508002 | 1.9403 | 2(Loss) | true |
| simdjson (ondemand) | 1203.61 | 0.124529 | 7243.08ms | 704785 | 640 | 3.09504e+08 | 558435 | 0.00756046 | 2.05683 | 3(Loss) | true |
| Glaze | 1066.41 | 0.0620995 | 8150.34ms | 704785 | 160 | 2.45109e+07 | 630276 | 0.00576071 | 2.32145 | 4(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1964.31 | 0.100429 | 5874.55ms | 704785 | 320 | 3.77884e+07 | 342173 | 0.229233 | 1.26028 | 1(Win) | true |
| simdjson (ondemand) | 1747.87 | 0.48761 | 6484.91ms | 704785 | 30 | 1.05478e+08 | 384545 | 0.513495 | 1.41635 | 2(Loss) | true |
| Jsonifier (two-stage) | 1696.54 | 0.125862 | 6592.58ms | 704785 | 160 | 3.97825e+07 | 396180 | 0.0840436 | 1.45919 | 3(Loss) | true |
| Glaze | 1369.11 | 0.0951321 | 7909.85ms | 704785 | 160 | 3.48989e+07 | 490929 | 0.0190759 | 1.80821 | 4(Loss) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5446.78 | 0.0918004 | 7354.63ms | 824646 | 640 | 1.12441e+07 | 144387 | 0.00209511 | 0.454411 | 1(Win) | true |
| Glaze | 3897.19 | 0.127417 | 5314.07ms | 824646 | 160 | 1.05781e+07 | 201798 | 0.257746 | 0.635148 | 2(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5616 | 0.111566 | 7128.23ms | 824646 | 1280 | 3.12433e+07 | 140036 | 0.843789 | 0.440739 | 1(Win) | true |
| Glaze | 4429.27 | 0.147412 | 9231.55ms | 824646 | 160 | 1.09612e+07 | 177556 | 0.16061 | 0.558858 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3291.49 | 0.0696485 | 79.452ms | 2632 | 320 | 90.2733 | 762.594 | 0.0262194 | 0.726013 | 1(Win) | true |
| Jsonifier (two-stage) | 2817.66 | 0.257856 | 96.9874ms | 2632 | 4890 | 25802.2 | 890.835 | 0.0905733 | 0.85192 | 2(Loss) | true |
| simdjson (ondemand) | 2290.67 | 0.165083 | 113.101ms | 2632 | 160 | 523.568 | 1095.78 | 0.157098 | 1.05564 | 3(Loss) | true |
| Glaze | 2083.54 | 0.032409 | 123.302ms | 2632 | 320 | 48.7809 | 1204.72 | 0.0999678 | 1.16193 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3713.02 | 0.0798506 | 75.3389ms | 2632 | 160 | 46.6223 | 676.019 | 0.111743 | 0.640283 | 1(Win) | true |
| Jsonifier (two-stage) | 3277.9 | 0.293434 | 84.5629ms | 2632 | 4890 | 24689.4 | 765.755 | 0.128442 | 0.72687 | 2(Loss) | true |
| simdjson (ondemand) | 2648.8 | 0.140236 | 105.272ms | 2632 | 160 | 282.563 | 947.625 | 0.0566886 | 0.908591 | 3(Loss) | true |
| Glaze | 2516.82 | 0.0530928 | 109.074ms | 2632 | 160 | 44.86 | 997.319 | 0.00564044 | 0.9579 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11829.4 | 0.114676 | 23.6963ms | 2632 | 640 | 37.8938 | 212.189 | 0.234352 | 0.183838 | 1(Win) | true |
| Glaze | 3940.46 | 0.279923 | 66.0929ms | 2632 | 40 | 127.179 | 637 | 0 | 0.602536 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14362.9 | 0.0803752 | 22.314ms | 2632 | 1280 | 25.2548 | 174.761 | 0.137878 | 0.147169 | 1(Win) | true |
| Glaze | 4424.35 | 0.0585852 | 60.4146ms | 2632 | 320 | 35.3507 | 567.331 | 0.146305 | 0.533577 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3303.07 | 0.186917 | 101.177ms | 3370 | 40 | 132.308 | 973 | 0.0171321 | 0.728665 | 1(Win) | true |
| Jsonifier (two-stage) | 2979.37 | 0.0616654 | 113.944ms | 3370 | 640 | 283.188 | 1078.71 | 0.0283984 | 0.810104 | 2(Loss) | true |
| simdjson (ondemand) | 2737.58 | 0.324434 | 120.768ms | 3370 | 4890 | 70939.5 | 1173.99 | 0.0780833 | 0.883989 | 3(Loss) | true |
| Glaze | 2362.67 | 0.0785709 | 144.107ms | 3370 | 40 | 45.6917 | 1360.28 | 0.11592 | 1.02764 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3772.92 | 0.335236 | 97.2055ms | 3370 | 2560 | 20875.9 | 851.829 | 0.160436 | 0.636562 | 1(Win) | true |
| Jsonifier (two-stage) | 3376.06 | 0.174314 | 102.83ms | 3370 | 80 | 220.29 | 951.962 | 0.182185 | 0.71112 | 2(Loss) | true |
| simdjson (ondemand) | 3311.62 | 0.165774 | 106.95ms | 3370 | 80 | 207.063 | 970.487 | 0.206941 | 0.727407 | 3(Loss) | true |
| Glaze | 2743.63 | 0.0645358 | 126.201ms | 3370 | 30 | 17.1448 | 1171.4 | 0.0909763 | 0.881553 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11913.1 | 0.211137 | 31.4736ms | 3643 | 160 | 60.6619 | 291.631 | 0.194644 | 0.190145 | 1(Win) | true |
| Glaze | 4637.69 | 0.110028 | 78.7547ms | 3682 | 80 | 55.5215 | 757.15 | 0.0627746 | 0.515796 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15233.9 | 0.11616 | 25.4101ms | 3643 | 320 | 22.4573 | 228.059 | 0.402598 | 0.143953 | 1(Win) | true |
| Glaze | 4936.51 | 0.0635271 | 74.0167ms | 3682 | 160 | 32.6713 | 711.319 | 0.018455 | 0.483 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 952.623 | 0.0686114 | 498.565ms | 4953 | 30 | 347.223 | 4958.47 | 0.0336238 | 2.58545 | 1(Win) | true |
| Jsonifier (two-stage) | 921.38 | 0.0357805 | 509.883ms | 4953 | 80 | 269.18 | 5126.6 | 0.459684 | 2.6727 | 2(Loss) | true |
| simdjson (ondemand) | 774.283 | 0.227742 | 627.474ms | 4953 | 640 | 123539 | 6100.54 | 0.268745 | 3.18348 | 3(Loss) | true |
| Glaze | 734.458 | 0.289219 | 646.783ms | 4953 | 1280 | 442859 | 6431.34 | 0.10453 | 3.35748 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1141.3 | 0.0293964 | 509.588ms | 4953 | 80 | 118.418 | 4138.75 | 0.047697 | 2.15459 | 1(Win) | true |
| Jsonifier (two-stage) | 1110.52 | 0.0244915 | 514.209ms | 4953 | 160 | 173.633 | 4253.46 | 0.515907 | 2.21492 | 2(Loss) | true |
| Glaze | 868.834 | 0.0748215 | 643.086ms | 4953 | 40 | 661.874 | 5436.65 | 0.0997318 | 2.8362 | 3(Loss) | true |
| simdjson (ondemand) | 845.595 | 0.102712 | 648.126ms | 4953 | 30 | 987.582 | 5586.07 | 0.0661924 | 2.91473 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1864.11 | 0.0386855 | 242.293ms | 4630 | 80 | 67.1747 | 2368.7 | 0.0887349 | 1.31345 | 1(Win) | true |
| Glaze | 1045.9 | 0.0400468 | 428.156ms | 4630 | 80 | 228.671 | 4221.75 | 0.0331506 | 2.35289 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1873.12 | 0.051982 | 240.542ms | 4630 | 40 | 60.0615 | 2357.3 | 0.139795 | 1.30714 | 1(Win) | true |
| Glaze | 1070.57 | 0.046394 | 420.488ms | 4630 | 40 | 146.459 | 4124.45 | 0.027067 | 2.29856 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2114.66 | 0.0509723 | 539.342ms | 11902 | 40 | 299.426 | 5367.6 | 0.0714672 | 1.16483 | 1(Win) | true |
| Jsonifier | 2040.11 | 0.067267 | 563.123ms | 11902 | 30 | 420.202 | 5563.73 | 0.113703 | 1.20773 | 2(Loss) | true |
| simdjson (ondemand) | 1773.19 | 0.251675 | 652.576ms | 11902 | 640 | 166107 | 6401.23 | 0.0228175 | 1.3902 | 3(Loss) | true |
| Glaze | 1548.97 | 0.0458036 | 749.906ms | 11902 | 40 | 450.625 | 7327.88 | 0.351635 | 1.59309 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2500.38 | 0.059772 | 537.904ms | 11902 | 30 | 220.875 | 4539.57 | 0.222247 | 0.984619 | 1(Win) | true |
| Jsonifier | 2414.14 | 0.0267984 | 552.117ms | 11902 | 80 | 127.006 | 4701.74 | 0.0555955 | 1.01996 | 2(Loss) | true |
| simdjson (ondemand) | 1951.6 | 0.111717 | 673.651ms | 11902 | 30 | 1266.55 | 5816.07 | 0.421295 | 1.26336 | 3(Loss) | true |
| Glaze | 1752.87 | 0.0434052 | 736.094ms | 11902 | 40 | 315.997 | 6475.45 | 0.131863 | 1.40735 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4972.38 | 0.0734495 | 288.578ms | 14795 | 30 | 130.317 | 2837.6 | 0.0692594 | 0.493167 | 1(Win) | true |
| Glaze | 3201.69 | 0.070534 | 446.346ms | 14795 | 40 | 386.481 | 4406.93 | 0.175362 | 0.768746 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5247.5 | 0.0611094 | 272.572ms | 14795 | 40 | 107.994 | 2688.82 | 0.0294515 | 0.467138 | 1(Win) | true |
| Glaze | 3687.37 | 0.0534517 | 388.384ms | 14795 | 30 | 125.499 | 3826.47 | 0.138317 | 0.666903 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1914.46 | 0.083814 | 160.998ms | 3223 | 80 | 144.861 | 1605.51 | 0.05375 | 1.27195 | 1(Win) | true |
| Jsonifier (two-stage) | 1658.3 | 0.125772 | 189.135ms | 3223 | 40 | 217.384 | 1853.53 | 0.231901 | 1.47081 | 2(Loss) | true |
| Glaze | 1343.1 | 0.16328 | 232.806ms | 3223 | 30 | 418.879 | 2288.5 | 0.0903882 | 1.8226 | 3(Loss) | true |
| simdjson (ondemand) | 1295.8 | 0.0440919 | 240.911ms | 3223 | 160 | 175.017 | 2372.04 | 0.114484 | 1.88848 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2535.89 | 0.0635353 | 141.425ms | 3223 | 160 | 94.8874 | 1212.08 | 0.238797 | 0.955147 | 1(Win) | true |
| Jsonifier (two-stage) | 1876.76 | 0.139194 | 183.877ms | 3223 | 80 | 415.753 | 1637.76 | 0.109262 | 1.29795 | 2(Loss) | true |
| Glaze | 1577.09 | 0.114242 | 214.566ms | 3223 | 30 | 148.723 | 1948.97 | 0.0890152 | 1.55043 | 3(Loss) | true |
| simdjson (ondemand) | 1561.39 | 0.129492 | 220.871ms | 3223 | 30 | 194.944 | 1968.57 | 0.130553 | 1.56283 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10312.7 | 0.151391 | 31.7688ms | 3223 | 160 | 32.5761 | 298.05 | 0.171656 | 0.219881 | 1(Win) | true |
| Glaze | 2854.56 | 0.060366 | 111.763ms | 3223 | 640 | 270.4 | 1076.76 | 0.0036279 | 0.847242 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11211.2 | 0.195029 | 29.9966ms | 3223 | 80 | 22.872 | 274.163 | 0.00455913 | 0.200109 | 1(Win) | true |
| Glaze | 3124.54 | 0.11296 | 101.904ms | 3223 | 80 | 98.7842 | 983.725 | 0.205427 | 0.772561 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2750.56 | 0.106925 | 205.685ms | 5839 | 40 | 187.436 | 2024.5 | 0.0543639 | 0.888894 | 1(Win) | true |
| Jsonifier (two-stage) | 2720.59 | 0.157234 | 214.265ms | 5839 | 30 | 310.717 | 2046.8 | 0.0959927 | 0.89754 | 2(Loss) | true |
| simdjson (ondemand) | 2253.9 | 0.049528 | 249.932ms | 5839 | 80 | 119.785 | 2470.61 | 0.0774699 | 1.08654 | 3(Loss) | true |
| Glaze | 1823.19 | 0.0786152 | 306.399ms | 5839 | 30 | 172.961 | 3054.27 | 0.209983 | 1.34621 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3296.53 | 0.257504 | 190.719ms | 5839 | 30 | 567.614 | 1689.2 | 0.255875 | 0.740024 | 1(Win) | true |
| Jsonifier | 3179.96 | 0.101769 | 193.25ms | 5839 | 40 | 127.035 | 1751.12 | 0.0271181 | 0.767297 | 2(Loss) | true |
| simdjson (ondemand) | 2636.84 | 0.0481138 | 232.784ms | 5839 | 160 | 165.185 | 2111.81 | 0.0118396 | 0.926697 | 3(Loss) | true |
| Glaze | 2073.99 | 0.19797 | 288.869ms | 5839 | 2560 | 72327.8 | 2684.93 | 0.076047 | 1.18151 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10946.9 | 0.12184 | 63.5815ms | 6938 | 80 | 43.3867 | 604.425 | 0 | 0.216586 | 1(Win) | true |
| Glaze | 4234.02 | 0.064195 | 188.588ms | 6960 | 160 | 162.045 | 1567.67 | 0.0590394 | 0.575379 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11365.8 | 0.165673 | 60.0725ms | 6938 | 40 | 37.2077 | 582.15 | 0.185746 | 0.207502 | 1(Win) | true |
| Glaze | 4796.86 | 0.0606061 | 143.305ms | 6960 | 30 | 21.0989 | 1383.73 | 0.269076 | 0.506772 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2347.75 | 0.0855275 | 210.679ms | 4857 | 40 | 113.895 | 1972.95 | 0.134497 | 1.04076 | 1(Win) | true |
| Jsonifier (two-stage) | 2106.34 | 0.134152 | 229.592ms | 4857 | 40 | 348.122 | 2199.07 | 0.0405309 | 1.16134 | 2(Loss) | true |
| Glaze | 1704.1 | 0.0695919 | 275.658ms | 4857 | 80 | 286.256 | 2718.15 | 0.155195 | 1.43863 | 3(Loss) | true |
| simdjson (ondemand) | 1531.58 | 0.038279 | 312.374ms | 4857 | 160 | 214.437 | 3024.33 | 0.0786745 | 1.60233 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2876.12 | 0.0504135 | 181.325ms | 4857 | 160 | 105.472 | 1610.5 | 0.0341626 | 0.846271 | 1(Win) | true |
| Jsonifier (two-stage) | 2503.17 | 0.113938 | 205.292ms | 4857 | 80 | 355.618 | 1850.45 | 0.0770676 | 0.974655 | 2(Loss) | true |
| Glaze | 2237.44 | 0.077935 | 229.988ms | 4857 | 80 | 208.253 | 2070.22 | 0.00603836 | 1.09274 | 3(Loss) | true |
| simdjson (ondemand) | 1809.23 | 0.0889392 | 286.317ms | 4857 | 30 | 155.545 | 2560.2 | 0.0508031 | 1.35378 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10438.6 | 0.142368 | 47.0854ms | 4857 | 160 | 63.8552 | 443.738 | 0.205218 | 0.223325 | 1(Win) | true |
| Glaze | 3776.64 | 0.0785311 | 126.571ms | 4857 | 320 | 296.865 | 1226.49 | 0.167881 | 0.642037 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14902.4 | 0.0637633 | 33.6ms | 4857 | 640 | 25.1388 | 310.822 | 0.016089 | 0.152645 | 1(Win) | true |
| Glaze | 4373.47 | 0.0376785 | 109.361ms | 4857 | 320 | 50.9591 | 1059.11 | 0.0596373 | 0.552657 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2713.27 | 0.0815156 | 241.719ms | 6701 | 40 | 147.446 | 2355.3 | 0.393301 | 0.902384 | 1(Win) | true |
| Jsonifier (two-stage) | 2661.88 | 0.0402475 | 246.062ms | 6701 | 160 | 149.383 | 2400.78 | 0.0656469 | 0.919896 | 2(Loss) | true |
| simdjson (ondemand) | 2038.7 | 0.254065 | 317.688ms | 6701 | 1280 | 81184.2 | 3134.63 | 0.0941487 | 1.20413 | 3(Loss) | true |
| Glaze | 1901.18 | 0.0393638 | 347.885ms | 6701 | 160 | 280.121 | 3361.37 | 0.155016 | 1.29206 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3376.97 | 0.0750849 | 211.102ms | 6701 | 40 | 80.759 | 1892.4 | 0.0987376 | 0.72284 | 1(Win) | true |
| Jsonifier (two-stage) | 3263.27 | 0.0397032 | 216.867ms | 6701 | 160 | 96.7261 | 1958.33 | 0.00542524 | 0.74842 | 2(Loss) | true |
| Glaze | 2458.05 | 0.0425131 | 285.628ms | 6701 | 160 | 195.462 | 2599.85 | 0.0134605 | 0.9969 | 3(Loss) | true |
| simdjson (ondemand) | 2422.72 | 0.0283937 | 290.793ms | 6701 | 320 | 179.501 | 2637.77 | 0.0979981 | 1.01155 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12692.4 | 0.0989763 | 58.0925ms | 7376 | 160 | 48.1432 | 554.212 | 0.247486 | 0.18638 | 1(Win) | true |
| Glaze | 3386.8 | 0.0595371 | 204.437ms | 7376 | 80 | 122.328 | 2076.97 | 0.039737 | 0.721412 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15807.4 | 0.21141 | 47.3227ms | 7376 | 30 | 26.5517 | 445 | 0.0823292 | 0.147442 | 1(Win) | true |
| Glaze | 3782.34 | 0.0973451 | 190.358ms | 7376 | 40 | 131.102 | 1859.78 | 0.0703985 | 0.646106 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2351.16 | 0.137253 | 70.6002ms | 1691 | 80 | 70.9013 | 685.9 | 0.268993 | 1.01393 | 1(Win) | true |
| Jsonifier (two-stage) | 2142.31 | 0.121789 | 78.0869ms | 1691 | 160 | 134.481 | 752.769 | 0.0357143 | 1.114 | 2(Loss) | true |
| Glaze | 1950.13 | 0.122483 | 86.029ms | 1691 | 80 | 82.0734 | 826.95 | 0.0423063 | 1.23018 | 3(Loss) | true |
| simdjson (ondemand) | 1677.43 | 0.0568529 | 99.9512ms | 1691 | 320 | 95.5993 | 961.391 | 0.143553 | 1.43585 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3366.36 | 0.0817082 | 54.8935ms | 1691 | 320 | 49.0285 | 479.053 | 0.156964 | 0.696655 | 1(Win) | true |
| Jsonifier (two-stage) | 3047.43 | 0.113306 | 59.7553ms | 1691 | 80 | 28.7619 | 529.188 | 0.303787 | 0.772346 | 2(Loss) | true |
| Glaze | 2404.02 | 0.0822136 | 76.5897ms | 1691 | 160 | 48.6651 | 670.819 | 0.0475391 | 0.988786 | 3(Loss) | true |
| simdjson (ondemand) | 2198.89 | 0.155608 | 81.303ms | 1691 | 80 | 104.192 | 733.4 | 0.159956 | 1.08502 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12698.8 | 0.084967 | 17.4236ms | 1996 | 1280 | 20.7637 | 149.898 | 0.0834594 | 0.160969 | 1(Win) | true |
| Glaze | 4917.42 | 0.308698 | 41.8377ms | 1996 | 40 | 57.1179 | 387.1 | 0.111818 | 0.469226 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14758.9 | 0.16893 | 15.3338ms | 1996 | 320 | 15.1906 | 128.975 | 0.0242354 | 0.13437 | 1(Win) | true |
| Glaze | 5265.93 | 0.142147 | 38.8866ms | 1996 | 320 | 84.4887 | 361.481 | 0.27393 | 0.437063 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2637.53 | 0.0801334 | 80.9122ms | 2158 | 320 | 125.108 | 780.288 | 0.0601101 | 0.907465 | 1(Win) | true |
| Jsonifier (two-stage) | 2607.97 | 0.306573 | 81.4026ms | 2158 | 4890 | 28620.4 | 789.131 | 0.0147701 | 0.916393 | 2(Loss) | true |
| Glaze | 2081.79 | 0.05465 | 101.88ms | 2158 | 320 | 93.403 | 988.587 | 0.0721245 | 1.15804 | 3(Loss) | true |
| simdjson (ondemand) | 2058.81 | 0.0730191 | 111.79ms | 2158 | 160 | 85.2437 | 999.619 | 0.088081 | 1.16889 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3772.05 | 0.158022 | 62.9128ms | 2158 | 40 | 29.7333 | 545.6 | 0.0366435 | 0.624942 | 1(Win) | true |
| Jsonifier (two-stage) | 3607.64 | 0.0334814 | 65.4225ms | 2158 | 640 | 23.3477 | 570.464 | 0.066602 | 0.654262 | 2(Loss) | true |
| simdjson (ondemand) | 2773.2 | 0.0756586 | 83.0958ms | 2158 | 160 | 50.4401 | 742.112 | 0.150135 | 0.861408 | 3(Loss) | true |
| Glaze | 2542.8 | 0.084733 | 88.7442ms | 2158 | 160 | 75.2496 | 809.356 | 0.265708 | 0.942409 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14214.3 | 0.18238 | 21.576ms | 2866 | 160 | 19.6778 | 192.287 | 0.123666 | 0.151045 | 1(Win) | true |
| Glaze | 4457.32 | 0.125211 | 66.0267ms | 2866 | 320 | 188.643 | 613.2 | 0.309787 | 0.532193 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15526.8 | 0.141569 | 27.649ms | 2866 | 640 | 39.747 | 176.033 | 0.038153 | 0.136815 | 1(Win) | true |
| Glaze | 5136.58 | 0.0534339 | 56.1565ms | 2866 | 1280 | 103.478 | 532.111 | 0.0270077 | 0.458679 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2382.85 | 0.0783726 | 176.699ms | 4390 | 160 | 303.377 | 1756.98 | 0.0694143 | 1.02343 | 1(Win) | true |
| Jsonifier (two-stage) | 2054.22 | 0.105627 | 203.193ms | 4390 | 30 | 139.03 | 2038.07 | 0.114619 | 1.19 | 2(Loss) | true |
| Glaze | 1659.25 | 0.0905386 | 260.363ms | 4390 | 80 | 417.504 | 2523.2 | 0.316072 | 1.47676 | 3(Loss) | true |
| simdjson (ondemand) | 1448.51 | 0.164631 | 290.899ms | 4390 | 30 | 679.252 | 2890.3 | 0.286835 | 1.69481 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2724.9 | 0.225138 | 170.969ms | 4390 | 4890 | 58510.5 | 1536.43 | 0.668839 | 0.893327 | 1(Win) | true |
| Jsonifier (two-stage) | 2366.45 | 0.0644193 | 197.362ms | 4390 | 80 | 103.91 | 1769.16 | 0.18475 | 1.02785 | 2(Loss) | true |
| Glaze | 1798.71 | 0.200177 | 247.146ms | 4390 | 40 | 868.353 | 2327.57 | 0.136936 | 1.36011 | 3(Loss) | true |
| simdjson (ondemand) | 1606.12 | 0.172116 | 276.436ms | 4390 | 4890 | 98429.1 | 2606.67 | 0.0370814 | 1.52577 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11439.5 | 0.117481 | 39.1404ms | 4390 | 160 | 29.5783 | 365.981 | 0.015372 | 0.201331 | 1(Win) | true |
| Glaze | 2913.1 | 0.244079 | 147.389ms | 4390 | 40 | 492.199 | 1437.17 | 0.137611 | 0.834465 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12276.3 | 0.0441908 | 36.7999ms | 4390 | 640 | 14.5357 | 341.033 | 0.0435448 | 0.186499 | 1(Win) | true |
| Glaze | 3189.81 | 0.153486 | 134.512ms | 4390 | 320 | 1298.64 | 1312.5 | 0.0240418 | 0.760401 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3861.92 | 0.0498027 | 240.359ms | 9378 | 160 | 212.833 | 2315.83 | 0.120492 | 0.633992 | 1(Win) | true |
| Jsonifier (two-stage) | 3451.56 | 0.150655 | 263.056ms | 9378 | 4890 | 74518.7 | 2591.17 | 0.793523 | 0.709707 | 2(Loss) | true |
| simdjson (ondemand) | 2896.75 | 0.0921663 | 315.302ms | 9378 | 40 | 323.895 | 3087.45 | 0.102999 | 0.847923 | 3(Loss) | true |
| Glaze | 2573.43 | 0.331015 | 353.062ms | 9378 | 640 | 84697.6 | 3475.34 | 0.229776 | 0.954997 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4143.48 | 0.0999279 | 231.763ms | 9378 | 30 | 139.568 | 2158.47 | 0.02317 | 0.590144 | 1(Win) | true |
| Jsonifier (two-stage) | 3578.71 | 0.0425545 | 262.281ms | 9378 | 160 | 180.958 | 2499.1 | 0.583089 | 0.684421 | 2(Loss) | true |
| simdjson (ondemand) | 3094.21 | 0.150261 | 310.578ms | 9378 | 4890 | 92240.6 | 2890.42 | 0.0224625 | 0.792779 | 3(Loss) | true |
| Glaze | 2776.81 | 0.0508847 | 346.455ms | 9378 | 30 | 80.5793 | 3220.8 | 0.0537879 | 0.884407 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15601.3 | 0.123852 | 73.9219ms | 11521 | 160 | 121.726 | 704.256 | 0.3089 | 0.152729 | 1(Win) | true |
| Glaze | 4893.9 | 0.164429 | 229.372ms | 11521 | 4890 | 66639.9 | 2245.1 | 0.0943577 | 0.500054 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17816.6 | 0.0650534 | 64.8611ms | 11521 | 160 | 25.7508 | 616.688 | 0.0588164 | 0.132898 | 1(Win) | true |
| Glaze | 5901.79 | 0.0488972 | 190.373ms | 11521 | 80 | 66.2935 | 1861.69 | 0.101284 | 0.413569 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2723.42 | 0.363609 | 165.949ms | 4669 | 2560 | 90474.7 | 1634.97 | 0.212108 | 0.894113 | 1(Win) | true |
| Jsonifier (two-stage) | 2543 | 0.147295 | 176.78ms | 4669 | 30 | 199.551 | 1750.97 | 0.0914617 | 0.957985 | 2(Loss) | true |
| Glaze | 1660.74 | 0.0613007 | 282.457ms | 4669 | 80 | 216.104 | 2681.15 | 0.0615029 | 1.47567 | 3(Loss) | true |
| simdjson (ondemand) | 1563.26 | 0.0466154 | 285.011ms | 4669 | 80 | 141.037 | 2848.34 | 0.138923 | 1.56791 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3015.21 | 0.135297 | 160.017ms | 4669 | 40 | 159.679 | 1476.75 | 0.00789961 | 0.805628 | 1(Win) | true |
| Jsonifier (two-stage) | 2747.91 | 0.136803 | 169.376ms | 4669 | 30 | 147.421 | 1620.4 | 0.117393 | 0.886128 | 2(Loss) | true |
| Glaze | 1725.19 | 0.100297 | 266.326ms | 4669 | 30 | 201.034 | 2581 | 0.00774954 | 1.42053 | 3(Loss) | true |
| simdjson (ondemand) | 1706.04 | 0.0789393 | 262.399ms | 4669 | 30 | 127.344 | 2609.97 | 0.089321 | 1.43631 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16383 | 0.0470918 | 30.2994ms | 4669 | 1280 | 20.9681 | 271.788 | 0.000574901 | 0.136242 | 1(Win) | true |
| Glaze | 3798.36 | 0.0843419 | 122.366ms | 4669 | 320 | 312.819 | 1172.27 | 0.151378 | 0.63741 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17405.3 | 0.155252 | 30.7377ms | 4669 | 160 | 25.2396 | 255.825 | 0.175593 | 0.127566 | 1(Win) | true |
| Glaze | 4109.04 | 0.133338 | 112.518ms | 4669 | 80 | 167.019 | 1083.64 | 0.327677 | 0.5881 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3800.59 | 0.0644024 | 202.839ms | 7932 | 80 | 131.449 | 1990.36 | 0.0169596 | 0.642937 | 1(Win) | true |
| Jsonifier | 3734.84 | 0.154953 | 203.24ms | 7932 | 30 | 295.49 | 2025.4 | 0.065874 | 0.653917 | 2(Loss) | true |
| simdjson (ondemand) | 2595.81 | 0.0859147 | 292.47ms | 7932 | 30 | 188.051 | 2914.13 | 0.601834 | 0.945306 | 3(Loss) | true |
| Glaze | 2034.79 | 0.618061 | 372.491ms | 7932 | 80 | 42235.8 | 3717.61 | 0.135013 | 1.20792 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 4038.44 | 0.110178 | 195.891ms | 7932 | 30 | 127.775 | 1873.13 | 0.246747 | 0.604421 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4027.69 | 0.0981357 | 193.654ms | 7932 | 30 | 101.913 | 1878.13 | 0.111688 | 0.605946 | 1(Tie) | true |
| simdjson (ondemand) | 2800.96 | 0.0369907 | 275.076ms | 7932 | 160 | 159.683 | 2700.7 | 0.120195 | 0.875399 | 3(Loss) | true |
| Glaze | 2156.19 | 0.0600574 | 355.558ms | 7932 | 30 | 133.183 | 3508.3 | 0.190387 | 1.13937 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16451.9 | 0.0904178 | 56.7594ms | 9249 | 320 | 75.1996 | 536.141 | 0.339798 | 0.143305 | 1(Win) | true |
| Glaze | 4037.64 | 0.0820641 | 221.655ms | 9249 | 40 | 128.558 | 2184.57 | 0.0904884 | 0.60592 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20059.8 | 0.0805417 | 47.0256ms | 9249 | 160 | 20.0678 | 439.712 | 0.136267 | 0.116032 | 1(Win) | true |
| Glaze | 4402.01 | 0.112147 | 204.158ms | 9249 | 40 | 201.987 | 2003.75 | 0.0291036 | 0.55553 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1035.63 | 0.274927 | 425.387ms | 4604 | 1280 | 173905 | 4239.68 | 0.171352 | 2.375 | 1(Win) | true |
| Jsonifier (two-stage) | 912.447 | 0.191909 | 487.782ms | 4604 | 4890 | 417018 | 4812.02 | 0.508403 | 2.69721 | 2(Loss) | true |
| Glaze | 655.65 | 0.110084 | 675.135ms | 4604 | 4890 | 265758 | 6696.74 | 0.123205 | 3.76041 | 3(Loss) | true |
| simdjson (ondemand) | 635.718 | 0.0628791 | 704.8ms | 4604 | 40 | 754.421 | 6906.7 | 0.0864642 | 3.87908 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1330.81 | 0.035505 | 411.771ms | 4604 | 320 | 439.103 | 3299.28 | 0.124115 | 1.84586 | 1(Win) | true |
| Jsonifier (two-stage) | 1103.29 | 0.125432 | 463.251ms | 4604 | 30 | 747.54 | 3979.67 | 0.161394 | 2.22858 | 2(Loss) | true |
| Glaze | 733 | 0.162085 | 699.763ms | 4604 | 30 | 2827.93 | 5990.07 | 0.239859 | 3.36292 | 3(Loss) | true |
| simdjson (ondemand) | 673.274 | 0.0629141 | 754.675ms | 4604 | 80 | 1346.7 | 6521.44 | 0.0546574 | 3.66145 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2759.99 | 0.0535999 | 172.945ms | 4918 | 160 | 132.743 | 1699.34 | 0.0231761 | 0.883933 | 1(Win) | true |
| Glaze | 869.506 | 0.0672289 | 521.948ms | 4604 | 30 | 345.747 | 5049.67 | 0.0725594 | 2.83376 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2957.06 | 0.036537 | 161.928ms | 4918 | 160 | 53.7333 | 1586.09 | 0.109271 | 0.823382 | 1(Win) | true |
| Glaze | 891.385 | 0.143096 | 496.293ms | 4604 | 4890 | 242944 | 4925.72 | 0.0487851 | 2.76294 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3259.38 | 0.0825537 | 534.327ms | 18245 | 30 | 582.654 | 5338.37 | 0.0754967 | 0.75565 | 1(Win) | true |
| Jsonifier | 2900.56 | 0.069636 | 624.099ms | 18245 | 30 | 523.495 | 5998.77 | 0.117384 | 0.849749 | 2(Loss) | true |
| simdjson (ondemand) | 2170.24 | 0.153494 | 807.843ms | 18245 | 30 | 4543.36 | 8017.43 | 0.409951 | 1.1368 | 3(Loss) | true |
| Glaze | 1768.16 | 0.083956 | 1041.65ms | 18245 | 40 | 2730.29 | 9840.62 | 0.910362 | 1.39623 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3869.92 | 0.111854 | 539.513ms | 18245 | 30 | 758.764 | 4496.17 | 0.309673 | 0.63571 | 1(Win) | true |
| Jsonifier | 3259.55 | 0.320134 | 612.64ms | 18245 | 640 | 186903 | 5338.09 | 0.0417283 | 0.7558 | 2(Loss) | true |
| simdjson (ondemand) | 2382.45 | 0.303798 | 814.799ms | 18245 | 640 | 315058 | 7303.32 | 0.726118 | 1.03527 | 3(Loss) | true |
| Glaze | 1955.89 | 0.0883668 | 986.31ms | 18245 | 30 | 1853.96 | 8896.1 | 0.239978 | 1.2622 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8780.28 | 0.147069 | 273.339ms | 24893 | 4890 | 77319.3 | 2703.76 | 0.0637739 | 0.279162 | 1(Win) | true |
| Glaze | 3816.22 | 0.0981487 | 629.285ms | 24579 | 40 | 1453.75 | 6142.3 | 0.282995 | 0.646078 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9061.95 | 0.0418592 | 263.463ms | 24893 | 80 | 96.2019 | 2619.72 | 0.0962914 | 0.270421 | 1(Win) | true |
| Glaze | 4322.86 | 0.0579146 | 549.635ms | 24579 | 80 | 788.956 | 5422.43 | 0.0461261 | 0.569969 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1204.16 | 0.13432 | 99.3039ms | 1219 | 80 | 134.526 | 965.425 | 0.111226 | 2.0003 | 1(Win) | true |
| Jsonifier (two-stage) | 1156.27 | 0.119646 | 104.506ms | 1219 | 80 | 115.764 | 1005.41 | 0.234427 | 2.08247 | 2(Loss) | true |
| Glaze | 905.048 | 0.269238 | 131.026ms | 1219 | 4890 | 58485.1 | 1284.49 | 0.300884 | 2.68049 | 3(Loss) | true |
| simdjson (ondemand) | 886.953 | 0.106757 | 135.194ms | 1219 | 40 | 78.3179 | 1310.7 | 0.0863931 | 2.73638 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1483.33 | 0.0279171 | 87.2164ms | 1219 | 640 | 30.6372 | 783.727 | 0.0332834 | 1.61417 | 1(Win) | true |
| Jsonifier (two-stage) | 1445.1 | 0.0584037 | 89.8208ms | 1219 | 160 | 35.3193 | 804.462 | 0.0139825 | 1.65846 | 2(Loss) | true |
| simdjson (ondemand) | 1116.13 | 0.0736221 | 117.587ms | 1219 | 160 | 94.0833 | 1041.57 | 0.0967025 | 2.16082 | 3(Loss) | true |
| Glaze | 952.61 | 0.155969 | 136.102ms | 1219 | 80 | 289.829 | 1220.36 | 0.167238 | 2.54366 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1778.72 | 0.27384 | 69.3648ms | 1251 | 4890 | 16497 | 670.734 | 0.0574567 | 1.33645 | 1(Win) | true |
| Glaze | 795.14 | 0.168321 | 142.045ms | 1181 | 30 | 170.533 | 1416.47 | 0.091862 | 3.05569 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1875.12 | 0.0926256 | 65.2323ms | 1251 | 80 | 27.7848 | 636.25 | 0.0786473 | 1.26487 | 1(Win) | true |
| Glaze | 851.293 | 0.0566643 | 141.993ms | 1181 | 30 | 16.8609 | 1323.03 | 0.145916 | 2.85092 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1978.24 | 0.15266 | 109.393ms | 2157 | 40 | 100.797 | 1039.85 | 0.123568 | 1.22098 | 1(Win) | true |
| Jsonifier | 1874.93 | 0.0741393 | 113.576ms | 2157 | 160 | 105.864 | 1097.15 | 0.012534 | 1.29021 | 2(Loss) | true |
| simdjson (ondemand) | 1439.87 | 0.0947272 | 148.336ms | 2157 | 40 | 73.259 | 1428.65 | 0.00816688 | 1.68718 | 3(Loss) | true |
| Glaze | 1398.67 | 0.041249 | 153.137ms | 2157 | 160 | 58.8866 | 1470.74 | 0.0425138 | 1.73856 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2307.42 | 0.334097 | 97.7772ms | 2157 | 2560 | 22710.7 | 891.504 | 0.167967 | 1.03953 | 1(Win) | true |
| Jsonifier | 2145.69 | 0.0715388 | 105.781ms | 2157 | 80 | 37.6304 | 958.7 | 0.156217 | 1.12288 | 2(Loss) | true |
| simdjson (ondemand) | 1836.62 | 0.150528 | 126.672ms | 2157 | 30 | 85.2747 | 1120.03 | 0.0624591 | 1.31463 | 3(Loss) | true |
| Glaze | 1737.73 | 0.0405866 | 131.732ms | 2157 | 320 | 73.8677 | 1183.78 | 0.107064 | 1.39317 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3094.84 | 0.0918058 | 81.1691ms | 2566 | 80 | 42.1568 | 790.712 | 0.064773 | 0.772564 | 1(Win) | true |
| Glaze | 1498.24 | 0.0527131 | 163.654ms | 2507 | 80 | 56.607 | 1595.78 | 0.0548022 | 1.62559 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3504.14 | 0.0409568 | 72.5124ms | 2566 | 320 | 26.179 | 698.353 | 0.0201326 | 0.679182 | 1(Win) | true |
| Glaze | 1588.06 | 0.089841 | 153.013ms | 2507 | 40 | 73.1788 | 1505.53 | 0.0735636 | 1.52995 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3829.54 | 0.100834 | 89.5212ms | 3450 | 320 | 240.164 | 859.156 | 0.294759 | 0.627113 | 1(Win) | true |
| Jsonifier (two-stage) | 2961.81 | 0.329815 | 113.644ms | 3450 | 2560 | 34364 | 1110.87 | 0.0719621 | 0.815023 | 2(Loss) | true |
| simdjson (ondemand) | 2276.62 | 0.171278 | 146.692ms | 3450 | 40 | 245.087 | 1445.2 | 0.273721 | 1.06636 | 3(Loss) | true |
| Glaze | 1898.95 | 0.127218 | 174.899ms | 3450 | 30 | 145.757 | 1732.63 | 0.0192348 | 1.28413 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4188.04 | 0.106604 | 90.6919ms | 3450 | 320 | 224.445 | 785.612 | 0.0405899 | 0.570291 | 1(Win) | true |
| Jsonifier (two-stage) | 3625.07 | 0.381386 | 102.278ms | 3450 | 2560 | 30674.3 | 907.617 | 0.17569 | 0.663143 | 2(Loss) | true |
| simdjson (ondemand) | 2827.81 | 0.279407 | 128.342ms | 3450 | 4890 | 51679.9 | 1163.51 | 0.180303 | 0.855679 | 3(Loss) | true |
| Glaze | 2326.4 | 0.0747217 | 152.184ms | 3450 | 80 | 89.3411 | 1414.28 | 0.15048 | 1.04496 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13517.8 | 0.128805 | 26.8794ms | 3450 | 640 | 62.903 | 243.395 | 0.0764516 | 0.163718 | 1(Win) | true |
| Glaze | 5546.18 | 0.152641 | 62.3676ms | 3450 | 30 | 24.5989 | 593.233 | 0.00561924 | 0.427527 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18140.8 | 0.125259 | 20.461ms | 3450 | 320 | 16.5156 | 181.369 | 0.0860763 | 0.116795 | 1(Win) | true |
| Glaze | 6398.28 | 0.0518024 | 54.3493ms | 3450 | 1280 | 90.8283 | 514.228 | 0.0916796 | 0.367816 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3801.12 | 0.0446434 | 112.407ms | 4321 | 320 | 74.9567 | 1084.11 | 0.316639 | 0.635691 | 1(Win) | true |
| Jsonifier (two-stage) | 3567.01 | 0.119643 | 118.504ms | 4321 | 320 | 611.34 | 1155.26 | 0.0332828 | 0.677915 | 2(Loss) | true |
| simdjson (ondemand) | 2796.25 | 0.259827 | 150.844ms | 4321 | 40 | 586.472 | 1473.7 | 0.0814941 | 0.869012 | 3(Loss) | true |
| Glaze | 2118.99 | 0.100723 | 198.087ms | 4321 | 80 | 306.942 | 1944.71 | 0.369507 | 1.15287 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4391.92 | 0.0920848 | 106.841ms | 4321 | 80 | 59.7209 | 938.275 | 0.0692281 | 0.548047 | 1(Win) | true |
| Jsonifier (two-stage) | 4067.16 | 0.0636493 | 147.446ms | 4321 | 640 | 266.167 | 1013.2 | 0.0825732 | 0.59214 | 2(Loss) | true |
| simdjson (ondemand) | 3453.65 | 0.0614723 | 131.521ms | 4321 | 640 | 344.31 | 1193.18 | 0.198 | 0.701462 | 3(Loss) | true |
| Glaze | 2398.75 | 0.199765 | 184.666ms | 4321 | 4890 | 57590 | 1717.91 | 0.116405 | 1.01473 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17764.3 | 0.05787 | 27.2814ms | 4654 | 640 | 13.3797 | 249.85 | 0.213422 | 0.125011 | 1(Win) | true |
| Glaze | 4754.48 | 0.078288 | 95.8053ms | 4654 | 160 | 85.4588 | 933.519 | 0.0582134 | 0.505946 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19168.2 | 0.086443 | 25.5797ms | 4654 | 640 | 25.6407 | 231.55 | 0.0377745 | 0.115121 | 1(Win) | true |
| Glaze | 5286.8 | 0.161394 | 87.964ms | 4654 | 40 | 73.4353 | 839.525 | 0.0268081 | 0.453604 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 8647.07 | 0.0406593 | 34.5405ms | 2889 | 1280 | 21.4826 | 318.624 | 0.121713 | 0.262254 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 8627.08 | 0.114016 | 34.595ms | 2889 | 160 | 21.2137 | 319.363 | 0.0352388 | 0.262989 | 1(Tie) | true |
| simdjson (ondemand) | 7471.51 | 0.0515846 | 39.0566ms | 2889 | 1280 | 46.3158 | 368.756 | 0.0918631 | 0.308504 | 3(Loss) | true |
| Glaze | 3568.7 | 0.0322653 | 80.2503ms | 2889 | 640 | 39.7123 | 772.036 | 0.0103207 | 0.670785 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8888.39 | 0.0458272 | 33.8369ms | 2889 | 1280 | 25.8288 | 309.973 | 0.0418558 | 0.254933 | 1(Win) | true |
| Jsonifier | 8674.87 | 0.115492 | 34.4928ms | 2889 | 320 | 43.0552 | 317.603 | 0.040325 | 0.261301 | 2(Loss) | true |
| simdjson (ondemand) | 7696.8 | 0.114581 | 38.6472ms | 2889 | 160 | 26.9168 | 357.962 | 0.290677 | 0.29796 | 3(Loss) | true |
| Glaze | 3640.55 | 0.0804504 | 79.349ms | 2889 | 80 | 29.6557 | 756.8 | 0.00990917 | 0.657593 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10128.6 | 0.0692835 | 38.6764ms | 3808 | 320 | 19.747 | 358.547 | 0.188774 | 0.226564 | 1(Win) | true |
| Jsonifier (two-stage) | 10046.4 | 0.0961933 | 38.7032ms | 3808 | 160 | 19.3456 | 361.481 | 0.119159 | 0.228458 | 2(Loss) | true |
| simdjson (ondemand) | 9107.52 | 0.0898125 | 42.6492ms | 3808 | 2560 | 328.328 | 398.746 | 0.102869 | 0.254222 | 3(Loss) | true |
| Glaze | 4104.84 | 0.306578 | 91.5361ms | 3808 | 4890 | 35974.3 | 884.71 | 0.179615 | 0.585518 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10322.7 | 0.0924708 | 38.269ms | 3808 | 640 | 67.7317 | 351.805 | 0.106923 | 0.221912 | 1(Win) | true |
| Jsonifier | 10267.8 | 0.0728772 | 38.1775ms | 3808 | 640 | 42.5213 | 353.689 | 0.0278239 | 0.22313 | 2(Loss) | true |
| simdjson (ondemand) | 9444.67 | 0.111235 | 41.644ms | 3808 | 160 | 29.2703 | 384.512 | 0.0487393 | 0.244152 | 3(Loss) | true |
| Glaze | 4196.5 | 0.3098 | 88.7427ms | 3808 | 4890 | 35147.1 | 865.385 | 0.173896 | 0.572335 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2827.41 | 0.117981 | 105.049ms | 2889 | 40 | 52.8692 | 974.45 | 0.0290847 | 0.850225 | 1(Win) | true |
| Jsonifier (two-stage) | 2473.14 | 0.171749 | 117.803ms | 2889 | 30 | 109.826 | 1114.03 | 0.384501 | 0.975551 | 2(Loss) | true |
| Glaze | 2205.01 | 0.112448 | 131.954ms | 2889 | 30 | 59.2241 | 1249.5 | 0.00800256 | 1.09915 | 3(Loss) | true |
| simdjson (ondemand) | 2170.1 | 0.129979 | 130.8ms | 2889 | 30 | 81.6966 | 1269.6 | 0.0315159 | 1.11712 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3128.5 | 0.154309 | 96.2404ms | 2889 | 30 | 55.4023 | 880.667 | 0.154945 | 0.768513 | 1(Win) | true |
| Jsonifier (two-stage) | 2821.61 | 0.133476 | 106.138ms | 2889 | 40 | 67.9462 | 976.45 | 0.379187 | 0.854924 | 2(Loss) | true |
| Glaze | 2356.78 | 0.0611988 | 124.443ms | 2889 | 80 | 40.9479 | 1169.04 | 0.112398 | 1.02671 | 3(Loss) | true |
| simdjson (ondemand) | 2331.92 | 0.107573 | 126.215ms | 2889 | 40 | 64.6154 | 1181.5 | 0.0931887 | 1.0374 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11495 | 0.107263 | 28.2415ms | 2963 | 640 | 44.4962 | 245.823 | 0.18786 | 0.192514 | 1(Win) | true |
| Glaze | 5137.03 | 0.0896443 | 57.7828ms | 2963 | 320 | 77.8099 | 550.072 | 0.343746 | 0.459807 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13350.4 | 0.055853 | 23.7509ms | 2963 | 2560 | 35.7771 | 211.659 | 0.613364 | 0.163204 | 1(Win) | true |
| Glaze | 5853.62 | 0.205704 | 51.2447ms | 2963 | 30 | 29.5816 | 482.733 | 0.0621075 | 0.400945 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3193.08 | 0.118365 | 118.285ms | 3808 | 30 | 54.3678 | 1137.33 | 0.0351576 | 0.756495 | 1(Win) | true |
| Jsonifier (two-stage) | 3171.96 | 0.0512348 | 118.406ms | 3808 | 160 | 55.054 | 1144.91 | 0.115052 | 0.762172 | 2(Loss) | true |
| simdjson (ondemand) | 2803.24 | 0.0727901 | 133.15ms | 3808 | 80 | 71.1392 | 1295.5 | 0.137201 | 0.865047 | 3(Loss) | true |
| Glaze | 2319.6 | 0.0611095 | 160.036ms | 3808 | 80 | 73.2277 | 1565.61 | 0.0343434 | 1.04906 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3512.95 | 0.0384145 | 111.465ms | 3808 | 320 | 50.465 | 1033.77 | 0.00937014 | 0.685517 | 1(Win) | true |
| Jsonifier | 3478.7 | 0.0723941 | 110.273ms | 3808 | 80 | 45.6937 | 1043.95 | 0.00957992 | 0.693569 | 2(Loss) | true |
| simdjson (ondemand) | 3006.53 | 0.027082 | 128.973ms | 3808 | 640 | 68.4864 | 1207.9 | 0.178701 | 0.805296 | 3(Loss) | true |
| Glaze | 2525.53 | 0.0820567 | 151.51ms | 3808 | 40 | 55.6897 | 1437.95 | 0.0868538 | 0.962861 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9573.48 | 0.118642 | 46.2203ms | 4300 | 160 | 41.3233 | 428.35 | 0.131146 | 0.242333 | 1(Win) | true |
| Glaze | 4083.92 | 0.132475 | 104.439ms | 4300 | 30 | 53.0851 | 1004.13 | 0.0365024 | 0.590915 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12441.3 | 0.229198 | 35.7711ms | 4300 | 80 | 45.6581 | 329.613 | 0.049276 | 0.183855 | 1(Win) | true |
| Glaze | 4522.15 | 0.142795 | 93.9805ms | 4300 | 40 | 67.0712 | 906.825 | 0.421852 | 0.531174 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4550.91 | 0.202158 | 98.8202ms | 4557 | 40 | 149.074 | 954.95 | 0.155573 | 0.52889 | 1(Win) | true |
| Jsonifier (two-stage) | 3057.65 | 0.412756 | 145.177ms | 4557 | 1280 | 44053.4 | 1421.32 | 0.107948 | 0.793903 | 2(Loss) | true |
| simdjson (ondemand) | 2929.68 | 0.135106 | 151.319ms | 4557 | 80 | 321.332 | 1483.4 | 0.416314 | 0.830503 | 3(Loss) | true |
| Glaze | 2408.1 | 0.134976 | 185.203ms | 4557 | 30 | 178.01 | 1804.7 | 0.109094 | 1.01158 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6297.68 | 0.0616287 | 80.2234ms | 4557 | 320 | 57.8779 | 690.078 | 0.0774969 | 0.378106 | 1(Win) | true |
| Jsonifier (two-stage) | 4193.39 | 0.132481 | 115.527ms | 4557 | 160 | 301.618 | 1036.37 | 0.109274 | 0.574642 | 2(Loss) | true |
| simdjson (ondemand) | 3312.89 | 0.115872 | 148.996ms | 4557 | 80 | 184.838 | 1311.81 | 0.0142912 | 0.731934 | 3(Loss) | true |
| Glaze | 2966.6 | 0.187213 | 159.525ms | 4557 | 4890 | 36780.9 | 1464.94 | 0.0283524 | 0.819907 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20230.7 | 0.206858 | 24.783ms | 4743 | 320 | 68.4505 | 223.584 | 0.051741 | 0.108284 | 1(Win) | true |
| Glaze | 6262.22 | 0.155832 | 75.7201ms | 4743 | 80 | 101.357 | 722.312 | 0.209836 | 0.381162 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24608.1 | 0.298465 | 21.2696ms | 4743 | 80 | 24.0783 | 183.812 | 0.237449 | 0.0868411 | 1(Win) | true |
| Glaze | 8021.82 | 0.0395639 | 59.3383ms | 4743 | 640 | 31.8521 | 563.872 | 0.112377 | 0.29475 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4329.79 | 0.0528736 | 120.415ms | 5312 | 640 | 244.929 | 1170.02 | 0.0627269 | 0.558711 | 1(Win) | true |
| Jsonifier (two-stage) | 3331.47 | 0.411216 | 152.993ms | 5312 | 1280 | 50048.9 | 1520.62 | 0.0219331 | 0.730122 | 2(Loss) | true |
| simdjson (ondemand) | 3192.74 | 0.204369 | 161.586ms | 5312 | 30 | 315.459 | 1586.7 | 0.10515 | 0.761596 | 3(Loss) | true |
| Glaze | 2442.44 | 0.0704872 | 210.144ms | 5312 | 40 | 85.4968 | 2074.12 | 0.163791 | 1.0008 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5784.62 | 0.118961 | 105.684ms | 5312 | 160 | 173.657 | 875.756 | 0.161741 | 0.415281 | 1(Win) | true |
| Jsonifier (two-stage) | 4099.86 | 0.220955 | 140.52ms | 5312 | 30 | 223.62 | 1235.63 | 0.0215767 | 0.59043 | 2(Loss) | true |
| simdjson (ondemand) | 3579.84 | 0.116504 | 156.578ms | 5312 | 80 | 217.453 | 1415.12 | 0.021195 | 0.677341 | 3(Loss) | true |
| Glaze | 2951.61 | 0.0807273 | 188.117ms | 5312 | 40 | 76.7891 | 1716.33 | 0.139543 | 0.826421 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21345.9 | 0.0942052 | 28.8124ms | 5865 | 640 | 38.9975 | 262.031 | 0.144097 | 0.104825 | 1(Win) | true |
| Glaze | 4907.59 | 0.17098 | 118.76ms | 5865 | 40 | 151.897 | 1139.72 | 0.0883934 | 0.49228 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23194.3 | 0.230764 | 26.9899ms | 5865 | 40 | 12.3872 | 241.15 | 0.0345686 | 0.095179 | 1(Win) | true |
| Glaze | 6630.03 | 0.0600694 | 88.008ms | 5865 | 160 | 41.0896 | 843.631 | 0.0466515 | 0.361524 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 28339.8 | 0.077966 | 1593.16ms | 466906 | 30 | 4501.93 | 15712.1 | 0.162134 | 0.0871926 | 1(Win) | true |
| simdjson (ondemand) | 23113.8 | 0.11349 | 1899.97ms | 466906 | 4890 | 2.33746e+06 | 19264.5 | 0.213344 | 0.106955 | 2(Loss) | true |
| Glaze | 2834.81 | 0.417499 | 8174.36ms | 466906 | 80 | 3.44043e+07 | 157075 | 0.102126 | 0.873207 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 28373.1 | 0.10233 | 1616.49ms | 466906 | 2560 | 660218 | 15693.6 | 0.250756 | 0.0871147 | 1(Win) | true |
| simdjson (ondemand) | 23316.1 | 0.214261 | 1925.25ms | 466906 | 640 | 1.07155e+06 | 19097.4 | 0.0822324 | 0.106029 | 2(Loss) | true |
| Glaze | 2797.61 | 0.073959 | 8166.51ms | 466906 | 2560 | 3.54738e+07 | 159163 | 0.0926066 | 0.884816 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5993.47 | 0.111158 | 5646.68ms | 699405 | 640 | 9.79396e+06 | 111288 | 0.243064 | 0.412965 | 1(Win) | true |
| Glaze | 3918.79 | 0.0521285 | 8683.51ms | 699405 | 1280 | 1.00766e+07 | 170207 | 1.47945 | 0.631659 | 2(Loss) | true |
| simdjson (ondemand) | 2618.61 | 0.264018 | 7257.44ms | 767297 | 40 | 2.17727e+07 | 279443 | 0.0915424 | 0.945302 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6020.74 | 0.147289 | 5474.72ms | 699405 | 320 | 8.52017e+06 | 110784 | 0.00751234 | 0.411098 | 1(Win) | true |
| Glaze | 4031.42 | 0.319875 | 8665.12ms | 699405 | 30 | 8.40281e+06 | 165452 | 0.392466 | 0.614032 | 2(Loss) | true |
| simdjson (ondemand) | 2648.24 | 0.0979246 | 7074.27ms | 767297 | 320 | 2.34285e+07 | 276316 | 0.277469 | 0.934761 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6538.14 | 0.185317 | 9489.67ms | 631514 | 80 | 2.33119e+06 | 92114.7 | 0.159952 | 0.37856 | 1(Win) | true |
| Glaze | 2495.27 | 0.153726 | 6039.96ms | 631514 | 160 | 2.20267e+07 | 241361 | 0.248328 | 0.992091 | 2(Loss) | true |
