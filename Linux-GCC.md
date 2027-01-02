# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-56-generic using the GCC 16.2.1 compiler).  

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
| **simdjson (reflection)** | `haswell` |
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
* **simdjson (reflection):** The C++26 static reflection API (P2996). Minified serialization only, for now.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. On the Sparse tests that means skipping unwanted values straight from the bytes vs. walking the structural index.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1642.19 | 277430 | 0.353538 | 0.385848 | 3.07842e+08 | 3.09092 | 7.25645 | 1.37212 | 0.0444001 | 0.370861 | 0.00177495 | 320 | 7267.4ms | 477723 |
| Glaze | 2(Loss) | true | 1597.26 | 285234 | 0.260023 | 0.141004 | 3.52052e+08 | 3.1651 | 8.76836 | 1.37212 | 0.0436968 | 0.371012 | 0.00250266 | 640 | 7490.35ms | 477723 |
| simdjson (reflection) | 3(Loss) | true | 937.531 | 485949 | 0.167609 | 0.0551773 | 4.24578e+08 | 5.4225 | 16.7227 | 4.72134 | 0.0509216 | 0.371645 | 0.00366586 | 640 | 6269.25ms | 477723 |
| simdjson (ondemand) | 4(Loss) | true | 563.415 | 808626 | 0.102308 | 0.00440736 | 2.19009e+08 | 9.01832 | 44.2378 | 8.53585 | 0.0570447 | 0.371223 | 0.0071072 | 320 | 5160.4ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1656.6 | 275016 | 0.157412 | 0.181588 | 2.39885e+08 | 3.10019 | 5.90896 | 1.09352 | 0.0447185 | 0.293498 | 3.7978e-05 | 1280 | 7273.65ms | 477723 |
| simdjson (reflection) | 2(Loss) | true | 267.265 | 1.70464e+06 | 0.218591 | 0.215452 | 1.11076e+09 | 19.0134 | 94.1071 | 20.8393 | 0.0503565 | 0.844161 | 0.00155689 | 80 | 5309.85ms | 477723 |
| Glaze | 3(Loss) | true | 34.7704 | 1.31029e+07 | 0.235434 | 0.121358 | 3.80653e+10 | 41.6788 | 99.583 | 21.4498 | 0.0765696 | 1.12032 | 0.64309 | 40 | 9252.56ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2311.68 | 197083 | 0.119607 | 0.665324 | 1.77811e+07 | 2.20825 | 4.02431 | 0.465381 | 0.0438273 | 0.101236 | 4.0014e-05 | 320 | 6709.45ms | 477723 |
| simdjson (reflection) | 2(Loss) | true | 1586.07 | 287246 | 0.53117 | 0.0625377 | 9.31186e+07 | 3.24627 | 7.23364 | 1.20942 | 0.0434088 | 0.370752 | 0.00015935 | 40 | 7004.7ms | 477723 |
| Glaze | 3(Loss) | true | 904.271 | 503823 | 0.40651 | 0.388853 | 3.35573e+08 | 5.69779 | 13.5601 | 2.51202 | 0.0470915 | 0.862684 | 0.156252 | 80 | 5646.17ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 868.719 | 1.56665e+06 | 0.0730615 | 0.66321 | 4.19248e+08 | 5.88193 | 14.2172 | 2.57845 | 0.094257 | 0.149196 | 0.00507392 | 320 | 9938.16ms | 1427089 |
| Glaze | 2(Loss) | true | 832.501 | 1.63481e+06 | 0.100126 | 0.0513191 | 4.28691e+08 | 6.10969 | 18.9128 | 2.51374 | 0.0933573 | 0.149085 | 0.00604434 | 160 | 5100.61ms | 1427089 |
| simdjson (ondemand) | 3(Loss) | true | 505.84 | 2.69053e+06 | 0.0849487 | 0.23168 | 8.35812e+08 | 10.1261 | 38.6436 | 7.62852 | 0.0977541 | 0.149393 | 0.0096459 | 160 | 8388.38ms | 1427089 |
| simdjson (reflection) | 4(Loss) | true | 491.513 | 2.76896e+06 | 0.112253 | 0.0826114 | 7.72892e+08 | 10.3702 | 40.8206 | 7.90115 | 0.0974573 | 0.149371 | 0.00964414 | 80 | 8616.69ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 486.447 | 2.64835e+06 | 0.0840706 | 0.101937 | 7.93156e+08 | 10.4006 | 42.5738 | 8.01863 | 0.0498507 | 0.233289 | 0.00116412 | 160 | 8200.28ms | 1350860 |
| simdjson (reflection) | 2(Loss) | true | 425.468 | 3.02791e+06 | 0.133444 | 0.131741 | 1.30609e+09 | 11.9009 | 44.7813 | 8.09219 | 0.0840161 | 0.416147 | 0.0138619 | 80 | 9389.6ms | 1350860 |
| Glaze | 3(Loss) | true | 89.7604 | 1.43516e+07 | 0.233432 | 0.241639 | 4.48934e+10 | 18.9022 | 45.9168 | 8.05454 | 0.0397406 | 0.389691 | 0.222609 | 40 | 10075.3ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1042.5 | 1.23575e+06 | 0.0574506 | 0.0400225 | 1.61288e+08 | 4.92307 | 11.5707 | 0.900926 | 0.0469102 | 0.103325 | 0.000410771 | 320 | 9097.27ms | 1350860 |
| Glaze | 2(Loss) | true | 814.162 | 1.58225e+06 | 0.55072 | 0.13952 | 1.21488e+10 | 6.31729 | 15.6481 | 1.36026 | 0.0288983 | 0.435639 | 0.150706 | 160 | 6131.09ms | 1350784 |
| simdjson (reflection) | 3(Loss) | true | 744.793 | 1.72972e+06 | 0.123728 | 0.24968 | 7.32837e+08 | 6.87859 | 14.0953 | 0.986459 | 0.0827417 | 0.193329 | 0.00396314 | 160 | 6362.58ms | 1350860 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 981.128 | 487611 | 0.211734 | 0.102991 | 3.41098e+08 | 5.21221 | 12.7873 | 2.27219 | 0.080172 | 0.384695 | 0.00350195 | 320 | 6317.26ms | 501648 |
| Glaze | 2(Loss) | true | 604.743 | 791094 | 0.0862588 | 0.150184 | 1.49009e+08 | 8.41589 | 26.9373 | 2.99273 | 0.103993 | 0.383587 | 0.006311 | 320 | 5051.47ms | 501648 |
| simdjson (reflection) | 3(Loss) | true | 570.49 | 838593 | 0.120188 | 0.0295582 | 1.62535e+08 | 8.97415 | 30.5361 | 7.1861 | 0.106971 | 0.38414 | 0.0062807 | 160 | 5351.27ms | 501648 |
| simdjson (ondemand) | 4(Loss) | true | 310.699 | 1.53978e+06 | 0.147608 | 0.238457 | 2.06634e+08 | 16.4981 | 65.7044 | 12.9362 | 0.105889 | 0.384391 | 0.0134139 | 40 | 9795.45ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1140.25 | 419565 | 0.106944 | 0.434215 | 1.28853e+08 | 4.46834 | 13.6907 | 1.9019 | 0.0426927 | 0.320404 | 0.000273869 | 640 | 5415.78ms | 501648 |
| simdjson (reflection) | 2(Loss) | true | 280.541 | 1.70531e+06 | 0.299088 | 0.15419 | 7.80414e+08 | 18.1076 | 94.6239 | 20.7025 | 0.0650065 | 0.92844 | 0.00304855 | 30 | 5339.24ms | 501648 |
| Glaze | 3(Loss) | true | 42.4289 | 1.12755e+07 | 0.218448 | 0.087241 | 2.42679e+10 | 38.5435 | 101.002 | 21.0924 | 0.103418 | 1.2591 | 0.720023 | 40 | 7901.61ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1712.5 | 279363 | 0.0881941 | 0.00466597 | 1.94252e+07 | 2.97943 | 9.64473 | 0.979133 | 0.0365613 | 0.126529 | 0.0003565 | 320 | 8833ms | 501648 |
| simdjson (reflection) | 2(Loss) | true | 1306.46 | 366186 | 0.236509 | 0.205613 | 1.2001e+08 | 3.9312 | 11.2224 | 1.58754 | 0.0567124 | 0.426447 | 0.000799191 | 160 | 8037.26ms | 501648 |
| Glaze | 3(Loss) | true | 776.628 | 616008 | 0.47669 | 0.00730022 | 3.44909e+08 | 6.63705 | 18.9312 | 2.86109 | 0.0791211 | 0.892947 | 0.189767 | 40 | 6377.4ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1771.67 | 3.29816e+06 | 0.317015 | 0.25289 | 3.27962e+09 | 2.88602 | 9.62062 | 1.70738 | 0.0294286 | 0.114325 | 0.0171115 | 30 | 10292.2ms | 6127099 |
| simdjson (ondemand) | 2(Loss) | true | 1516.26 | 3.85372e+06 | 0.320043 | 0.288957 | 4.56351e+09 | 3.34153 | 12.2568 | 2.06203 | 0.0258839 | 0.113879 | 0.0167732 | 30 | 5872.23ms | 6127099 |
| simdjson (reflection) | 3(Loss) | true | 1492.47 | 3.91516e+06 | 0.246411 | 0.236071 | 2.79217e+09 | 3.41692 | 10.8279 | 2.12061 | 0.0400728 | 0.114787 | 0.018057 | 30 | 5901.58ms | 6127099 |
| Glaze | 4(Loss) | true | 1404.51 | 4.16035e+06 | 0.255902 | 0.0107551 | 3.40038e+09 | 3.63812 | 12.703 | 2.53607 | 0.0393424 | 0.114946 | 0.0208121 | 30 | 6262.11ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3253.84 | 1.7958e+06 | 0.265981 | 0.0626529 | 3.65038e+09 | 1.56272 | 4.69609 | 0.56236 | 0.0198797 | 0.0766791 | 0.0116547 | 160 | 5628.73ms | 6127099 |
| Glaze | 2(Loss) | true | 2313.63 | 2.52558e+06 | 0.247619 | 0.28906 | 1.56442e+09 | 2.20143 | 7.71289 | 1.35904 | 0.0254392 | 0.0766104 | 0.0151133 | 40 | 7899.23ms | 6127099 |
| simdjson (reflection) | 3(Loss) | true | 2079.32 | 2.81017e+06 | 0.211251 | 0.280498 | 2.81938e+09 | 2.4614 | 7.32968 | 1.35252 | 0.0304444 | 0.107527 | 0.0139348 | 80 | 8781.64ms | 6127099 |
| simdjson (ondemand) | 4(Loss) | true | 2009.61 | 2.90765e+06 | 0.238175 | 0.0763839 | 7.67354e+09 | 2.51903 | 8.75434 | 1.29311 | 0.017239 | 0.110241 | 0.0155037 | 160 | 9053.55ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1998.27 | 2.92416e+06 | 0.399411 | 0.828627 | 2.18255e+10 | 2.55075 | 7.05075 | 1.44927 | 0.0215885 | 0.190428 | 0.0552159 | 160 | 9355.52ms | 6127099 |
| Glaze | 2(Loss) | true | 1784.46 | 3.27452e+06 | 0.222804 | 0.182856 | 8.51648e+09 | 2.85557 | 9.90467 | 2.06109 | 0.0263731 | 0.224438 | 0.101289 | 160 | 10222.6ms | 6127095 |
| simdjson (reflection) | 3(Loss) | true | 1669.25 | 3.50054e+06 | 0.644408 | 0.227229 | 4.07081e+10 | 3.06248 | 9.30491 | 1.8877 | 0.0235322 | 0.217582 | 0.0815322 | 80 | 5271.83ms | 6127099 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5428.56 | 1.07639e+06 | 0.666235 | 0.427227 | 8.22843e+09 | 0.938666 | 1.89926 | 0.245389 | 0.0136486 | 0.105481 | 0.0307215 | 160 | 9318.95ms | 6127099 |
| simdjson (reflection) | 2(Loss) | true | 4194.73 | 1.393e+06 | 0.620666 | 0.556084 | 5.98008e+09 | 1.23206 | 2.33841 | 0.278943 | 0.0195797 | 0.11886 | 0.0417275 | 80 | 6124.69ms | 6127099 |
| Glaze | 3(Loss) | true | 3610.36 | 1.61847e+06 | 0.44523 | 0.0270537 | 2.077e+09 | 1.42356 | 2.77962 | 0.443089 | 0.0253546 | 0.135882 | 0.0650721 | 40 | 6398.58ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 992.212 | 482476 | 0.35171 | 0.0699907 | 4.60725e+08 | 5.11542 | 12.5674 | 2.07044 | 0.078214 | 0.40639 | 0.00380745 | 160 | 6227.66ms | 501973 |
| Glaze | 2(Loss) | true | 668.229 | 716400 | 0.145836 | 0.0834512 | 1.74646e+08 | 7.59003 | 23.5383 | 3.19089 | 0.101802 | 0.404892 | 0.00572493 | 160 | 9241.27ms | 501973 |
| simdjson (reflection) | 3(Loss) | true | 612.224 | 781934 | 0.0668285 | 0.150463 | 1.74761e+08 | 8.30505 | 27.3394 | 6.1874 | 0.108944 | 0.408752 | 0.0051291 | 640 | 10041.7ms | 501973 |
| simdjson (ondemand) | 4(Loss) | true | 304.604 | 1.57161e+06 | 0.170378 | 0.0548501 | 2.868e+08 | 16.6322 | 65.4742 | 13.1492 | 0.105255 | 0.407977 | 0.0103534 | 40 | 9923.01ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1064.45 | 449732 | 0.0884626 | 0.146035 | 1.01299e+08 | 4.78985 | 12.3989 | 1.8896 | 0.0423662 | 0.336736 | 0.000421004 | 640 | 5800.37ms | 501973 |
| simdjson (reflection) | 2(Loss) | true | 259.845 | 1.84233e+06 | 0.140534 | 0.128301 | 1.07254e+09 | 19.4823 | 92.2694 | 20.5375 | 0.0659858 | 0.94216 | 0.00669015 | 160 | 5746.85ms | 501973 |
| Glaze | 3(Loss) | true | 239.412 | 1.99956e+06 | 0.228825 | 0.0712127 | 3.34963e+09 | 21.1582 | 100.579 | 21.8032 | 0.0804725 | 2.07405 | 0.500035 | 160 | 6224.59ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1964.48 | 243688 | 0.223223 | 0.156341 | 4.73439e+07 | 2.60082 | 8.23252 | 0.978561 | 0.0364779 | 0.130916 | 0.000230789 | 160 | 8020.53ms | 501973 |
| simdjson (reflection) | 2(Loss) | true | 1429.04 | 334994 | 0.141053 | 0.0395761 | 3.57238e+07 | 3.60512 | 10.0878 | 1.58702 | 0.0563493 | 0.42936 | 0.00104953 | 160 | 7658.34ms | 501973 |
| Glaze | 3(Loss) | true | 796.295 | 601183 | 0.206737 | 0.14156 | 2.47156e+08 | 6.49086 | 17.388 | 2.8596 | 0.0784502 | 0.896034 | 0.18457 | 160 | 6273.49ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1806.12 | 49979 | 0.0291634 | 0.234257 | 1.03887e+06 | 2.84218 | 11.9804 | 2.33922 | 0.0109267 | 3.72688e-05 | 2.52326e-05 | 4890 | 5860.93ms | 94653 |
| Glaze | 2(Loss) | true | 1412.09 | 63925.3 | 0.0219728 | 0.0475229 | 964769 | 3.60829 | 15.4607 | 3.1958 | 0.0167686 | 3.93235e-05 | 2.552e-05 | 4890 | 7136.87ms | 94653 |
| Jsonifier (two-stage) | 3(Loss) | true | 1381.81 | 65325.9 | 0.0332729 | 0.00621874 | 2.31026e+06 | 3.69374 | 16.7724 | 2.91373 | 0.0150721 | 6.58589e-05 | 4.59044e-05 | 4890 | 7283.12ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1304.57 | 69193.5 | 0.111165 | 0.133595 | 473325 | 3.94753 | 15.0157 | 2.90043 | 0.0183927 | 3.15627e-05 | 1.83565e-05 | 80 | 7736.02ms | 94653 |
| simdjson (reflection) | 5(Loss) | true | 1259.22 | 71685.9 | 0.0238707 | 0.0858037 | 1.43188e+06 | 4.03695 | 14.6084 | 2.69595 | 0.016168 | 6.76348e-05 | 4.61831e-05 | 4890 | 7904.34ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3047.95 | 29616 | 0.0331097 | 0.142196 | 470187 | 1.66849 | 8.00395 | 1.45435 | 0.00673738 | 1.47347e-05 | 9.7828e-06 | 4890 | 5007.2ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 2099.55 | 42994 | 0.020496 | 0.139081 | 379719 | 2.4318 | 12.7886 | 2.02753 | 0.00713253 | 1.78912e-05 | 1.16668e-05 | 4890 | 6311.47ms | 94653 |
| Glaze | 3(Loss) | true | 1987.01 | 45429.2 | 0.0549921 | 0.129253 | 798879 | 2.57525 | 11.6662 | 2.34833 | 0.0132099 | 1.99578e-05 | 1.20341e-05 | 1280 | 6615.84ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1898.11 | 47556.8 | 0.0518839 | 0.0557345 | 389646 | 2.69021 | 11.1188 | 2.02399 | 0.00822831 | 1.90168e-05 | 1.19846e-05 | 640 | 6737.48ms | 94653 |
| simdjson (reflection) | 5(Loss) | true | 1694.76 | 53263.2 | 0.0197545 | 0.0325862 | 541373 | 3.00436 | 11.5059 | 1.98637 | 0.00573739 | 3.84334e-05 | 2.67255e-05 | 4890 | 7325.28ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 22217.5 | 4062.94 | 0.0571494 | 0.0550311 | 13802.1 | 0.231998 | 1.20247 | 0.18085 | 4.07698e-05 | 6.71449e-06 | 3.82978e-06 | 2560 | 1131.7ms | 94653 |
| simdjson (reflection) | 2(Loss) | true | 16494.2 | 5472.73 | 0.111271 | 0.150517 | 23732.9 | 0.309562 | 1.81563 | 0.250346 | 3.12325e-05 | 2.56199e-05 | 1.80594e-05 | 640 | 1273.17ms | 94653 |
| Glaze | 3(Loss) | true | 7829.71 | 11528.9 | 0.079151 | 0.0681225 | 53293 | 0.653533 | 3.47147 | 0.577425 | 8.54602e-05 | 1.21331e-05 | 6.43799e-06 | 640 | 1896.48ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 22849.4 | 3950.57 | 0.0361122 | 0.0218322 | 9952.63 | 0.226747 | 1.196 | 0.179413 | 8.27368e-05 | 9.98805e-06 | 5.69943e-06 | 4890 | 1123.12ms | 94653 |
| simdjson (reflection) | 2(Loss) | true | 16966.7 | 5320.31 | 0.0720756 | 0.056415 | 71905.1 | 0.301276 | 1.80889 | 0.248835 | 3.48966e-05 | 7.65037e-06 | 4.0596e-06 | 4890 | 1264.17ms | 94653 |
| Glaze | 3(Loss) | true | 9401.67 | 9601.29 | 0.0445013 | 0.03562 | 89271.6 | 0.54128 | 3.41886 | 0.565455 | 3.48944e-05 | 1.06211e-05 | 5.96301e-06 | 4890 | 1692.57ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1981.87 | 59955.9 | 0.0348999 | 0.0596523 | 1.12086e+06 | 2.57556 | 10.1022 | 1.99885 | 0.0129647 | 3.68406e-05 | 2.32092e-05 | 2560 | 6728.33ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1631.78 | 72819.1 | 0.023127 | 0.0089362 | 1.38688e+06 | 3.13213 | 11.7133 | 2.2127 | 0.0156434 | 3.42191e-05 | 2.39693e-05 | 4890 | 8052.31ms | 124597 |
| simdjson (reflection) | 3(Loss) | true | 1622.37 | 73241.5 | 0.0224485 | 0.0170057 | 1.32189e+06 | 3.14612 | 11.4165 | 2.06074 | 0.0126641 | 5.14969e-05 | 3.71127e-05 | 4890 | 8076.57ms | 124597 |
| Glaze | 4(Loss) | true | 1550.08 | 76657.4 | 0.0316565 | 0.160229 | 2.87967e+06 | 3.28956 | 13.6656 | 2.81276 | 0.0174152 | 4.36877e-05 | 2.87372e-05 | 4890 | 8393.48ms | 124597 |
| Jsonifier (two-stage) | 5(Loss) | true | 1517.35 | 78311 | 0.0356149 | 0.0314288 | 1.99135e+06 | 3.35624 | 13.7522 | 2.33982 | 0.0218807 | 5.18171e-05 | 3.44078e-05 | 2560 | 8578.76ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3140.2 | 37840 | 0.0364031 | 0.332891 | 485758 | 1.6264 | 7.08224 | 1.3277 | 0.00763492 | 1.21109e-05 | 8.2422e-06 | 2560 | 5863.85ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2379.83 | 49930 | 0.0999103 | 0.0479941 | 398166 | 2.13897 | 8.78006 | 1.554 | 0.00658784 | 2.07168e-05 | 1.27411e-05 | 160 | 6974.86ms | 124597 |
| simdjson (reflection) | 3(Loss) | true | 2183.4 | 54421.9 | 0.073327 | 0.223824 | 509595 | 2.33317 | 9.06275 | 1.52268 | 0.00406837 | 2.30744e-05 | 1.07848e-05 | 320 | 7415.89ms | 124597 |
| Glaze | 4(Loss) | true | 2153.69 | 55172.7 | 0.0213262 | 0.0771539 | 676990 | 2.3782 | 10.7936 | 2.17162 | 0.0103028 | 1.68822e-05 | 1.03631e-05 | 4890 | 7543.18ms | 124597 |
| Jsonifier (two-stage) | 5(Loss) | true | 2151.14 | 55238.1 | 0.0333143 | 0.014363 | 1.65595e+06 | 2.36551 | 10.734 | 1.66861 | 0.0149432 | 1.80098e-05 | 1.23129e-05 | 4890 | 7688.25ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 22139.5 | 5859.89 | 0.0382982 | 0.195758 | 24628.8 | 0.231924 | 1.12017 | 0.210046 | 0.000231299 | 7.02323e-06 | 3.81828e-06 | 4890 | 1313.28ms | 136037 |
| Glaze | 2(Loss) | true | 7249.17 | 17901.7 | 0.0790498 | 0.00836532 | 256329 | 0.705729 | 3.79872 | 0.638107 | 0.00016621 | 1.43704e-05 | 8.68081e-06 | 1280 | 2564.16ms | 136076 |
| simdjson (reflection) | 3(Loss) | true | 616.905 | 210300 | 0.10876 | 0.155698 | 6.69611e+07 | 8.18851 | 33.7747 | 7.0552 | 0.0329789 | 0.0642859 | 0.000500886 | 1280 | 5569.73ms | 136037 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 22830.9 | 5682.43 | 0.0668636 | 0.032839 | 433.082 | 0.227424 | 1.11547 | 0.209017 | 0.000241356 | 1.93575e-05 | 9.06616e-06 | 30 | 1305.42ms | 136037 |
| Glaze | 2(Loss) | true | 8320.53 | 15596.6 | 0.0790543 | 0.0952434 | 48647.7 | 0.619203 | 3.76362 | 0.630097 | 7.29831e-05 | 1.60756e-06 | 2.06686e-07 | 320 | 2317.29ms | 136076 |
| simdjson (reflection) | 3(Loss) | true | 619.322 | 209479 | 0.216902 | 0.0772035 | 6.60631e+07 | 8.21572 | 33.773 | 7.05482 | 0.0330934 | 0.0712657 | 0.00056492 | 320 | 5559.36ms | 136037 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3081.34 | 29295.1 | 0.11975 | 0.0426874 | 98453.9 | 1.66962 | 7.55951 | 1.36614 | 0.00380125 | 5.58619e-05 | 4.7278e-05 | 80 | 3647.52ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 2483.53 | 36346.7 | 0.0279544 | 0.268592 | 264284 | 2.05267 | 10.4875 | 1.76685 | 0.00498879 | 1.7527e-05 | 1.15636e-05 | 2560 | 4367.67ms | 94653 |
| Glaze | 3(Loss) | true | 2358.62 | 38271.6 | 0.0240244 | 0.0623431 | 413399 | 2.16447 | 10.2506 | 2.00845 | 0.00743005 | 2.67234e-05 | 1.66424e-05 | 4890 | 4562ms | 94653 |
| simdjson (reflection) | 4(Loss) | true | 2069.93 | 43609.3 | 0.0540228 | 0.0780688 | 355216 | 2.44853 | 9.0901 | 1.50525 | 0.00554752 | 1.51871e-05 | 9.57445e-06 | 640 | 5064.52ms | 94653 |
| simdjson (ondemand) | 5(Loss) | true | 1940.88 | 46508.9 | 0.0372949 | 0.0904062 | 770217 | 2.62388 | 9.87902 | 1.77186 | 0.0116243 | 3.0143e-05 | 1.63426e-05 | 2560 | 5381.11ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4219.56 | 21392.8 | 0.032793 | 0.043974 | 125990 | 1.20445 | 5.77965 | 0.95516 | 0.00281329 | 8.50557e-06 | 4.25072e-06 | 2560 | 3354.35ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 3120.68 | 28925.8 | 0.0199208 | 0.180941 | 162366 | 1.62373 | 8.70587 | 1.35555 | 0.00431514 | 9.96428e-06 | 6.30005e-06 | 4890 | 4113.33ms | 94653 |
| Glaze | 3(Loss) | true | 2926.01 | 30850.2 | 0.108413 | 0.023398 | 44744.9 | 1.73084 | 8.41411 | 1.58372 | 0.00716433 | 4.22596e-06 | 2.64123e-07 | 40 | 4249.61ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 2513.52 | 35913.1 | 0.022276 | 0.0157713 | 312959 | 2.02237 | 8.01283 | 1.33997 | 0.0067029 | 1.1239e-05 | 5.67134e-06 | 4890 | 4825.64ms | 94653 |
| simdjson (reflection) | 5(Loss) | true | 2409.02 | 37470.9 | 0.075386 | 0.0117244 | 510681 | 2.11756 | 7.75814 | 1.19879 | 0.00402373 | 9.32683e-06 | 4.57262e-06 | 640 | 4980.82ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3282.42 | 36200.4 | 0.202055 | 0.0278159 | 160504 | 1.55096 | 6.83354 | 1.26285 | 0.00500387 | 1.12362e-05 | 9.09599e-06 | 30 | 4325.85ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 2759.17 | 43065.5 | 0.088381 | 0.11679 | 231791 | 1.83278 | 9.10522 | 1.47483 | 0.00575084 | 2.12686e-05 | 1.04336e-05 | 160 | 5018.1ms | 124597 |
| simdjson (reflection) | 3(Loss) | true | 2618.61 | 45377 | 0.0227345 | 0.40841 | 520416 | 1.93962 | 7.22802 | 1.15767 | 0.00424931 | 2.33538e-05 | 1.42398e-05 | 4890 | 5266.66ms | 124597 |
| Glaze | 4(Loss) | true | 2465.32 | 48198.5 | 0.0397818 | 0.263825 | 235297 | 2.05358 | 9.5296 | 1.89896 | 0.00771525 | 1.35687e-05 | 5.7059e-06 | 640 | 5508.9ms | 124597 |
| simdjson (ondemand) | 5(Loss) | true | 2450.66 | 48486.9 | 0.042663 | 0.134223 | 547723 | 2.07768 | 7.82458 | 1.35959 | 0.00930389 | 1.629e-05 | 9.97591e-06 | 1280 | 5595.56ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4181.39 | 28417.5 | 0.0674656 | 0.0319227 | 58810.9 | 1.21049 | 5.48054 | 0.950485 | 0.00415018 | 2.85922e-06 | 6.52102e-07 | 160 | 4053.27ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 3451.44 | 34427.6 | 0.0517154 | 0.0109185 | 202878 | 1.47972 | 7.7522 | 1.16249 | 0.00455996 | 1.1462e-05 | 7.82523e-06 | 640 | 4715.82ms | 124597 |
| simdjson (ondemand) | 3(Loss) | true | 3152.02 | 37698 | 0.0298122 | 0.0148042 | 323345 | 1.60665 | 6.40324 | 1.03049 | 0.00495708 | 1.00543e-05 | 5.10082e-06 | 2560 | 5003.65ms | 124597 |
| simdjson (reflection) | 4(Loss) | true | 3020.41 | 39340.7 | 0.0432529 | 0.075715 | 370616 | 1.68496 | 6.21704 | 0.92476 | 0.00307378 | 1.1092e-05 | 5.87519e-06 | 1280 | 5161.66ms | 124597 |
| Glaze | 5(Loss) | true | 2967.22 | 40045.9 | 0.0421542 | 0.110947 | 364761 | 1.72093 | 8.13759 | 1.5772 | 0.00756804 | 1.21579e-05 | 5.79995e-06 | 1280 | 5258.18ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1083.51 | 1.98129e+06 | 0.178346 | 0.0177003 | 3.74579e+08 | 4.68331 | 25.2041 | 5.03663 | 0.00786352 | 0.0716037 | 0.000759194 | 30 | 6167.05ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 988.034 | 2.17275e+06 | 0.107382 | 0.0578005 | 1.63305e+08 | 5.10085 | 27.4195 | 5.38608 | 0.0111878 | 0.108085 | 0.0013389 | 30 | 6735.86ms | 2251027 |
| simdjson (reflection) | 3(Loss) | true | 892.877 | 2.4043e+06 | 0.0832131 | 0.335764 | 6.40445e+08 | 5.6619 | 27.6993 | 5.06397 | 0.0107403 | 0.106164 | 0.0015313 | 160 | 7487.99ms | 2251027 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 881.867 | 2.43432e+06 | 0.0880987 | 0.0491372 | 7.35891e+08 | 5.76358 | 28.5953 | 5.10294 | 0.0136594 | 0.114492 | 0.00134805 | 160 | 7591.13ms | 2251027 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 881.682 | 2.43483e+06 | 0.150603 | 0.0802659 | 5.37857e+08 | 5.75666 | 30.29 | 5.63009 | 0.0126314 | 0.0755381 | 0.00111827 | 40 | 7591.83ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1332.34 | 1.61126e+06 | 0.149856 | 0.0552946 | 2.33207e+08 | 3.79044 | 20.348 | 3.88247 | 0.00709844 | 0.0452015 | 0.000530169 | 40 | 6148.48ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 1196.66 | 1.79395e+06 | 0.115434 | 0.0644209 | 1.71531e+08 | 4.23249 | 22.5609 | 4.23481 | 0.0104029 | 0.0817762 | 0.000962638 | 40 | 6719.2ms | 2251027 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 1074.37 | 1.99814e+06 | 0.139218 | 0.0856531 | 6.19058e+08 | 4.70757 | 22.8109 | 3.90284 | 0.00881881 | 0.0765557 | 0.00115368 | 80 | 7356.24ms | 2251027 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1072.84 | 2.001e+06 | 0.108731 | 0.0660817 | 7.57391e+08 | 4.72189 | 23.6678 | 3.93506 | 0.0104424 | 0.0808535 | 0.00131728 | 160 | 7395.47ms | 2251027 |
| Glaze | 5(Loss) | true | 1050.85 | 2.04287e+06 | 0.0849294 | 0.15723 | 4.81636e+08 | 4.83914 | 25.4151 | 4.47549 | 0.0113138 | 0.0482018 | 0.00104157 | 160 | 7568.06ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1798.48 | 1.10843e+06 | 0.0713497 | 0.0712387 | 1.00074e+08 | 2.8448 | 9.60514 | 0.710952 | 0.00556645 | 0.0443663 | 0.00106982 | 160 | 7051.35ms | 2090326 |
| simdjson (reflection) | 2(Loss) | true | 1613.52 | 1.23549e+06 | 0.144789 | 0.0499343 | 2.56e+08 | 3.17726 | 10.0317 | 0.578381 | 0.00493646 | 0.0531089 | 0.00101072 | 80 | 7838.95ms | 2090326 |
| Glaze | 3(Loss) | true | 1481.26 | 1.34574e+06 | 0.147481 | 0.0368693 | 3.15129e+08 | 3.44347 | 9.59465 | 0.598295 | 0.0117355 | 0.0722653 | 0.00130543 | 80 | 8559.07ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1802.7 | 1.10584e+06 | 0.167996 | 0.11556 | 1.03538e+08 | 2.84304 | 9.60482 | 0.710883 | 0.00555601 | 0.0443445 | 0.00085816 | 30 | 7038.82ms | 2090326 |
| simdjson (reflection) | 2(Loss) | true | 1604.43 | 1.24249e+06 | 0.0745147 | 0.324006 | 2.74298e+08 | 3.17759 | 10.0314 | 0.578311 | 0.00489374 | 0.0530371 | 0.00118462 | 320 | 7855.57ms | 2090326 |
| Glaze | 3(Loss) | true | 1559.31 | 1.27839e+06 | 0.0530792 | 0.18181 | 1.47341e+08 | 3.28965 | 9.59033 | 0.597293 | 0.0117233 | 0.0454661 | 0.00123291 | 320 | 8128.85ms | 2090234 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2252.52 | 2.27491e+06 | 0.11669 | 0.376066 | 5.63752e+08 | 2.2469 | 12.1699 | 2.39062 | 0.00334225 | 0.0401706 | 0.00127299 | 80 | 7074.44ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 2157.91 | 2.37466e+06 | 0.0823882 | 0.0554179 | 6.12423e+08 | 2.35113 | 12.3002 | 2.27006 | 0.00498769 | 0.0646507 | 0.00119122 | 160 | 7410.39ms | 5373214 |
| simdjson (reflection) | 3(Loss) | true | 2009.79 | 2.54967e+06 | 0.146177 | 0.0591024 | 5.55627e+08 | 2.51936 | 12.3507 | 2.15432 | 0.00463916 | 0.0634585 | 0.00157318 | 40 | 7939.41ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 1973.9 | 2.59603e+06 | 0.175208 | 0.00225542 | 8.27536e+08 | 2.57005 | 12.727 | 2.17103 | 0.00594915 | 0.0672959 | 0.00152504 | 40 | 8081.2ms | 5373214 |
| Glaze | 5(Loss) | true | 1652.37 | 3.10118e+06 | 0.221311 | 0.22624 | 1.88417e+09 | 3.06767 | 15.921 | 2.91983 | 0.00520598 | 0.0434096 | 0.00104579 | 40 | 9567.85ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2693.77 | 1.90228e+06 | 0.164167 | 0.277041 | 3.90103e+08 | 1.88753 | 10.1347 | 1.90842 | 0.00302682 | 0.029179 | 0.00109656 | 40 | 7024.39ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 2541.7 | 2.01609e+06 | 0.0650126 | 0.0715297 | 2.74876e+08 | 1.98902 | 10.2644 | 1.78785 | 0.00453798 | 0.0535744 | 0.000995099 | 160 | 7450.27ms | 5373214 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 2377.47 | 2.15536e+06 | 0.144207 | 0.0300123 | 2.89823e+08 | 2.13267 | 10.3031 | 1.66828 | 0.00394583 | 0.0506756 | 0.000766835 | 30 | 7820.52ms | 5373214 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2371.22 | 2.16104e+06 | 0.153974 | 0.0361928 | 4.42875e+08 | 2.13266 | 10.6616 | 1.68156 | 0.00456041 | 0.0528857 | 0.00103073 | 40 | 7900.29ms | 5373214 |
| Glaze | 5(Loss) | true | 1877.27 | 2.72965e+06 | 0.251466 | 0.00197732 | 1.88466e+09 | 2.69936 | 13.8776 | 2.43684 | 0.00453132 | 0.0315598 | 0.0011471 | 40 | 9588.7ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4625.2 | 1.37364e+06 | 0.0777453 | 0.0766229 | 1.8248e+08 | 1.10847 | 3.71339 | 0.38947 | 0.00192446 | 0.0300911 | 0.000330166 | 160 | 8750.69ms | 6661989 |
| Glaze | 2(Loss) | true | 3378.91 | 1.88027e+06 | 0.238266 | 0.656981 | 6.02127e+08 | 1.51052 | 4.33459 | 0.46438 | 0.00374084 | 0.0644366 | 0.00197357 | 30 | 5884.37ms | 6661897 |
| simdjson (reflection) | 3(Loss) | true | 332.9 | 1.90849e+07 | 0.280946 | 0.39346 | 8.62479e+10 | 12.0076 | 35.4343 | 4.67743 | 0.0132731 | 0.217035 | 0.0854365 | 30 | 5742.55ms | 6661989 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4659.31 | 1.36358e+06 | 0.0937134 | 0.0015905 | 2.61269e+08 | 1.09446 | 3.62866 | 0.372555 | 0.00186081 | 0.0289989 | 0.000310969 | 160 | 8645.89ms | 6661989 |
| Glaze | 2(Loss) | true | 4004.96 | 1.58635e+06 | 0.143489 | 0.0285153 | 2.0725e+08 | 1.28031 | 4.33309 | 0.464029 | 0.00371034 | 0.0254782 | 0.000553048 | 40 | 10099.6ms | 6661897 |
| simdjson (reflection) | 3(Loss) | true | 444.802 | 1.42836e+07 | 0.556578 | 1.36728 | 2.52805e+11 | 11.4379 | 35.4322 | 4.67631 | 0.0128657 | 0.266646 | 0.116949 | 40 | 10061.2ms | 6661989 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 30987.4 | 69278.1 | 0.275147 | 0.0710946 | 4.65085e+07 | 0.165572 | 0.813114 | 0.0782248 | 9.59284e-07 | 0.0085407 | 6.77885e-05 | 1280 | 7691.69ms | 2251027 |
| Glaze | 2(Loss) | true | 17945.1 | 119629 | 0.104939 | 0.0974543 | 4.03443e+07 | 0.285285 | 1.22671 | 0.112472 | 0.000223411 | 0.00886624 | 7.77791e-05 | 2560 | 6545.42ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 9519.09 | 225520 | 0.161118 | 0.112878 | 8.44967e+07 | 0.532369 | 2.7006 | 0.151093 | 0.00162551 | 0.0497929 | 0.000170685 | 640 | 5959.32ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 7640.4 | 280973 | 0.091007 | 0.0686208 | 8.3693e+07 | 0.6699 | 3.48601 | 0.393429 | 0.0014062 | 0.0493091 | 0.000218156 | 1280 | 7439.32ms | 2251027 |
| simdjson (reflection) | 5(Loss) | true | 7305.17 | 293867 | 0.191944 | 0.294352 | 4.0725e+08 | 0.698766 | 3.48596 | 0.39341 | 0.00141674 | 0.0493084 | 0.000201348 | 1280 | 7704.7ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 31007.4 | 69233.4 | 0.127869 | 0.533104 | 3.83238e+07 | 0.163977 | 0.813056 | 0.0782101 | 9.57527e-07 | 0.00850152 | 5.64702e-05 | 4890 | 7720.24ms | 2251027 |
| Glaze | 2(Loss) | true | 17902.4 | 119914 | 0.114438 | 0.00814189 | 4.82083e+07 | 0.286761 | 1.22664 | 0.112456 | 0.000222758 | 0.00875172 | 9.94662e-05 | 2560 | 6545.42ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 9614.75 | 223276 | 0.131212 | 0.127359 | 5.493e+07 | 0.528521 | 2.70054 | 0.151078 | 0.00154371 | 0.049734 | 0.000160697 | 640 | 5921.59ms | 2251027 |
| simdjson (reflection) | 4(Loss) | true | 7697.6 | 278885 | 0.0942299 | 0.27355 | 8.8397e+07 | 0.663685 | 3.4859 | 0.393395 | 0.00138474 | 0.0492615 | 0.000199578 | 1280 | 7350.69ms | 2251027 |
| simdjson (ondemand) | 5(Loss) | true | 7641.68 | 280926 | 0.142113 | 0.0173297 | 1.02008e+08 | 0.66832 | 3.48594 | 0.393413 | 0.00139052 | 0.0492521 | 0.000202905 | 640 | 7387.21ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 31164.1 | 164430 | 0.246905 | 0.203408 | 2.10975e+08 | 0.164184 | 0.812845 | 0.0781888 | 4.68179e-07 | 0.0157088 | 8.6054e-05 | 1280 | 8805.7ms | 5373214 |
| Glaze | 2(Loss) | true | 18319.7 | 279715 | 0.183597 | 0.0456574 | 1.68787e+08 | 0.280339 | 1.21915 | 0.109453 | 4.32993e-07 | 0.0156978 | 0.000145568 | 640 | 7361.35ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 12766.7 | 401381 | 0.329403 | 0.00916906 | 2.79697e+08 | 0.398729 | 1.74648 | 0.0850566 | 0.000830797 | 0.0391613 | 0.000149417 | 160 | 5204.05ms | 5373214 |
| simdjson (reflection) | 4(Loss) | true | 11015.5 | 465188 | 0.159374 | 0.407972 | 3.5178e+08 | 0.464893 | 2.20686 | 0.197918 | 0.000921135 | 0.0392305 | 0.000166182 | 640 | 6038.54ms | 5373214 |
| simdjson (ondemand) | 5(Loss) | true | 10910.8 | 469655 | 0.157928 | 0.438574 | 3.52092e+08 | 0.468564 | 2.20688 | 0.197926 | 0.000938986 | 0.0392383 | 0.000190494 | 640 | 6098.39ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 31288 | 163779 | 0.189523 | 0.659589 | 2.46648e+08 | 0.163408 | 0.812821 | 0.0781827 | 4.40335e-07 | 0.0156986 | 8.71281e-05 | 2560 | 8805.57ms | 5373214 |
| Glaze | 2(Loss) | true | 18152.6 | 282290 | 0.146831 | 0.246831 | 2.19907e+08 | 0.280622 | 1.21912 | 0.109446 | 4.09729e-07 | 0.0156826 | 0.00014866 | 1280 | 7358.17ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 12771 | 401244 | 0.474454 | 0.0933378 | 2.89932e+08 | 0.39954 | 1.74646 | 0.0850505 | 0.000831078 | 0.0391323 | 0.000152634 | 80 | 5209.33ms | 5373214 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 10959.1 | 467582 | 0.355166 | 0.00966315 | 4.41264e+08 | 0.465419 | 2.20683 | 0.197912 | 0.000921369 | 0.0392155 | 0.000186242 | 160 | 6063.65ms | 5373214 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 10906.2 | 469853 | 0.168746 | 0.046567 | 4.02317e+08 | 0.46894 | 2.20685 | 0.197919 | 0.000929206 | 0.0392086 | 0.000187805 | 640 | 6099.03ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2535.22 | 188198 | 0.0732742 | 0.0309253 | 6.08529e+06 | 2.00806 | 8.42769 | 1.723 | 0.0127064 | 0.00461913 | 0.000170542 | 320 | 10009ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1852.79 | 257516 | 0.145714 | 0.0840696 | 2.25284e+07 | 2.7446 | 11.4839 | 2.10101 | 0.0172275 | 0.0364752 | 0.000469994 | 160 | 6762.03ms | 500299 |
| Glaze | 3(Loss) | true | 1802.61 | 264683 | 0.0420451 | 0.320282 | 1.58523e+07 | 2.82905 | 11.7253 | 2.29057 | 0.014262 | 0.00586176 | 0.000298414 | 1280 | 6964.4ms | 500299 |
| simdjson (reflection) | 4(Loss) | true | 1588.25 | 300408 | 0.0825749 | 0.0912794 | 3.9382e+07 | 3.19837 | 12.7605 | 2.18897 | 0.016428 | 0.0370461 | 0.000515442 | 640 | 7861.83ms | 500299 |
| simdjson (ondemand) | 5(Loss) | true | 1418.71 | 336308 | 0.0375885 | 0.194735 | 2.04547e+07 | 3.57859 | 14.1787 | 2.36808 | 0.0183468 | 0.0410672 | 0.000556637 | 1280 | 8795.31ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3299.02 | 144625 | 0.0582135 | 0.0237076 | 4.53645e+06 | 1.54275 | 7.31265 | 1.45304 | 0.00802439 | 0.00321572 | 9.26321e-05 | 640 | 9581.48ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 2253.88 | 211689 | 0.0520854 | 0.0383047 | 1.55611e+07 | 2.2527 | 10.3746 | 1.832 | 0.0123278 | 0.0260493 | 0.000246645 | 1280 | 6573.67ms | 500299 |
| Glaze | 3(Loss) | true | 2143.8 | 222559 | 0.0670967 | 0.0613978 | 7.1358e+06 | 2.3748 | 10.6117 | 2.02059 | 0.0096042 | 0.00278565 | 0.000110496 | 320 | 6765.88ms | 500299 |
| simdjson (reflection) | 4(Loss) | true | 1920.86 | 248390 | 0.0446135 | 0.288795 | 1.57185e+07 | 2.64493 | 11.6263 | 1.91074 | 0.00978177 | 0.0187043 | 0.000258325 | 1280 | 7414.17ms | 500299 |
| simdjson (ondemand) | 5(Loss) | true | 1732.04 | 275469 | 0.0394258 | 0.0527379 | 1.50979e+07 | 2.94012 | 12.9625 | 2.06994 | 0.0102436 | 0.0227642 | 0.000223213 | 1280 | 8149.33ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13606.2 | 35066.5 | 0.0399212 | 0.151407 | 958296 | 0.374967 | 1.90348 | 0.182757 | 0.000574941 | 0.000388077 | 3.27583e-05 | 4890 | 4245.15ms | 500299 |
| simdjson (reflection) | 2(Loss) | true | 12978.9 | 36761.3 | 0.0634491 | 0.345994 | 696373 | 0.396102 | 1.82449 | 0.189935 | 0.00093418 | 0.000622999 | 2.1256e-05 | 1280 | 4429.37ms | 500299 |
| Glaze | 3(Loss) | true | 6064.59 | 78673.5 | 0.060991 | 0.299079 | 1.12589e+07 | 0.835568 | 3.77067 | 0.550339 | 0.00152831 | 0.0241218 | 0.000134079 | 4890 | 8673.87ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13675.6 | 34888.5 | 0.0297205 | 0.101292 | 275243 | 0.372568 | 1.90217 | 0.182453 | 0.000576073 | 0.000257275 | 2.33509e-05 | 2560 | 4226.72ms | 500299 |
| simdjson (reflection) | 2(Loss) | true | 12878.1 | 37049.1 | 0.023477 | 0.0684287 | 369956 | 0.395519 | 1.82319 | 0.189633 | 0.000946507 | 0.000124837 | 1.90238e-05 | 4890 | 4435.78ms | 500299 |
| Glaze | 3(Loss) | true | 7249.77 | 65812.1 | 0.0265735 | 0.068606 | 1.4956e+06 | 0.703176 | 3.75626 | 0.546953 | 0.00149343 | 0.00347875 | 3.47232e-05 | 4890 | 7343.94ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4276.72 | 256869 | 0.106515 | 0.131325 | 2.39549e+07 | 1.19311 | 5.14919 | 1.07866 | 0.00630097 | 0.0180823 | 0.000377378 | 320 | 6780.58ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 3716.84 | 295562 | 0.111875 | 0.123058 | 3.49876e+07 | 1.36123 | 5.77347 | 0.952395 | 0.00735337 | 0.0557234 | 0.000384567 | 320 | 7736.61ms | 1151920 |
| simdjson (reflection) | 3(Loss) | true | 3297.59 | 333140 | 0.068876 | 0.143473 | 3.36952e+07 | 1.54119 | 6.28833 | 0.983786 | 0.00695712 | 0.0491539 | 0.000444702 | 640 | 8703.73ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 2978.89 | 368781 | 0.0589334 | 0.0680937 | 6.04601e+07 | 1.70799 | 6.90418 | 1.06166 | 0.00774102 | 0.0540515 | 0.000523514 | 1280 | 9626.44ms | 1151920 |
| Glaze | 5(Loss) | true | 2651.16 | 414369 | 0.18009 | 0.26571 | 1.67061e+07 | 1.91979 | 8.49085 | 1.61715 | 0.00747778 | 0.0169519 | 0.000447687 | 30 | 5389.48ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5185.43 | 211854 | 0.118706 | 0.0109881 | 1.01191e+07 | 0.984399 | 4.66771 | 0.962061 | 0.00438469 | 0.0115287 | 0.000192733 | 160 | 6558.36ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 4460.27 | 246298 | 0.0909611 | 0.062009 | 3.21229e+07 | 1.1475 | 5.29208 | 0.83571 | 0.00533548 | 0.0461439 | 0.000381986 | 640 | 7496.54ms | 1151920 |
| simdjson (reflection) | 3(Loss) | true | 3880.35 | 283107 | 0.0824998 | 0.0133724 | 3.4913e+07 | 1.308 | 5.79646 | 0.863258 | 0.00440182 | 0.0368324 | 0.000287828 | 640 | 8304.27ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 3549.34 | 309510 | 0.1089 | 0.102047 | 1.8177e+07 | 1.43048 | 6.37696 | 0.932307 | 0.00461096 | 0.0384229 | 0.000377044 | 160 | 9027.01ms | 1151920 |
| Glaze | 5(Loss) | true | 2977.22 | 368987 | 0.134748 | 0.0793706 | 1.97768e+07 | 1.71728 | 8.01218 | 1.50126 | 0.00562801 | 0.0106613 | 0.000245547 | 80 | 5271.25ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15366 | 89344.6 | 0.113626 | 0.0515443 | 2.63833e+07 | 0.333097 | 1.26115 | 0.218868 | 0.000866353 | 0.0186217 | 5.70367e-05 | 2560 | 9732.19ms | 1439562 |
| Glaze | 2(Loss) | true | 5842.1 | 235000 | 0.133061 | 0.123963 | 6.25769e+07 | 0.868612 | 3.13282 | 0.498853 | 0.000880517 | 0.0629445 | 0.00011072 | 640 | 6211.51ms | 1439584 |
| simdjson (reflection) | 3(Loss) | true | 596.97 | 2.29974e+06 | 0.964125 | 0.210727 | 1.96645e+10 | 8.46533 | 34.789 | 6.31633 | 0.0196308 | 0.321706 | 0.00238955 | 40 | 7222.94ms | 1439562 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17190.4 | 79863 | 0.0492441 | 0.0299601 | 7.56323e+06 | 0.298258 | 1.1401 | 0.195491 | 0.000738406 | 0.0185213 | 4.98665e-05 | 4890 | 8797.22ms | 1439562 |
| Glaze | 2(Loss) | true | 7849.47 | 174903 | 0.114661 | 0.0425891 | 5.148e+07 | 0.647383 | 3.12663 | 0.497413 | 0.000879465 | 0.0184402 | 0.000110024 | 1280 | 9356.86ms | 1439584 |
| simdjson (reflection) | 3(Loss) | true | 584.685 | 2.34806e+06 | 0.539858 | 0.781742 | 2.57096e+10 | 8.63112 | 34.7878 | 6.316 | 0.0195846 | 0.321547 | 0.00616852 | 160 | 7249.12ms | 1439562 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10049.1 | 47479 | 0.039423 | 0.0240509 | 448447 | 0.510067 | 2.08207 | 0.413239 | 0.000786085 | 4.43172e-06 | 2.58595e-06 | 1280 | 5480.49ms | 500299 |
| Glaze | 2(Loss) | true | 7313.2 | 65241.2 | 0.0198162 | 0.157635 | 817321 | 0.700421 | 2.98055 | 0.483239 | 0.000829835 | 4.89278e-06 | 3.94979e-06 | 4890 | 7270.98ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 5522.26 | 86399.9 | 0.0219997 | 0.148242 | 924909 | 0.924013 | 4.63273 | 0.336007 | 0.00053651 | 1.16282e-05 | 1.06085e-05 | 2560 | 9374.97ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 5062.38 | 94248.6 | 0.0247467 | 0.00164627 | 1.39259e+06 | 1.00794 | 5.57276 | 0.719418 | 0.000923714 | 2.49936e-05 | 9.7309e-06 | 2560 | 5193.19ms | 500299 |
| simdjson (reflection) | 5(Loss) | true | 5033.11 | 94796.7 | 0.0256551 | 0.124943 | 1.51417e+06 | 1.01221 | 5.50243 | 0.709944 | 0.000910171 | 2.73852e-05 | 9.85036e-06 | 2560 | 5224.26ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10197.5 | 46788.3 | 0.0403842 | 0.0874881 | 228496 | 0.50381 | 2.0592 | 0.407492 | 0.000787229 | 2.67965e-06 | 2.22367e-06 | 640 | 5421.95ms | 500299 |
| Glaze | 2(Loss) | true | 7427.39 | 64238.2 | 0.105138 | 0.198775 | 729844 | 0.691198 | 2.95515 | 0.476857 | 0.00081044 | 2.73586e-06 | 2.21118e-06 | 160 | 7174.94ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 5570.51 | 85651.4 | 0.0164759 | 0.0413692 | 973818 | 0.917097 | 4.60989 | 0.330261 | 0.000529286 | 8.69623e-06 | 7.91878e-06 | 4890 | 9331.66ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 5112.06 | 93332.6 | 0.035632 | 0.255568 | 1.41565e+06 | 0.998821 | 5.54679 | 0.713034 | 0.000899873 | 1.67525e-05 | 5.20626e-06 | 1280 | 5149.58ms | 500299 |
| simdjson (reflection) | 5(Loss) | true | 5064.96 | 94200.6 | 0.0266496 | 0.0268366 | 1.61335e+06 | 1.01273 | 5.49771 | 0.708668 | 0.000910775 | 1.65479e-05 | 1.50558e-05 | 2560 | 5210.1ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18437 | 59584.5 | 0.0340665 | 0.273002 | 1.05478e+06 | 0.276144 | 1.26795 | 0.160496 | 0.000284976 | 4.72828e-05 | 5.35621e-06 | 2560 | 6686.48ms | 1151920 |
| Glaze | 2(Loss) | true | 10845.6 | 101290 | 0.124242 | 0.0256631 | 1.26695e+06 | 0.472996 | 2.02451 | 0.261161 | 0.000659442 | 8.13967e-05 | 5.00252e-06 | 80 | 5576.08ms | 1151920 |
| Jsonifier (two-stage) | 3(Loss) | true | 9683.58 | 113445 | 0.110234 | 0.0448886 | 1.00089e+07 | 0.526833 | 2.70485 | 0.169863 | 0.000572396 | 0.00608403 | 6.11398e-05 | 640 | 6179.06ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 8562.59 | 128297 | 0.0408835 | 0.03231 | 7.04321e+06 | 0.595828 | 3.16627 | 0.345547 | 0.000753358 | 0.00714614 | 5.32111e-05 | 2560 | 6962.04ms | 1151920 |
| simdjson (reflection) | 5(Loss) | true | 8524.7 | 128868 | 0.049992 | 0.10764 | 1.0625e+07 | 0.596795 | 3.13572 | 0.341432 | 0.000722036 | 0.00738646 | 5.31904e-05 | 2560 | 6965.01ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18702.4 | 58738.8 | 0.0224252 | 0.30882 | 848459 | 0.272803 | 1.25803 | 0.158 | 0.00027768 | 3.25169e-05 | 3.55945e-06 | 4890 | 6606.26ms | 1151920 |
| Glaze | 2(Loss) | true | 10857.4 | 101180 | 0.0510428 | 0.114093 | 1.70703e+06 | 0.470512 | 2.01348 | 0.258389 | 0.000660066 | 3.78553e-05 | 6.22873e-06 | 640 | 5546.48ms | 1151920 |
| Jsonifier (two-stage) | 3(Loss) | true | 9773.18 | 112405 | 0.0385279 | 0.245135 | 4.80136e+06 | 0.521091 | 2.69493 | 0.167367 | 0.000573481 | 0.00514789 | 3.88048e-05 | 2560 | 6142.86ms | 1151920 |
| simdjson (reflection) | 4(Loss) | true | 8614.97 | 127517 | 0.0331553 | 0.173602 | 4.57598e+06 | 0.593569 | 3.13368 | 0.340878 | 0.000725323 | 0.00660784 | 4.17567e-05 | 2560 | 6923.87ms | 1151920 |
| simdjson (ondemand) | 5(Loss) | true | 8594.49 | 127821 | 0.0442259 | 0.00267212 | 8.18084e+06 | 0.590189 | 3.15499 | 0.342774 | 0.000729949 | 0.00667453 | 4.42156e-05 | 2560 | 6920.61ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2728.5 | 19702.2 | 0.0237495 | 0.0370679 | 107065 | 1.87391 | 8.18102 | 1.68122 | 0.0024692 | 2.76733e-05 | 1.71416e-05 | 4890 | 2708.59ms | 56369 |
| Glaze | 2(Loss) | true | 1959.29 | 27437.3 | 0.028278 | 0.36906 | 294368 | 2.61856 | 11.1563 | 2.31108 | 0.00608012 | 3.99029e-05 | 2.39439e-05 | 4890 | 3479.73ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 1884.52 | 28525.9 | 0.0383207 | 0.1925 | 305906 | 2.69973 | 12.149 | 2.1275 | 0.00388916 | 3.7705e-05 | 2.31316e-05 | 2560 | 3583.44ms | 56369 |
| simdjson (reflection) | 4(Loss) | true | 1651.37 | 32553.4 | 0.0496305 | 0.0164882 | 668239 | 3.08829 | 13.5389 | 2.3021 | 0.00254284 | 4.67414e-05 | 2.9999e-05 | 2560 | 3987.91ms | 56369 |
| simdjson (ondemand) | 5(Loss) | true | 1471.84 | 36524 | 0.0287622 | 0.108021 | 282514 | 3.474 | 14.5197 | 2.67338 | 0.00593736 | 6.44262e-05 | 4.17381e-05 | 2560 | 4386.32ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4191.2 | 12826.3 | 0.137882 | 0.207964 | 50042.5 | 1.20927 | 6.14425 | 1.21558 | 0.00140658 | 1.1642e-05 | 2.43928e-06 | 160 | 2345.46ms | 56369 |
| Glaze | 2(Loss) | true | 2959.47 | 18164.6 | 0.0707107 | 0.291034 | 211170 | 1.72896 | 8.8992 | 1.79171 | 0.00180533 | 2.23555e-05 | 1.35962e-05 | 1280 | 2878.34ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 2575.33 | 20874.1 | 0.0332299 | 0.0712658 | 123172 | 1.98879 | 10.1134 | 1.66246 | 0.00181748 | 2.88833e-05 | 1.58623e-05 | 2560 | 3169.38ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1915.67 | 28062.1 | 0.0530488 | 0.368754 | 141831 | 2.66365 | 12.2649 | 2.16811 | 0.00427207 | 4.49327e-05 | 3.17384e-05 | 640 | 3897.27ms | 56369 |
| simdjson (reflection) | 5(Loss) | true | 1884.65 | 28524 | 0.0482181 | 0.0972742 | 242132 | 2.72334 | 12.0049 | 1.95699 | 0.00316106 | 2.4282e-05 | 1.37764e-05 | 1280 | 3962.77ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15463 | 3476.54 | 0.0434772 | 0.150746 | 11171.9 | 0.337531 | 1.47061 | 0.220227 | 0.000191225 | 1.3209e-05 | 5.40914e-06 | 4890 | 1076.38ms | 56369 |
| simdjson (reflection) | 2(Loss) | true | 13488.3 | 3985.51 | 0.0772561 | 0.117025 | 12135.1 | 0.385822 | 1.60437 | 0.267257 | 0.000207561 | 9.75714e-06 | 2.84121e-06 | 1280 | 1125.24ms | 56369 |
| Glaze | 3(Loss) | true | 6056.34 | 8876.26 | 0.123759 | 0.144678 | 154463 | 0.849192 | 3.21122 | 0.472387 | 9.29007e-05 | 1.86966e-05 | 9.88187e-06 | 1280 | 1630.78ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15837.7 | 3394.29 | 0.0507726 | 0.383356 | 237.6 | 0.329479 | 1.45843 | 0.217407 | 0.000203791 | 5.98733e-06 | 2.21753e-07 | 80 | 1065.34ms | 56369 |
| simdjson (reflection) | 2(Loss) | true | 13924.2 | 3860.73 | 0.0516443 | 0.312226 | 19439.9 | 0.371903 | 1.59306 | 0.264702 | 0.000192977 | 1.52515e-05 | 7.41172e-06 | 4890 | 1113.39ms | 56369 |
| Glaze | 3(Loss) | true | 6979.79 | 7701.9 | 0.0551347 | 0.3855 | 88177 | 0.740658 | 3.13103 | 0.45408 | 7.12476e-05 | 2.32473e-05 | 1.13915e-05 | 4890 | 1507.22ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3316.54 | 24142.2 | 0.0419683 | 0.312913 | 131404 | 1.54714 | 6.68132 | 1.38498 | 0.00193648 | 1.31855e-05 | 7.89085e-06 | 1280 | 3154.15ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2653.81 | 30171.2 | 0.0186497 | 0.0329167 | 154824 | 1.917 | 8.90348 | 1.49204 | 0.00183687 | 2.53389e-05 | 1.69502e-05 | 4890 | 3754.59ms | 83958 |
| Glaze | 3(Loss) | true | 2364.14 | 33868 | 0.0670004 | 0.011429 | 329544 | 2.16305 | 9.91844 | 2.11624 | 0.0049961 | 4.75126e-05 | 3.20659e-05 | 640 | 4139.74ms | 83958 |
| simdjson (reflection) | 4(Loss) | true | 2356.28 | 33981 | 0.0363474 | 0.0808174 | 390534 | 2.15345 | 9.53667 | 1.56253 | 0.00189826 | 3.78398e-05 | 2.51288e-05 | 2560 | 4128.33ms | 83958 |
| simdjson (ondemand) | 5(Loss) | true | 2137.18 | 37464.5 | 0.0946371 | 0.0516555 | 201133 | 2.38686 | 10.1996 | 1.81158 | 0.00360939 | 1.19107e-05 | 5.65759e-06 | 160 | 4487.57ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4580.24 | 17481.3 | 0.0234841 | 0.0227832 | 82414.6 | 1.1092 | 5.32707 | 1.07579 | 0.00139145 | 1.1577e-05 | 6.37918e-06 | 4890 | 2825.27ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3463.5 | 23117.8 | 0.0261061 | 0.0496275 | 178109 | 1.47476 | 7.54041 | 1.18125 | 0.0014344 | 2.08547e-05 | 1.25854e-05 | 4890 | 3405.22ms | 83958 |
| Glaze | 3(Loss) | true | 3148.85 | 25427.9 | 0.0317427 | 0.176679 | 318579 | 1.61963 | 8.40946 | 1.76977 | 0.0034226 | 1.39397e-05 | 8.09636e-06 | 4890 | 3610.97ms | 83958 |
| simdjson (reflection) | 4(Loss) | true | 2662.55 | 30072.2 | 0.037587 | 0.147323 | 327074 | 1.90712 | 8.51621 | 1.33223 | 0.00209947 | 1.79219e-05 | 1.1385e-05 | 2560 | 4097.32ms | 83958 |
| simdjson (ondemand) | 5(Loss) | true | 2617.71 | 30587.3 | 0.0327541 | 0.116554 | 256953 | 1.94374 | 8.71269 | 1.47837 | 0.00482426 | 1.87687e-05 | 9.90078e-06 | 2560 | 4189.4ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17527.2 | 5134.76 | 0.0513595 | 0.0646976 | 17804.2 | 0.296366 | 1.31928 | 0.23712 | 0.000349273 | 1.25917e-05 | 6.84225e-06 | 2560 | 1241.72ms | 94370 |
| Glaze | 2(Loss) | true | 5829.33 | 15438.9 | 0.0494953 | 0.0909382 | 285540 | 0.874425 | 3.73951 | 0.622687 | 0.000368443 | 1.32707e-05 | 7.1359e-06 | 4890 | 2279.98ms | 94370 |
| simdjson (reflection) | 3(Loss) | true | 531.473 | 169337 | 0.142894 | 0.846443 | 1.4989e+08 | 9.49904 | 37.7718 | 7.47638 | 0.0254167 | 0.0114854 | 0.000680239 | 2560 | 8994.39ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17730.4 | 5075.92 | 0.0654372 | 0.0796326 | 14121.8 | 0.292873 | 1.31306 | 0.235732 | 0.000349605 | 4.50355e-06 | 1.67227e-06 | 1280 | 1237.95ms | 94370 |
| Glaze | 2(Loss) | true | 6917.72 | 13009.8 | 0.0351686 | 0.215873 | 102367 | 0.740898 | 3.68559 | 0.6103 | 0.000327742 | 1.51863e-05 | 9.01468e-06 | 4890 | 2031.59ms | 94370 |
| simdjson (reflection) | 3(Loss) | true | 531.86 | 169214 | 0.208148 | 0.247327 | 1.58792e+08 | 9.56306 | 37.7748 | 7.47749 | 0.025805 | 0.00960428 | 0.00113067 | 1280 | 9003.44ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3273.61 | 16421.5 | 0.0271268 | 0.255448 | 50800 | 1.57398 | 6.97865 | 1.32987 | 0.00214053 | 1.99023e-05 | 1.16628e-05 | 2560 | 2375.98ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2593.01 | 20731.8 | 0.030225 | 0.197304 | 100519 | 1.97467 | 9.80356 | 1.50468 | 0.00226817 | 1.83847e-05 | 1.07134e-05 | 2560 | 2807.42ms | 56369 |
| simdjson (reflection) | 3(Loss) | true | 2160 | 24887.8 | 0.0296254 | 0.199475 | 265834 | 2.36446 | 9.44391 | 1.55029 | 0.00406487 | 2.96541e-05 | 1.81901e-05 | 4890 | 3229.34ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 2142.38 | 25092.5 | 0.118201 | 0.1271 | 2.25202e+06 | 2.3892 | 9.67662 | 1.59627 | 0.00602113 | 3.75733e-05 | 2.31108e-05 | 2560 | 3246.59ms | 56369 |
| Glaze | 5(Loss) | true | 1632.53 | 32929 | 0.187505 | 0.0331436 | 1.8642e+07 | 3.12647 | 15.1341 | 3.06821 | 0.00957825 | 5.30865e-05 | 3.14028e-05 | 4890 | 4020.68ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4224.26 | 12725.9 | 0.0661277 | 0.0346853 | 5665.48 | 1.22399 | 5.57548 | 1.0223 | 0.00175762 | 6.87435e-06 | 3.54805e-06 | 80 | 2300.08ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 3178.81 | 16911.3 | 0.0548828 | 0.088223 | 55132.2 | 1.59809 | 8.404 | 1.19782 | 0.00161741 | 7.26241e-06 | 3.38173e-06 | 640 | 2709.76ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 2637.17 | 20384.6 | 0.089783 | 0.0749596 | 107187 | 1.93995 | 8.10218 | 1.26578 | 0.00524019 | 8.09399e-06 | 4.93401e-06 | 320 | 3074.3ms | 56369 |
| simdjson (reflection) | 4(Loss) | true | 2485.53 | 21628.3 | 0.0602416 | 0.0164038 | 217293 | 2.05196 | 8.23871 | 1.28794 | 0.00365744 | 8.87012e-06 | 3.64507e-06 | 1280 | 3194.87ms | 56369 |
| Glaze | 5(Loss) | true | 1912.3 | 28111.5 | 0.185532 | 0.171122 | 217619 | 2.65309 | 13.5856 | 2.73021 | 0.00744469 | 9.09188e-06 | 1.99578e-06 | 80 | 3792.75ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4245.69 | 18858.8 | 0.0305361 | 0.125914 | 162167 | 1.20509 | 5.44695 | 1.03909 | 0.00167076 | 1.85919e-05 | 1.04736e-05 | 4890 | 2623.28ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3521.54 | 22736.8 | 0.0417686 | 0.221545 | 115443 | 1.44623 | 7.30983 | 1.07078 | 0.00140383 | 2.05646e-05 | 1.23853e-05 | 1280 | 3002.2ms | 83958 |
| simdjson (reflection) | 3(Loss) | true | 3068.22 | 26096.1 | 0.0764656 | 0.0472907 | 254838 | 1.66599 | 6.81024 | 1.06331 | 0.00247797 | 2.16254e-05 | 1.27668e-05 | 640 | 3349.26ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 3031.71 | 26410.4 | 0.0680793 | 0.0499284 | 206899 | 1.67537 | 6.95077 | 1.09089 | 0.00406429 | 2.518e-05 | 1.66936e-05 | 640 | 3361.45ms | 83958 |
| Glaze | 5(Loss) | true | 1925.28 | 41588.1 | 0.0534223 | 0.0240624 | 631819 | 2.65525 | 12.8215 | 2.7536 | 0.00738575 | 2.16161e-05 | 1.16688e-05 | 1280 | 4893.65ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5276.81 | 15173.7 | 0.0819817 | 0.154521 | 396145 | 0.970757 | 4.50713 | 0.833095 | 0.00133131 | 8.48639e-06 | 4.38277e-06 | 2560 | 2534.43ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 4264.76 | 18774.4 | 0.0796656 | 0.0343337 | 35792.8 | 1.20808 | 6.36872 | 0.86423 | 0.00122271 | 9.37969e-06 | 6.69978e-06 | 160 | 2908.34ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 3684.83 | 21729.3 | 0.0222085 | 0.190222 | 113877 | 1.38572 | 5.90317 | 0.870698 | 0.00360699 | 9.64549e-06 | 6.05279e-06 | 4890 | 3201.84ms | 83958 |
| simdjson (reflection) | 4(Loss) | true | 3530.44 | 22679.5 | 0.100351 | 0.0491738 | 165752 | 1.44478 | 5.98528 | 0.883073 | 0.0021762 | 5.95536e-06 | 2.41936e-06 | 320 | 3318.33ms | 83958 |
| Glaze | 5(Loss) | true | 2167.91 | 36933.6 | 0.0294835 | 0.0907215 | 579841 | 2.34956 | 11.7787 | 2.52611 | 0.00638259 | 1.00498e-05 | 5.84819e-06 | 4890 | 4712.3ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2238.02 | 22725.7 | 0.031856 | 0.0693324 | 134170 | 2.27162 | 8.32911 | 1.62577 | 0.000647196 | 4.76754e-05 | 2.87415e-05 | 2560 | 3008.29ms | 53331 |
| simdjson (reflection) | 2(Loss) | true | 1868.88 | 27214.4 | 0.0689688 | 0.0911425 | 901864 | 2.74613 | 10.778 | 1.89501 | 0.000621985 | 0.000158371 | 0.000103239 | 2560 | 3464.05ms | 53331 |
| Glaze | 3(Loss) | true | 1778.49 | 28597.5 | 0.0358286 | 0.304226 | 513362 | 2.8685 | 11.4982 | 2.29749 | 0.00280896 | 7.72388e-05 | 4.6091e-05 | 4890 | 3581.2ms | 53331 |
| Jsonifier (two-stage) | 4(Loss) | true | 1730.28 | 29394.4 | 0.151881 | 0.0303112 | 159450 | 2.97869 | 11.2577 | 1.88122 | 0.0016189 | 7.055e-05 | 4.52364e-05 | 80 | 3691.08ms | 53331 |
| simdjson (ondemand) | 5(Loss) | true | 1677.19 | 30324.8 | 0.0561158 | 0.00385425 | 185331 | 3.03279 | 10.3042 | 1.95205 | 0.00096681 | 8.15661e-05 | 5.56958e-05 | 640 | 3752.65ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3156.31 | 16113.9 | 0.113997 | 0.0766813 | 107978 | 1.62159 | 6.11813 | 1.12807 | 0.000569029 | 3.18764e-05 | 2.13877e-05 | 320 | 2777.76ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 2237.84 | 22727.5 | 0.0353003 | 0.0980482 | 314753 | 2.2762 | 9.05142 | 1.38523 | 0.000858619 | 5.48605e-05 | 3.57339e-05 | 4890 | 3457.31ms | 53331 |
| simdjson (reflection) | 3(Loss) | true | 1991.26 | 25541.8 | 0.0425576 | 0.0887202 | 302480 | 2.56918 | 8.87442 | 1.45727 | 0.00832964 | 4.09808e-05 | 2.40318e-05 | 2560 | 3866.4ms | 53331 |
| Glaze | 4(Loss) | true | 1979.22 | 25697.1 | 0.0677361 | 0.335874 | 775622 | 2.58418 | 9.25825 | 1.79301 | 0.0146271 | 4.64303e-05 | 2.71814e-05 | 2560 | 3879.48ms | 53331 |
| simdjson (ondemand) | 5(Loss) | true | 1934.27 | 26294.4 | 0.0984924 | 0.0372723 | 214626 | 2.6673 | 8.21451 | 1.48699 | 0.00900743 | 5.16234e-05 | 3.35757e-05 | 320 | 3930.67ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15318.3 | 3647.08 | 0.0481844 | 0.0431673 | 15101.3 | 0.336813 | 1.10981 | 0.172462 | 1.97095e-05 | 2.50994e-05 | 1.47001e-05 | 4890 | 1097ms | 58581 |
| simdjson (reflection) | 2(Loss) | true | 13646.3 | 4093.95 | 0.0782314 | 0.0794485 | 410.305 | 0.381641 | 1.30739 | 0.190454 | 4.609e-05 | 7.25491e-06 | 1.70704e-06 | 40 | 1144.51ms | 58581 |
| Glaze | 3(Loss) | true | 7247.45 | 7708.53 | 0.0614756 | 0.150941 | 109814 | 0.710059 | 2.46411 | 0.370854 | 4.40688e-05 | 3.44584e-05 | 1.90881e-05 | 4890 | 1510.16ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15722.9 | 3553.24 | 0.0524844 | 0.0835995 | 17006.7 | 0.330907 | 1.09984 | 0.170158 | 2.11861e-05 | 1.41066e-05 | 7.63454e-06 | 4890 | 1085.07ms | 58581 |
| simdjson (reflection) | 2(Loss) | true | 13693.1 | 4079.95 | 0.0537445 | 0.0365966 | 12308.9 | 0.376217 | 1.29735 | 0.188167 | 3.43408e-05 | 1.95709e-05 | 1.03089e-05 | 2560 | 1142.52ms | 58581 |
| Glaze | 3(Loss) | true | 8846.59 | 6315.11 | 0.159929 | 0.571665 | 130566 | 0.581471 | 2.38902 | 0.353323 | 4.78104e-05 | 2.44987e-05 | 1.49366e-05 | 1280 | 1362.88ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2428.17 | 25569.5 | 0.0238414 | 0.0406964 | 181727 | 2.11066 | 7.49644 | 1.45718 | 0.000526144 | 8.7296e-05 | 6.04956e-05 | 4890 | 3289.63ms | 65103 |
| simdjson (reflection) | 2(Loss) | true | 2207.76 | 28122.2 | 0.0297372 | 0.118145 | 341986 | 2.31233 | 9.05667 | 1.55357 | 0.00115794 | 4.83016e-05 | 3.04504e-05 | 4890 | 3583.33ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 2023.1 | 30689 | 0.0254827 | 0.00135343 | 299065 | 2.52511 | 8.68386 | 1.60492 | 0.000865493 | 8.93723e-05 | 5.63933e-05 | 4890 | 3805.47ms | 65103 |
| Jsonifier (two-stage) | 4(Loss) | true | 1947.79 | 31875.6 | 0.0510143 | 0.0214987 | 676924 | 2.61362 | 9.95217 | 1.61222 | 0.000568294 | 8.71696e-05 | 5.5075e-05 | 2560 | 3934.55ms | 65103 |
| Glaze | 5(Loss) | true | 1566.23 | 39641 | 0.0442074 | 0.0981868 | 1.50171e+06 | 3.27225 | 10.6515 | 2.12841 | 0.0158154 | 0.000125929 | 8.38627e-05 | 4890 | 4707.31ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3297.03 | 18831.2 | 0.0718668 | 0.0369816 | 5494.6 | 1.56786 | 5.68972 | 1.0512 | 0.000465928 | 3.02085e-05 | 2.20164e-05 | 30 | 3068ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 2482.57 | 25009.2 | 0.0416209 | 0.135039 | 138686 | 2.04746 | 8.14647 | 1.20649 | 0.000508797 | 2.69885e-05 | 1.84083e-05 | 1280 | 3675.86ms | 65103 |
| simdjson (reflection) | 3(Loss) | true | 2349.81 | 26422.2 | 0.0547128 | 0.0616171 | 267501 | 2.17006 | 7.54462 | 1.20923 | 0.00720248 | 4.87089e-05 | 3.25446e-05 | 1280 | 3951.83ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 2278.12 | 27253.6 | 0.041846 | 0.0632239 | 332963 | 2.2402 | 6.99083 | 1.22965 | 0.00781584 | 3.39306e-05 | 2.31424e-05 | 2560 | 4024.74ms | 65103 |
| Glaze | 5(Loss) | true | 1992.35 | 31162.7 | 0.0416734 | 0.0341783 | 824705 | 2.56907 | 8.8435 | 1.72255 | 0.0130066 | 4.2924e-05 | 2.7237e-05 | 4890 | 4449.46ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15227.4 | 4933.77 | 0.0920786 | 0.4379 | 619.151 | 0.341306 | 1.10311 | 0.189774 | 6.30464e-05 | 1.10014e-05 | 5.92382e-06 | 30 | 1233.63ms | 78778 |
| Glaze | 2(Loss) | true | 4935.7 | 15221.5 | 0.0975377 | 0.137589 | 564283 | 1.03735 | 2.94129 | 0.453858 | 0.000101779 | 3.86222e-05 | 2.18276e-05 | 2560 | 2260.41ms | 78778 |
| simdjson (reflection) | 3(Loss) | true | 668.305 | 112417 | 0.0887407 | 0.263237 | 2.54769e+07 | 7.6066 | 28.4156 | 6.52374 | 0.0359946 | 0.00406115 | 0.000343866 | 2560 | 6123.63ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15309.8 | 4907.23 | 0.0675676 | 0.0625664 | 28144.3 | 0.33669 | 1.09513 | 0.187832 | 6.53537e-05 | 9.05928e-06 | 4.96847e-06 | 2560 | 1220.58ms | 78778 |
| Glaze | 2(Loss) | true | 5594.08 | 13430 | 0.0831309 | 0.290323 | 609518 | 0.912253 | 2.87615 | 0.438917 | 7.4489e-05 | 2.30541e-05 | 1.35973e-05 | 4890 | 2088.68ms | 78778 |
| simdjson (reflection) | 3(Loss) | true | 675.784 | 111172 | 0.125191 | 0.0918999 | 4.95884e+07 | 7.54064 | 28.4122 | 6.52299 | 0.0369076 | 0.00395055 | 0.000487565 | 2560 | 6076.78ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12012.2 | 4234.07 | 0.0832825 | 0.110881 | 373.03 | 0.433591 | 1.78579 | 0.246348 | 0.000163132 | 3.12514e-06 | 0 | 30 | 1145.2ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 8912.11 | 5706.89 | 0.138356 | 0.131373 | 4987.54 | 0.58256 | 2.80953 | 0.278975 | 0.000247511 | 1.5235e-05 | 1.14849e-05 | 80 | 1295.09ms | 53331 |
| simdjson (reflection) | 3(Loss) | true | 7691.84 | 6612.25 | 0.0422112 | 0.140289 | 19943.2 | 0.668741 | 3.10626 | 0.354034 | 0.000787659 | 5.91823e-06 | 2.15341e-06 | 2560 | 1391.59ms | 53331 |
| Glaze | 4(Loss) | true | 7586.95 | 6703.67 | 0.202948 | 0.197542 | 29615.2 | 0.682171 | 3.23521 | 0.502035 | 0.000714523 | 5.62525e-06 | 1.28912e-06 | 160 | 1399.67ms | 53331 |
| simdjson (ondemand) | 5(Loss) | true | 6935.26 | 7333.6 | 0.0689995 | 0.0502649 | 16387.3 | 0.745896 | 3.22852 | 0.391892 | 0.000817975 | 4.13104e-06 | 8.78945e-07 | 640 | 1467.5ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12603.6 | 4035.39 | 0.0404604 | 0.108141 | 13035.9 | 0.412247 | 1.71818 | 0.23041 | 0.000110384 | 3.64663e-06 | 1.04682e-06 | 4890 | 1144.6ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 9222.04 | 5515.09 | 0.0842683 | 0.104207 | 13823.4 | 0.559173 | 2.73291 | 0.261311 | 0.000229873 | 3.60367e-06 | 7.03156e-07 | 640 | 1295.91ms | 53331 |
| Glaze | 3(Loss) | true | 8072.19 | 6300.7 | 0.0283928 | 0.162079 | 15649.6 | 0.640909 | 3.08481 | 0.466821 | 0.000671847 | 3.95339e-06 | 1.23472e-06 | 4890 | 1376.23ms | 53331 |
| simdjson (reflection) | 4(Loss) | true | 7826.76 | 6498.27 | 0.0493991 | 0.187133 | 26380 | 0.659893 | 3.07437 | 0.34524 | 0.000823828 | 4.32148e-06 | 1.43561e-06 | 2560 | 1403.55ms | 53331 |
| simdjson (ondemand) | 5(Loss) | true | 7309.95 | 6957.69 | 0.086095 | 0.017924 | 22965 | 0.707684 | 3.07995 | 0.357241 | 0.00097932 | 3.66227e-06 | 6.44559e-07 | 640 | 1444.77ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11911.6 | 5212.34 | 0.0408558 | 0.00401062 | 22175.9 | 0.434251 | 1.83443 | 0.266716 | 0.000171834 | 4.11492e-06 | 1.44493e-06 | 4890 | 1245.36ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 9297.36 | 6677.92 | 0.0427132 | 0.143253 | 20828 | 0.556659 | 2.72355 | 0.249343 | 0.000204922 | 1.21442e-05 | 6.36611e-06 | 2560 | 1395.32ms | 65103 |
| simdjson (reflection) | 3(Loss) | true | 8674.24 | 7157.64 | 0.0489859 | 0.0604757 | 31471.8 | 0.593758 | 2.81576 | 0.303397 | 0.000666714 | 5.20209e-06 | 2.42404e-06 | 2560 | 1447.53ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 7862.39 | 7896.71 | 0.0405317 | 0.184862 | 26225.4 | 0.651318 | 2.9077 | 0.332811 | 0.000651456 | 6.10811e-06 | 3.10806e-06 | 2560 | 1523.52ms | 65103 |
| Glaze | 5(Loss) | true | 7194.16 | 8630.21 | 0.0517078 | 0.00137596 | 3186.22 | 0.719761 | 3.33719 | 0.549529 | 0.00103288 | 1.02722e-05 | 4.80009e-06 | 160 | 1593ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12405.2 | 5004.93 | 0.0451873 | 0.234195 | 13093.9 | 0.418249 | 1.77721 | 0.253306 | 0.000174237 | 2.82005e-06 | 6.30011e-07 | 2560 | 1245.21ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 9592.73 | 6472.3 | 0.033232 | 0.0603962 | 22622.5 | 0.5373 | 2.66078 | 0.234874 | 0.000153873 | 4.84053e-06 | 2.21138e-06 | 4890 | 1393.99ms | 65103 |
| simdjson (reflection) | 3(Loss) | true | 8774.23 | 7076.07 | 0.0460827 | 0.0144392 | 27220.7 | 0.584288 | 2.78486 | 0.295301 | 0.000699865 | 6.49812e-06 | 3.16806e-06 | 2560 | 1460.97ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 8285.07 | 7493.85 | 0.0396304 | 0.12179 | 22579.1 | 0.621374 | 2.78536 | 0.304303 | 0.00080348 | 3.63607e-06 | 1.23002e-06 | 2560 | 1496.08ms | 65103 |
| Glaze | 5(Loss) | true | 7590.27 | 8179.82 | 0.0364976 | 0.0200864 | 22816.8 | 0.679178 | 3.2163 | 0.521266 | 0.000916354 | 3.32406e-06 | 8.46015e-07 | 2560 | 1558.73ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3118.4 | 3612.36 | 0.0445481 | 0.129664 | 12663.4 | 1.67393 | 8.39223 | 1.43011 | 0.000980771 | 2.78217e-05 | 1.41446e-05 | 4890 | 1083.97ms | 11812 |
| Glaze | 2(Loss) | true | 1877.13 | 6001.07 | 0.0762724 | 0.142882 | 26816.5 | 2.73723 | 12.7765 | 2.67131 | 0.00165463 | 5.21186e-05 | 2.6853e-05 | 1280 | 1325.93ms | 11812 |
| Jsonifier (two-stage) | 3(Loss) | true | 1817.97 | 6196.38 | 0.100834 | 0.0012104 | 1561.52 | 2.85365 | 14.1928 | 2.2453 | 0.00506265 | 0.00012064 | 7.19607e-05 | 40 | 1346.21ms | 11812 |
| simdjson (reflection) | 4(Loss) | true | 1552.6 | 7255.43 | 0.172187 | 0.249762 | 4682.19 | 3.39961 | 13.4679 | 2.14422 | 0.0052743 | 8.46597e-05 | 2.82199e-05 | 30 | 1472.56ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 1284.97 | 8766.57 | 0.041482 | 0.155907 | 33854.7 | 4.01703 | 16.5792 | 2.93824 | 0.00610482 | 3.57489e-05 | 1.68327e-05 | 2560 | 1609.24ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3543.85 | 3178.69 | 0.0470753 | 0.0508526 | 2866.11 | 1.4716 | 7.55765 | 1.23315 | 0.000661867 | 1.66012e-05 | 4.96053e-06 | 1280 | 1091.53ms | 11812 |
| Glaze | 2(Loss) | true | 2140.49 | 5262.73 | 0.0306299 | 0.0716857 | 12706.4 | 2.42368 | 11.7878 | 2.44421 | 0.00120011 | 2.62982e-05 | 9.0546e-06 | 4890 | 1298.1ms | 11812 |
| Jsonifier (two-stage) | 3(Loss) | true | 1976.26 | 5700.05 | 0.044389 | 0.0559167 | 16388.8 | 2.62254 | 13.3585 | 2.04834 | 0.00448045 | 2.16279e-05 | 4.53062e-06 | 2560 | 1348.76ms | 11812 |
| simdjson (reflection) | 4(Loss) | true | 1611.24 | 6991.4 | 0.0294206 | 0.21717 | 20689 | 3.19266 | 12.9025 | 2.00728 | 0.00531664 | 2.99685e-05 | 1.35732e-05 | 4890 | 1478.55ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 1370.32 | 8220.57 | 0.0320928 | 0.0291315 | 34035.2 | 3.74976 | 15.7955 | 2.75923 | 0.00591463 | 3.70494e-05 | 1.50102e-05 | 4890 | 1603.74ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13807.9 | 815.825 | 0.139311 | 0.00612914 | 103.336 | 0.394091 | 1.82958 | 0.226719 | 8.46597e-05 | 2.96309e-05 | 6.34948e-06 | 80 | 801.615ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 11309.2 | 996.075 | 0.0809392 | 0.374272 | 3178.42 | 0.473275 | 2.085 | 0.279038 | 8.85377e-05 | 2.35974e-05 | 9.40086e-06 | 4890 | 822.277ms | 11812 |
| Glaze | 3(Loss) | true | 4419.08 | 2549.13 | 0.1544 | 0.158608 | 19828.3 | 1.17717 | 4.59897 | 0.713512 | 8.73714e-05 | 1.95114e-05 | 5.09281e-06 | 1280 | 980.241ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15667.5 | 718.994 | 0.0838617 | 0.201205 | 58.1698 | 0.348698 | 1.7787 | 0.21512 | 8.57179e-05 | 1.37572e-05 | 4.76211e-06 | 160 | 790.526ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 12474.4 | 903.031 | 0.0788286 | 0.101477 | 2477.89 | 0.431174 | 2.03378 | 0.26744 | 8.50406e-05 | 2.01694e-05 | 5.79979e-06 | 4890 | 809.782ms | 11812 |
| Glaze | 3(Loss) | true | 5124.85 | 2198.07 | 0.213778 | 0.233061 | 28263.1 | 1.03099 | 4.34609 | 0.657975 | 0.000125667 | 1.16407e-05 | 3.1086e-06 | 1280 | 966.045ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4492.09 | 5389.9 | 0.0600149 | 0.0214765 | 13393.4 | 1.14147 | 5.2188 | 0.959469 | 0.00209754 | 2.26793e-05 | 1.18782e-05 | 1280 | 1266.68ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 3208.37 | 7546.47 | 0.0453874 | 0.0189435 | 30032.9 | 1.60569 | 7.98826 | 1.20998 | 0.00296175 | 2.27254e-05 | 1.07857e-05 | 2560 | 1479.94ms | 25388 |
| simdjson (reflection) | 3(Loss) | true | 2980.7 | 8122.88 | 0.0466563 | 0.0643504 | 18384.5 | 1.73164 | 6.94356 | 1.02478 | 0.00271083 | 6.73916e-06 | 2.00021e-06 | 1280 | 1543.79ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 2536.79 | 9544.28 | 0.0486216 | 0.193281 | 105306 | 2.02169 | 8.40785 | 1.398 | 0.003129 | 3.05041e-05 | 1.69315e-05 | 4890 | 1683.1ms | 25388 |
| Glaze | 5(Loss) | true | 2396.11 | 10104.7 | 0.0998811 | 0.24006 | 32595.7 | 2.16246 | 9.30138 | 1.83902 | 0.00623523 | 1.18166e-05 | 4.67741e-06 | 320 | 1751.33ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4942.66 | 4898.55 | 0.134194 | 0.13321 | 1728.46 | 1.0522 | 4.82618 | 0.866787 | 0.00230916 | 1.3786e-05 | 9.84717e-07 | 40 | 1264.38ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 3482.26 | 6952.93 | 0.0673974 | 0.00121353 | 7027.04 | 1.49499 | 7.59571 | 1.1173 | 0.00273776 | 5.9083e-06 | 1.2309e-07 | 320 | 1477.75ms | 25388 |
| simdjson (reflection) | 3(Loss) | true | 3148.23 | 7690.62 | 0.0354896 | 0.146086 | 36427.9 | 1.63131 | 6.6845 | 0.961793 | 0.00250113 | 2.17161e-05 | 1.08097e-05 | 4890 | 1553.89ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 2714.91 | 8918.12 | 0.0751563 | 0.0813866 | 57502.6 | 1.89334 | 8.04593 | 1.31519 | 0.00298976 | 1.6094e-05 | 5.16977e-06 | 1280 | 1682.67ms | 25388 |
| Glaze | 5(Loss) | true | 2563.5 | 9444.86 | 0.0394353 | 0.239687 | 35514 | 2.01277 | 8.82228 | 1.72908 | 0.00578231 | 1.01703e-05 | 3.44651e-06 | 2560 | 1726.09ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19918.3 | 1495.51 | 0.066654 | 0.106997 | 1271.87 | 0.26558 | 1.14692 | 0.213575 | 5.6327e-05 | 1.02299e-05 | 3.17652e-06 | 1280 | 870.839ms | 31235 |
| Glaze | 2(Loss) | true | 6932.2 | 4297.05 | 0.0759244 | 0.163299 | 27248.5 | 0.749398 | 3.71446 | 0.623179 | 0.000589946 | 1.09928e-05 | 4.86484e-06 | 2560 | 1159.48ms | 31235 |
| simdjson (reflection) | 3(Loss) | true | 525.978 | 56633.6 | 0.132496 | 0.0955609 | 2.75336e+07 | 9.65628 | 37.1334 | 6.90496 | 0.0197721 | 0.000179548 | 9.84947e-05 | 4890 | 6391.2ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20588.3 | 1446.84 | 0.0733574 | 0.238599 | 5508.58 | 0.25772 | 1.13065 | 0.209829 | 4.60589e-05 | 1.30287e-05 | 7.88272e-06 | 4890 | 862.794ms | 31235 |
| Glaze | 2(Loss) | true | 7779.45 | 3829.07 | 0.148213 | 0.000897731 | 41226 | 0.671519 | 3.59673 | 0.597151 | 0.000588808 | 9.97979e-06 | 4.42713e-06 | 1280 | 1107.65ms | 31235 |
| simdjson (reflection) | 3(Loss) | true | 524.703 | 56771.2 | 0.244834 | 0.0921053 | 2.47292e+07 | 9.66042 | 37.1364 | 6.90754 | 0.0187459 | 0.000190441 | 0.000106901 | 1280 | 6390.96ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3221.86 | 3496.37 | 0.0377757 | 0.172385 | 8530.36 | 1.61313 | 6.50339 | 0.978074 | 0.00277192 | 1.17381e-05 | 4.06851e-06 | 4890 | 1067.27ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 3149.91 | 3576.23 | 0.0631468 | 0.0145689 | 6527.75 | 1.65154 | 8.47833 | 1.25135 | 0.00289179 | 1.32942e-05 | 2.44719e-06 | 1280 | 1079.42ms | 11812 |
| Glaze | 3(Loss) | true | 2770.86 | 4065.45 | 0.0986549 | 0.00434319 | 20590.4 | 1.87353 | 8.99619 | 1.54766 | 0.00229441 | 1.508e-05 | 9.19351e-06 | 1280 | 1124.53ms | 11812 |
| simdjson (reflection) | 4(Loss) | true | 2480.37 | 4541.58 | 0.0448284 | 0.239452 | 20268.9 | 2.09082 | 8.25034 | 1.20699 | 0.00187132 | 2.82891e-05 | 1.53045e-05 | 4890 | 1174.77ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 2467.74 | 4564.82 | 0.0499098 | 0.0131714 | 13288 | 2.10787 | 9.70742 | 1.55554 | 0.002828 | 1.75272e-05 | 6.15105e-06 | 2560 | 1180.37ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3301.27 | 3412.26 | 0.0860908 | 0.0363217 | 11046.1 | 1.58221 | 6.38241 | 0.945056 | 0.00272293 | 7.2093e-06 | 1.38895e-06 | 1280 | 1070.7ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 3227.99 | 3489.73 | 0.0377196 | 0.0146166 | 4435.65 | 1.61479 | 8.3593 | 1.21834 | 0.00272879 | 2.78451e-05 | 8.96202e-06 | 2560 | 1077.15ms | 11812 |
| Glaze | 3(Loss) | true | 2819.06 | 3995.94 | 0.0789637 | 0.0187921 | 12743.9 | 1.83055 | 8.81714 | 1.50246 | 0.00186562 | 9.06123e-06 | 3.83614e-06 | 1280 | 1123.28ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 2570.51 | 4382.32 | 0.0598785 | 0.0572406 | 8813.75 | 2.02079 | 9.53894 | 1.51473 | 0.00215082 | 2.639e-05 | 7.34158e-06 | 1280 | 1169.78ms | 11812 |
| simdjson (reflection) | 5(Loss) | true | 2514.31 | 4480.27 | 0.125811 | 0.11098 | 953.168 | 2.0694 | 8.14138 | 1.17609 | 0.00178068 | 1.97539e-05 | 0 | 30 | 1179.21ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5433.95 | 4455.67 | 0.0625197 | 0.160344 | 19865.5 | 0.953704 | 4.92103 | 0.675989 | 0.00151859 | 8.93939e-06 | 2.73874e-06 | 2560 | 1169.8ms | 25388 |
| Jsonifier | 2(Loss) | true | 5005.4 | 4837.15 | 0.0742609 | 0.0693037 | 516.131 | 1.03926 | 4.31062 | 0.703521 | 0.00164546 | 1.57555e-05 | 4.92359e-06 | 40 | 1206.03ms | 25388 |
| simdjson (reflection) | 3(Loss) | true | 4648.9 | 5208.09 | 0.0420987 | 0.12281 | 12306.5 | 1.11284 | 4.53202 | 0.592327 | 0.000888461 | 1.27706e-05 | 5.03129e-06 | 2560 | 1243.23ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 4565.08 | 5303.71 | 0.0877066 | 0.0157883 | 1731.07 | 1.11758 | 5.20994 | 0.75449 | 0.00135202 | 7.87774e-06 | 9.84717e-07 | 80 | 1248.8ms | 25388 |
| Glaze | 5(Loss) | true | 3665.64 | 6605.09 | 0.18014 | 0.050031 | 22651.5 | 1.41214 | 6.80471 | 1.17926 | 0.00371238 | 7.87774e-06 | 4.67741e-06 | 160 | 1383.55ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5581.62 | 4337.79 | 0.0238881 | 0.116571 | 687.197 | 0.932605 | 4.86565 | 0.660627 | 0.00144193 | 8.98554e-06 | 1.66171e-06 | 640 | 1167.84ms | 25388 |
| Jsonifier | 2(Loss) | true | 5091.56 | 4755.3 | 0.0707435 | 0.0413403 | 452.677 | 1.02112 | 4.25571 | 0.688239 | 0.00156964 | 3.93887e-06 | 0 | 40 | 1207.46ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 4804.48 | 5039.44 | 0.0791728 | 0.150152 | 20376.4 | 1.08164 | 5.13156 | 0.735505 | 0.00105617 | 1.29244e-05 | 2.83106e-06 | 1280 | 1241.52ms | 25388 |
| simdjson (reflection) | 4(Loss) | true | 4709.14 | 5141.46 | 0.0901302 | 0.0580723 | 1717.92 | 1.10349 | 4.48133 | 0.57795 | 0.000849319 | 2.46179e-05 | 9.84717e-06 | 80 | 1249.37ms | 25388 |
| Glaze | 5(Loss) | true | 3756.31 | 6445.66 | 0.0519805 | 0.185801 | 14369 | 1.37961 | 6.72062 | 1.15822 | 0.00352347 | 8.61628e-06 | 1.63094e-06 | 1280 | 1377.57ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2942.36 | 35106.3 | 0.033662 | 0.00199835 | 357512 | 1.74365 | 7.19102 | 1.51687 | 0.00215594 | 2.05423e-05 | 1.39028e-05 | 2560 | 4245.51ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 2292.5 | 45058 | 0.0442045 | 0.152103 | 253896 | 2.23698 | 9.90554 | 1.82499 | 0.00221485 | 1.02712e-05 | 6.60701e-06 | 640 | 5247.33ms | 108313 |
| Glaze | 3(Loss) | true | 2210.2 | 46735.8 | 0.0312234 | 0.0692211 | 545128 | 2.3129 | 10.0505 | 1.93999 | 0.00297236 | 2.57284e-05 | 1.65356e-05 | 2560 | 5417.3ms | 108313 |
| simdjson (reflection) | 4(Loss) | true | 1753.56 | 58906.1 | 0.0275121 | 0.0146421 | 672369 | 2.88703 | 12.6879 | 1.8254 | 0.0016534 | 4.12433e-05 | 3.09577e-05 | 2560 | 6612.62ms | 108313 |
| simdjson (ondemand) | 5(Loss) | true | 1638.28 | 63051 | 0.0951235 | 0.0225164 | 107915 | 3.14538 | 13.4204 | 2.29131 | 0.00265465 | 2.67743e-05 | 1.78495e-05 | 30 | 7094.5ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3479.44 | 29687.4 | 0.051572 | 0.000505268 | 150020 | 1.4715 | 6.48048 | 1.3503 | 0.00187065 | 3.82283e-06 | 1.80322e-06 | 640 | 3878.48ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 2636.22 | 39183.2 | 0.0353011 | 0.121236 | 244898 | 1.95347 | 9.19686 | 1.65883 | 0.00185311 | 1.09492e-05 | 8.14336e-06 | 1280 | 4849.1ms | 108313 |
| Glaze | 3(Loss) | true | 2461.35 | 41966.9 | 0.0335058 | 0.10518 | 506166 | 2.07605 | 9.37663 | 1.78034 | 0.00271617 | 1.16092e-05 | 7.91976e-06 | 2560 | 5106.38ms | 108313 |
| simdjson (reflection) | 4(Loss) | true | 1812.09 | 57003.5 | 0.0196541 | 0.40587 | 613788 | 2.81671 | 12.4385 | 1.76562 | 0.00171602 | 3.48966e-05 | 2.74464e-05 | 4890 | 6621.72ms | 108313 |
| simdjson (ondemand) | 5(Loss) | true | 1748.24 | 59085.3 | 0.0182088 | 0.139584 | 566020 | 2.91529 | 12.8115 | 2.14855 | 0.00258989 | 1.49268e-05 | 1.0067e-05 | 4890 | 6804.69ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18099.7 | 5707.01 | 0.061451 | 0.0782365 | 60142.7 | 0.286419 | 1.22119 | 0.150518 | 7.88973e-05 | 5.37335e-06 | 2.25054e-06 | 4890 | 1306.5ms | 108313 |
| simdjson (reflection) | 2(Loss) | true | 17964 | 5750.12 | 0.0625877 | 1.00799 | 63334.6 | 0.28609 | 1.26519 | 0.155088 | 6.60096e-05 | 5.89823e-06 | 2.22033e-06 | 4890 | 1310.07ms | 108313 |
| Glaze | 3(Loss) | true | 5623.29 | 18369.2 | 0.0814027 | 0.0323921 | 1.09337e+06 | 0.901711 | 3.01924 | 0.399195 | 0.000271309 | 8.65287e-06 | 4.53129e-06 | 4890 | 2588.58ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17761.7 | 5815.63 | 0.069838 | 0.0917551 | 21114.8 | 0.290604 | 1.21838 | 0.149917 | 9.16182e-05 | 3.27465e-06 | 1.6806e-06 | 1280 | 1306.96ms | 108313 |
| simdjson (reflection) | 2(Loss) | true | 17339 | 5957.41 | 0.044052 | 0.207521 | 33678.6 | 0.298846 | 1.26204 | 0.154414 | 5.7149e-05 | 3.2984e-06 | 1.38582e-06 | 4890 | 1331.04ms | 108313 |
| Glaze | 3(Loss) | true | 6584.68 | 15687.2 | 0.0575922 | 0.221383 | 399143 | 0.77534 | 2.97447 | 0.388938 | 0.00028633 | 4.27829e-06 | 2.49599e-06 | 4890 | 2298.76ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4069.35 | 43045.7 | 0.021558 | 0.0378431 | 421102 | 1.25941 | 5.36909 | 1.11341 | 0.00148865 | 1.89038e-05 | 1.1314e-05 | 4890 | 5044.23ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 3478.77 | 50353.4 | 0.0827592 | 0.0269171 | 138925 | 1.48014 | 6.65148 | 1.13788 | 0.00148978 | 8.71094e-06 | 6.53321e-06 | 80 | 5802.51ms | 183677 |
| simdjson (reflection) | 3(Loss) | true | 2769.39 | 63251.4 | 0.0424621 | 0.0280572 | 923325 | 1.82552 | 8.04975 | 1.09865 | 0.00101138 | 3.32402e-05 | 1.68349e-05 | 1280 | 7079.27ms | 183677 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 2595.58 | 67487 | 0.124767 | 0.0564316 | 567189 | 1.9773 | 8.49356 | 1.37574 | 0.00152693 | 1.41553e-05 | 1.08206e-05 | 80 | 7519.64ms | 183677 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 2589.18 | 67653.8 | 0.0516784 | 0.168363 | 5.97739e+06 | 1.9805 | 8.76365 | 1.73461 | 0.00305914 | 6.35975e-05 | 4.54575e-05 | 4890 | 7506.89ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4648.21 | 37685.1 | 0.0535242 | 0.0789272 | 260387 | 1.10313 | 4.95384 | 1.01611 | 0.00133784 | 5.96921e-05 | 5.16872e-05 | 640 | 4665.3ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 3856.39 | 45422.8 | 0.0961726 | 0.128663 | 9.33167e+06 | 1.32283 | 6.23503 | 1.04039 | 0.00126774 | 1.75677e-05 | 1.13251e-05 | 4890 | 5442.38ms | 183677 |
| simdjson (reflection) | 3(Loss) | true | 2854.15 | 61373.2 | 0.0202997 | 0.0255727 | 759005 | 1.7828 | 7.92159 | 1.06734 | 0.00104986 | 1.53766e-05 | 1.06504e-05 | 4890 | 7059.26ms | 183677 |
| Glaze | 4(Loss) | true | 2803.6 | 62479.6 | 0.10563 | 0.0947807 | 696905 | 1.82014 | 8.35754 | 1.63914 | 0.00282296 | 5.6485e-06 | 3.84506e-06 | 160 | 7156.63ms | 183677 |
| simdjson (ondemand) | 5(Loss) | true | 2753.74 | 63610.9 | 0.0524794 | 0.0907556 | 356608 | 1.83467 | 8.12782 | 1.29067 | 0.00146238 | 8.47275e-06 | 5.95475e-06 | 320 | 7252.35ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18863.9 | 10817 | 0.0395816 | 0.0229546 | 46928.7 | 0.272182 | 1.10295 | 0.185925 | 0.00012874 | 4.1187e-06 | 2.20358e-06 | 2560 | 1809.74ms | 213963 |
| Glaze | 2(Loss) | true | 5629.95 | 36243.8 | 0.227001 | 0.00348347 | 1.08304e+06 | 0.909441 | 3.59362 | 0.576408 | 0.000575479 | 1.68253e-05 | 1.03698e-05 | 160 | 4428.28ms | 213963 |
| simdjson (reflection) | 3(Loss) | true | 471.974 | 432335 | 0.185743 | 0.148013 | 4.12713e+08 | 10.7555 | 40.252 | 8.21518 | 0.0405849 | 0.21656 | 0.00114386 | 640 | 5632.75ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19117 | 10673.8 | 0.059784 | 0.0243573 | 52121.7 | 0.269073 | 1.10002 | 0.185242 | 0.000123539 | 3.73531e-06 | 2.39162e-06 | 1280 | 1797.8ms | 213963 |
| Glaze | 2(Loss) | true | 6446.45 | 31653.2 | 0.0654725 | 0.41998 | 2.10021e+06 | 0.788266 | 3.56479 | 0.569832 | 0.000556645 | 8.10109e-06 | 4.90978e-06 | 4890 | 3902.39ms | 213963 |
| simdjson (reflection) | 3(Loss) | true | 471.52 | 432752 | 0.187559 | 0.0189258 | 4.21632e+08 | 10.6895 | 40.2524 | 8.21528 | 0.0402423 | 0.215181 | 0.00121643 | 640 | 5621.19ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7293.29 | 14163.1 | 0.0320097 | 0.0293819 | 52616 | 0.702928 | 3.21069 | 0.603695 | 0.000494566 | 3.86611e-06 | 1.92584e-06 | 2560 | 2143.23ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 5060.02 | 20414 | 0.0307055 | 0.0856476 | 100584 | 1.00719 | 5.33997 | 0.586947 | 0.0010959 | 5.26902e-06 | 3.47301e-06 | 2560 | 2766.42ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 4659.69 | 22167.8 | 0.0291494 | 0.013415 | 106892 | 1.09481 | 5.60851 | 0.71635 | 0.0016006 | 6.11293e-06 | 3.57399e-06 | 2560 | 2941.31ms | 108313 |
| Glaze | 4(Loss) | true | 4293.05 | 24061.1 | 0.0728683 | 0.0694299 | 393474 | 1.18673 | 6.68783 | 1.23732 | 0.000960202 | 4.83264e-06 | 1.73831e-06 | 1280 | 3144.08ms | 108313 |
| simdjson (reflection) | 5(Loss) | true | 4220.09 | 24477 | 0.0335692 | 0.0297098 | 172838 | 1.21315 | 5.42552 | 0.674536 | 0.00148838 | 8.58334e-06 | 5.56475e-06 | 2560 | 3177.41ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7617.74 | 13559.8 | 0.0509398 | 0.0908116 | 122142 | 0.674305 | 3.07723 | 0.566054 | 0.000427158 | 3.0222e-06 | 1.06751e-06 | 2560 | 2104.59ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 5207.36 | 19836.4 | 0.115882 | 0.207024 | 84542.8 | 0.974448 | 5.2066 | 0.549306 | 0.00104691 | 2.19272e-06 | 5.19328e-07 | 160 | 2715.44ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 4847.28 | 21309.9 | 0.130893 | 0.0419581 | 62242.8 | 1.06357 | 5.44786 | 0.673899 | 0.00140057 | 1.48874e-05 | 1.37333e-05 | 80 | 2886.32ms | 108313 |
| Glaze | 4(Loss) | true | 4411 | 23417.7 | 0.11147 | 0.0685916 | 436096 | 1.15412 | 6.5318 | 1.1949 | 0.000846029 | 3.64972e-06 | 1.09636e-06 | 640 | 3073.18ms | 108313 |
| simdjson (reflection) | 5(Loss) | true | 4245.85 | 24328.6 | 0.0330193 | 0.02365 | 165200 | 1.20376 | 5.39744 | 0.666938 | 0.00148509 | 6.45915e-06 | 4.23757e-06 | 2560 | 3175.4ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9481.09 | 18475.5 | 0.0231225 | 0.39981 | 89242.6 | 0.540514 | 2.55744 | 0.461016 | 0.00047659 | 3.61843e-06 | 2.44494e-06 | 4890 | 2580.14ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 7219.65 | 24262.7 | 0.019846 | 0.212422 | 113379 | 0.707302 | 3.81391 | 0.374489 | 0.000609581 | 5.15041e-06 | 3.73088e-06 | 4890 | 3151.92ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 6714.7 | 26087.2 | 0.0653451 | 0.100761 | 92989 | 0.764495 | 3.88567 | 0.446959 | 0.000975302 | 2.50099e-06 | 1.78642e-06 | 320 | 3345.24ms | 183677 |
| simdjson (reflection) | 4(Loss) | true | 6139.57 | 28531 | 0.0551034 | 0.0247681 | 632749 | 0.835773 | 3.7775 | 0.42223 | 0.000873585 | 6.33968e-06 | 2.83063e-06 | 2560 | 3587.31ms | 183677 |
| Glaze | 5(Loss) | true | 4931.14 | 35522.8 | 0.0373731 | 0.092487 | 451204 | 1.03539 | 5.45042 | 1.06754 | 0.000822976 | 3.63878e-06 | 1.53122e-06 | 2560 | 4278.56ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9871.33 | 17745.1 | 0.173734 | 0.0437401 | 38017.7 | 0.522619 | 2.47873 | 0.438819 | 0.000443986 | 3.40271e-06 | 1.90552e-06 | 40 | 2529.21ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 7454.31 | 23498.9 | 0.0240292 | 0.0165493 | 155912 | 0.687112 | 3.73526 | 0.352292 | 0.000559258 | 7.75791e-06 | 4.20851e-06 | 4890 | 3106.1ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 6853.88 | 25557.5 | 0.0223869 | 0.229861 | 160078 | 0.744567 | 3.79068 | 0.421855 | 0.00081695 | 6.53543e-06 | 3.02723e-06 | 4890 | 3298.3ms | 183677 |
| simdjson (reflection) | 4(Loss) | true | 6152.29 | 28472 | 0.041274 | 0.0647463 | 176767 | 0.831038 | 3.76094 | 0.41775 | 0.000857526 | 6.84371e-06 | 4.97647e-06 | 1280 | 3591.05ms | 183677 |
| Glaze | 5(Loss) | true | 5090.77 | 34408.9 | 0.107386 | 0.036487 | 436902 | 1.00053 | 5.35781 | 1.04241 | 0.000710861 | 3.35167e-06 | 6.46515e-07 | 320 | 4176.18ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 904.894 | 1.93307e+06 | 0.0906787 | 0.101458 | 4.91617e+08 | 5.61486 | 24.2675 | 4.95807 | 0.0264522 | 0.0826444 | 0.00121314 | 160 | 6029.56ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 746.752 | 2.34245e+06 | 0.102678 | 0.0251277 | 4.62787e+08 | 6.77595 | 27.7115 | 5.33043 | 0.0381026 | 0.147121 | 0.00180908 | 80 | 7299.2ms | 1834197 |
| simdjson (reflection) | 3(Loss) | true | 725.711 | 2.41036e+06 | 0.154481 | 0.215177 | 5.54593e+08 | 7.01834 | 31.2881 | 5.78963 | 0.0245149 | 0.139615 | 0.00198299 | 40 | 7539.08ms | 1834197 |
| Glaze | 4(Loss) | true | 661.427 | 2.64463e+06 | 0.0851862 | 0.0267375 | 8.12058e+08 | 7.70714 | 32.3748 | 6.31425 | 0.0356017 | 0.0856151 | 0.00169069 | 160 | 8211.88ms | 1834197 |
| simdjson (ondemand) | 5(Loss) | true | 632.933 | 2.76369e+06 | 0.11955 | 0.367584 | 8.73304e+08 | 8.04219 | 33.022 | 6.06114 | 0.03062 | 0.151237 | 0.00264522 | 80 | 8618.71ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1027.79 | 1.70193e+06 | 0.206668 | 0.0714815 | 3.7115e+08 | 4.96281 | 21.2903 | 4.26857 | 0.0253178 | 0.0567425 | 0.000982792 | 30 | 6014.55ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 830.465 | 2.10632e+06 | 0.223356 | 0.0137098 | 6.64e+08 | 6.12089 | 24.7387 | 4.6422 | 0.0368612 | 0.121062 | 0.00154142 | 30 | 7290.95ms | 1834197 |
| simdjson (reflection) | 3(Loss) | true | 820.061 | 2.13304e+06 | 0.0699228 | 0.114602 | 3.55924e+08 | 6.20483 | 28.2766 | 5.08573 | 0.0194414 | 0.112964 | 0.00115128 | 160 | 7355.36ms | 1834197 |
| Glaze | 4(Loss) | true | 719.879 | 2.42989e+06 | 0.075387 | 0.00835616 | 5.36891e+08 | 7.09961 | 29.3983 | 5.62466 | 0.0342743 | 0.0601873 | 0.00128791 | 160 | 8267.67ms | 1834197 |
| simdjson (ondemand) | 5(Loss) | true | 705.808 | 2.47833e+06 | 0.0808286 | 0.282423 | 6.42049e+08 | 7.21281 | 30.0177 | 5.36492 | 0.0256344 | 0.120746 | 0.00187722 | 160 | 8460.56ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2080.53 | 881118 | 0.062889 | 0.349606 | 9.82578e+07 | 2.46894 | 7.94779 | 1.21826 | 0.00541074 | 0.0500156 | 0.000866432 | 320 | 5604.64ms | 1922245 |
| simdjson (reflection) | 2(Loss) | true | 1405.85 | 1.30398e+06 | 0.0713655 | 0.137729 | 2.7712e+08 | 3.65754 | 13.1441 | 1.12006 | 0.00826387 | 0.0533986 | 0.00127781 | 320 | 8287.54ms | 1922245 |
| Glaze | 3(Loss) | true | 967.024 | 1.80826e+06 | 0.258415 | 0.253668 | 3.49366e+09 | 5.27111 | 16.0443 | 1.053 | 0.000995111 | 0.0842475 | 0.00183907 | 160 | 5628.3ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2070.74 | 885287 | 0.127412 | 0.0733586 | 5.08918e+07 | 2.47603 | 7.94761 | 1.21823 | 0.0055106 | 0.0499652 | 0.000658124 | 40 | 5611.02ms | 1922245 |
| simdjson (reflection) | 2(Loss) | true | 1398.87 | 1.31049e+06 | 0.187447 | 0.0894306 | 2.4137e+08 | 3.67222 | 13.1439 | 1.12002 | 0.00857242 | 0.0531328 | 0.00126417 | 40 | 8294.71ms | 1922245 |
| Glaze | 3(Loss) | true | 1021.08 | 1.71253e+06 | 0.534252 | 0.0117882 | 3.34834e+09 | 5.05453 | 16.0429 | 1.0527 | 0.0009898 | 0.050882 | 0.0020534 | 40 | 5341.99ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2664.33 | 2.63152e+06 | 0.145212 | 0.15259 | 1.16818e+09 | 1.9042 | 7.84773 | 1.37525 | 0.0101341 | 0.061557 | 0.00165619 | 80 | 8194.77ms | 7351818 |
| Jsonifier | 2(Loss) | true | 2651.94 | 2.64382e+06 | 0.114328 | 0.106752 | 7.30905e+08 | 1.92609 | 8.05432 | 1.76226 | 0.00774621 | 0.0336444 | 0.00103966 | 80 | 8224.46ms | 7351818 |
| simdjson (reflection) | 3(Loss) | true | 2569.7 | 2.72843e+06 | 0.0896122 | 0.0325789 | 9.56489e+08 | 1.96504 | 8.79883 | 1.4823 | 0.0060079 | 0.0594358 | 0.00120679 | 160 | 8482.48ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 2293.6 | 3.05688e+06 | 0.103204 | 0.245617 | 1.59247e+09 | 2.21701 | 9.23114 | 1.54995 | 0.0074089 | 0.0620873 | 0.00203743 | 160 | 9552.17ms | 7351818 |
| Glaze | 5(Loss) | true | 2068.8 | 3.38904e+06 | 0.170094 | 0.567612 | 1.3292e+09 | 2.45195 | 11.2343 | 2.23772 | 0.00941807 | 0.0342908 | 0.00177608 | 40 | 5115.51ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2943.83 | 2.38167e+06 | 0.0971238 | 0.000997189 | 8.56122e+08 | 1.73077 | 7.10562 | 1.20347 | 0.00982174 | 0.0550079 | 0.00124087 | 160 | 8162.74ms | 7351818 |
| Jsonifier | 2(Loss) | true | 2904.87 | 2.41362e+06 | 0.123895 | 0.12942 | 7.15382e+08 | 1.75313 | 7.31224 | 1.59049 | 0.00744713 | 0.0271244 | 0.00114943 | 80 | 8244.53ms | 7351818 |
| simdjson (reflection) | 3(Loss) | true | 2887.4 | 2.42822e+06 | 0.0877087 | 0.00187686 | 7.25739e+08 | 1.7596 | 8.04742 | 1.30674 | 0.00480571 | 0.0524094 | 0.00124297 | 160 | 8269.11ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 2515.54 | 2.78717e+06 | 0.151529 | 0.0343005 | 1.42696e+09 | 2.01472 | 8.48154 | 1.37631 | 0.0061509 | 0.0540652 | 0.00190966 | 80 | 9394.65ms | 7351818 |
| Glaze | 5(Loss) | true | 2227.4 | 3.14772e+06 | 0.0948608 | 0.071005 | 7.13271e+08 | 2.28443 | 10.4908 | 2.06542 | 0.00900359 | 0.0278945 | 0.00143198 | 80 | 5102.04ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7830.71 | 1.22017e+06 | 0.160174 | 0.153237 | 6.11143e+08 | 0.654774 | 2.11034 | 0.379652 | 0.00104247 | 0.0249812 | 0.000294064 | 160 | 7735.24ms | 10018896 |
| Glaze | 2(Loss) | true | 3070.22 | 3.08454e+06 | 0.357481 | 0.465788 | 9.72697e+09 | 1.65831 | 4.41445 | 0.474341 | 0.000730416 | 0.0792902 | 0.015236 | 80 | 9648.76ms | 9930228 |
| simdjson (reflection) | 3(Loss) | true | 310.271 | 3.07949e+07 | 0.229741 | 0.455122 | 1.50161e+11 | 12.2179 | 34.4124 | 4.90124 | 0.0139945 | 0.255474 | 0.127971 | 30 | 9233.38ms | 10018896 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7951.92 | 1.20157e+06 | 0.308385 | 0.0900262 | 5.49214e+08 | 0.64893 | 2.08672 | 0.37573 | 0.00101948 | 0.0248215 | 0.000281798 | 40 | 7694.72ms | 10018896 |
| Glaze | 2(Loss) | true | 4125.19 | 2.2957e+06 | 0.152416 | 0.0496696 | 1.95891e+09 | 1.24189 | 4.41405 | 0.474255 | 0.000784461 | 0.0227072 | 0.000683889 | 160 | 7150.11ms | 9930228 |
| simdjson (reflection) | 3(Loss) | true | 429.553 | 2.22435e+07 | 0.460104 | 1.00717 | 3.14223e+11 | 11.7842 | 34.4115 | 4.90027 | 0.0132583 | 0.318794 | 0.171002 | 30 | 6645.19ms | 10018896 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 28891.6 | 60544.5 | 0.0860598 | 0.115101 | 1.32757e+07 | 0.177547 | 0.855941 | 0.0784894 | 1.02032e-05 | 0.00465093 | 3.6957e-05 | 4890 | 6835.86ms | 1834197 |
| Glaze | 2(Loss) | true | 15256.6 | 114654 | 0.119765 | 0.557413 | 4.82699e+07 | 0.335813 | 1.23499 | 0.110447 | 0.001152 | 0.004685 | 5.62007e-05 | 2560 | 6271ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 5153.79 | 339406 | 0.0927814 | 0.0402481 | 1.26932e+08 | 0.991045 | 5.22086 | 0.304324 | 0.000975748 | 0.0755513 | 0.000182322 | 1280 | 8880.16ms | 1834197 |
| simdjson (reflection) | 4(Loss) | true | 4356.13 | 401556 | 0.140895 | 0.130088 | 2.04862e+08 | 1.17358 | 6.50462 | 0.877223 | 0.00389987 | 0.0755014 | 0.000202573 | 640 | 5220.92ms | 1834197 |
| simdjson (ondemand) | 5(Loss) | true | 4326.82 | 404275 | 0.125949 | 0.395316 | 1.65931e+08 | 1.17484 | 6.50468 | 0.877245 | 0.0039356 | 0.0754589 | 0.00027342 | 640 | 5240.32ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 28824.5 | 60685.3 | 0.102592 | 0.066994 | 1.89542e+07 | 0.177737 | 0.855771 | 0.0784458 | 9.65412e-06 | 0.00466076 | 3.25443e-05 | 4890 | 6823.3ms | 1834197 |
| Glaze | 2(Loss) | true | 15366.9 | 113830 | 0.123447 | 0.280932 | 1.26374e+07 | 0.334159 | 1.23479 | 0.110401 | 0.00114725 | 0.00468998 | 4.93872e-05 | 640 | 6260.46ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 5150.7 | 339610 | 0.0746557 | 0.233084 | 8.22802e+07 | 0.988653 | 5.22069 | 0.30428 | 0.000912092 | 0.0755242 | 0.000158118 | 1280 | 8893.15ms | 1834197 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 4346.56 | 402440 | 0.115419 | 0.0501857 | 3.45206e+07 | 1.17187 | 6.50444 | 0.877179 | 0.00391728 | 0.0754804 | 0.000138405 | 160 | 5247.02ms | 1834197 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 4342.15 | 402848 | 0.166645 | 0.128347 | 7.21082e+07 | 1.17569 | 6.50447 | 0.877197 | 0.00402914 | 0.075419 | 0.000195791 | 160 | 5236.41ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 27676.3 | 253331 | 0.383135 | 0.183844 | 3.01459e+08 | 0.184559 | 0.882985 | 0.0782403 | 0.000304841 | 0.0157637 | 9.49642e-05 | 320 | 6698.2ms | 7351818 |
| Glaze | 2(Loss) | true | 17519.9 | 400187 | 0.165077 | 0.331831 | 2.79304e+08 | 0.292705 | 1.22286 | 0.109665 | 0.000337671 | 0.0157314 | 0.000137733 | 640 | 5175.47ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 11035.6 | 635332 | 0.144555 | 0.107081 | 5.39821e+08 | 0.463041 | 2.11406 | 0.105948 | 0.00127242 | 0.0423878 | 0.000155434 | 640 | 8215.33ms | 7351818 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 9617.27 | 729026 | 0.12911 | 0.0766169 | 5.67007e+08 | 0.5292 | 2.61511 | 0.256625 | 0.00104543 | 0.0424246 | 0.000222049 | 640 | 9353.34ms | 7351818 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 9616.13 | 729113 | 0.232939 | 0.0590153 | 9.23046e+08 | 0.528999 | 2.6151 | 0.25662 | 0.00103785 | 0.0424293 | 0.000193064 | 320 | 9393.8ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 27464.9 | 255280 | 0.220212 | 0.113058 | 4.04506e+08 | 0.184735 | 0.882942 | 0.0782294 | 0.000300468 | 0.0157462 | 0.000101522 | 1280 | 6705.31ms | 7351818 |
| Glaze | 2(Loss) | true | 17531 | 399933 | 0.153876 | 0.0919906 | 2.42381e+08 | 0.292571 | 1.22281 | 0.109654 | 0.00033735 | 0.0157242 | 0.000127855 | 640 | 5190.48ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 10956.7 | 639902 | 0.160433 | 0.292396 | 6.74518e+08 | 0.465764 | 2.11401 | 0.105937 | 0.00127193 | 0.0423805 | 0.000174865 | 640 | 8218.56ms | 7351818 |
| simdjson (reflection) | 4(Loss) | true | 9671.61 | 724930 | 0.184067 | 0.220098 | 5.6976e+08 | 0.52888 | 2.61505 | 0.256609 | 0.00102936 | 0.0424237 | 0.00021839 | 320 | 9358.8ms | 7351818 |
| simdjson (ondemand) | 5(Loss) | true | 9563.33 | 733138 | 0.128045 | 0.218121 | 5.63999e+08 | 0.530399 | 2.61506 | 0.256613 | 0.0010398 | 0.0424147 | 0.000223078 | 640 | 9411.25ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1636.95 | 379019 | 0.105517 | 0.257136 | 2.5591e+07 | 3.11514 | 15.6786 | 3.07982 | 0.00741543 | 0.0190393 | 0.000438834 | 160 | 9898.65ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1338.51 | 463527 | 0.0926728 | 0.0614442 | 1.18096e+08 | 3.80009 | 18.6404 | 3.35573 | 0.0113028 | 0.0580283 | 0.000618167 | 640 | 5991.34ms | 650573 |
| Glaze | 3(Loss) | true | 1249.82 | 496418 | 0.131333 | 0.108533 | 6.80088e+07 | 4.04508 | 19.3982 | 3.42471 | 0.0105809 | 0.0284858 | 0.000516016 | 160 | 6393.74ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1216.13 | 510173 | 0.0802661 | 0.218359 | 2.68299e+07 | 4.16616 | 20.2306 | 3.00828 | 0.00329707 | 0.0703706 | 0.000569296 | 160 | 6559.96ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 1203.13 | 515682 | 0.0726481 | 0.176511 | 8.98242e+07 | 4.19757 | 22.0562 | 3.83672 | 0.00381 | 0.0597391 | 0.000703233 | 640 | 6691.31ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1753.54 | 353819 | 0.0450977 | 0.0733846 | 1.62948e+07 | 2.90462 | 14.5868 | 2.83379 | 0.00714893 | 0.0160424 | 0.000318258 | 640 | 9860.55ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1433.48 | 432816 | 0.0580516 | 0.279012 | 4.04031e+07 | 3.57337 | 17.549 | 3.10966 | 0.0111838 | 0.0507617 | 0.000460757 | 640 | 5956.2ms | 650573 |
| Glaze | 3(Loss) | true | 1386.92 | 447346 | 0.0841154 | 0.133325 | 2.26547e+07 | 3.67959 | 18.244 | 3.1665 | 0.00990638 | 0.00558638 | 3.98975e-05 | 160 | 6118.45ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1340.18 | 462950 | 0.12114 | 0.122693 | 2.51612e+07 | 3.77111 | 19.0384 | 2.74141 | 0.00257173 | 0.0233606 | 0.000330132 | 80 | 6269.33ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 1287.91 | 481738 | 0.112227 | 0.0630158 | 4.67664e+07 | 3.95331 | 20.9277 | 3.58215 | 0.00332937 | 0.0449088 | 0.00044211 | 160 | 6534.83ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1973.1 | 317927 | 0.0300901 | 0.0273686 | 1.17142e+07 | 2.59093 | 10.6727 | 1.0097 | 0.0014879 | 0.00612169 | 0.00015343 | 1280 | 8305.17ms | 657773 |
| simdjson (reflection) | 2(Loss) | true | 1910.72 | 328307 | 0.0488252 | 0.00135875 | 1.64448e+07 | 2.68476 | 9.75874 | 0.833625 | 0.00265403 | 0.00675239 | 0.000179792 | 640 | 8565.61ms | 657773 |
| Glaze | 3(Loss) | true | 1520.76 | 403034 | 0.07384 | 0.0641619 | 2.83411e+07 | 3.36403 | 11.2091 | 0.782445 | 0.000207992 | 0.0407081 | 0.00060074 | 320 | 5238.37ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1971.53 | 318180 | 0.0629625 | 0.0297679 | 5.13711e+07 | 2.58794 | 10.6718 | 1.00948 | 0.00149702 | 0.00605337 | 0.000170412 | 1280 | 8298.1ms | 657773 |
| simdjson (reflection) | 2(Loss) | true | 1917.01 | 327229 | 0.0668325 | 0.146245 | 6.12195e+07 | 2.68462 | 9.75775 | 0.833405 | 0.0026553 | 0.00647607 | 0.000158651 | 1280 | 8566.74ms | 657773 |
| Glaze | 3(Loss) | true | 1591.37 | 385152 | 0.0608142 | 0.144288 | 1.75559e+07 | 3.23184 | 11.2065 | 0.781848 | 0.000204472 | 0.00724789 | 0.000194504 | 320 | 5001.01ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2243.21 | 453268 | 0.218289 | 0.0325447 | 2.93695e+07 | 2.2644 | 11.7548 | 2.25339 | 0.00457324 | 0.023773 | 0.000524683 | 30 | 5862.08ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 2077.01 | 489538 | 0.0782502 | 0.0274827 | 4.69563e+07 | 2.45067 | 11.9703 | 2.08883 | 0.00578912 | 0.0576331 | 0.000572926 | 320 | 6328.25ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 1944.53 | 522891 | 0.122218 | 0.116553 | 6.53456e+07 | 2.61116 | 12.8688 | 1.84588 | 0.00187442 | 0.0647083 | 0.000487506 | 160 | 6779.1ms | 1066167 |
| simdjson (reflection) | 4(Loss) | true | 1921.82 | 529069 | 0.0894307 | 0.00442149 | 1.43277e+08 | 2.64822 | 13.9832 | 2.35147 | 0.00229483 | 0.058899 | 0.00062359 | 640 | 6876.74ms | 1066167 |
| Glaze | 5(Loss) | true | 1809.21 | 562001 | 0.167873 | 0.0229812 | 7.12073e+07 | 2.80469 | 14.5633 | 2.83925 | 0.00701729 | 0.0304237 | 0.000530452 | 80 | 7232.24ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2372.9 | 428494 | 0.180331 | 0.0512802 | 3.82129e+08 | 2.14675 | 11.0888 | 2.10333 | 0.00444555 | 0.0206523 | 0.000355152 | 640 | 5875.66ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 2200.09 | 462151 | 0.0945373 | 0.0710167 | 3.05417e+07 | 2.3088 | 11.3046 | 1.93884 | 0.00561896 | 0.0515232 | 0.000362766 | 160 | 6303.36ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 2171.63 | 468209 | 0.0992592 | 0.127196 | 6.47952e+06 | 2.36871 | 12.1404 | 1.6829 | 0.00149626 | 0.0321776 | 0.000245052 | 30 | 6453.41ms | 1066167 |
| simdjson (reflection) | 4(Loss) | true | 2047.96 | 496482 | 0.0757101 | 0.107249 | 4.52132e+07 | 2.4857 | 13.2931 | 2.19589 | 0.00203742 | 0.0469361 | 0.000494701 | 320 | 6736.87ms | 1066167 |
| Glaze | 5(Loss) | true | 1980.97 | 513272 | 0.115815 | 0.0377209 | 2.82691e+07 | 2.57586 | 13.8588 | 2.68169 | 0.00666186 | 0.00993649 | 1.07042e-05 | 80 | 6973.12ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3323.58 | 356107 | 0.111809 | 0.172045 | 1.26825e+07 | 1.53327 | 6.15882 | 0.649891 | 0.000873894 | 0.0133107 | 0.000188964 | 80 | 9303.72ms | 1241040 |
| Glaze | 2(Loss) | true | 2224.99 | 525476 | 0.0744512 | 0.380218 | 9.79554e+07 | 2.28868 | 7.25018 | 0.704481 | 0.000105238 | 0.0352589 | 0.000292933 | 640 | 6797.13ms | 1225970 |
| simdjson (reflection) | 3(Loss) | true | 360.487 | 3.28319e+06 | 0.395363 | 0.143379 | 1.34795e+10 | 14.0673 | 50.8761 | 6.63255 | 0.0109762 | 0.595804 | 0.0257492 | 80 | 5011.78ms | 1241040 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3357.55 | 352504 | 0.0921097 | 0.0359292 | 1.68678e+07 | 1.52712 | 6.12925 | 0.643966 | 0.000884258 | 0.0130451 | 0.000149346 | 160 | 9226.59ms | 1241040 |
| Glaze | 2(Loss) | true | 2345.76 | 498422 | 0.0470959 | 0.160865 | 3.52648e+07 | 2.18536 | 7.24822 | 0.704048 | 0.000102643 | 0.0140103 | 0.000245062 | 640 | 6438.43ms | 1225970 |
| simdjson (reflection) | 3(Loss) | true | 356.429 | 3.32057e+06 | 0.338186 | 0.16054 | 1.00885e+10 | 14.2096 | 50.8754 | 6.63239 | 0.010968 | 0.596444 | 0.0402569 | 80 | 5018.7ms | 1241040 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3896.21 | 159241 | 0.0625502 | 0.0637533 | 2.53983e+07 | 1.30096 | 6.91017 | 1.27797 | 0.00164845 | 0.00150709 | 4.91256e-05 | 2560 | 8514.52ms | 650573 |
| Glaze | 2(Loss) | true | 2855.57 | 217272 | 0.0450889 | 0.183434 | 1.22845e+07 | 1.78574 | 8.04512 | 1.34305 | 0.00297064 | 0.00808155 | 0.000111611 | 1280 | 5750.97ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2629.13 | 235985 | 0.181571 | 0.0419456 | 2.93754e+07 | 1.9401 | 10.0242 | 1.52866 | 0.00343231 | 0.0147425 | 0.000139627 | 160 | 6283.49ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 2389.74 | 259625 | 0.157375 | 0.129887 | 2.67107e+07 | 2.11133 | 11.2858 | 1.41511 | 0.000577289 | 0.0275392 | 0.00017573 | 160 | 6771.75ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 2378.53 | 260848 | 0.135924 | 0.204116 | 4.02268e+07 | 2.12542 | 11.7516 | 1.81329 | 0.000483305 | 0.0176367 | 0.000111853 | 320 | 6889.17ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3932.6 | 157767 | 0.070229 | 0.194716 | 3.14272e+07 | 1.29723 | 6.90832 | 1.27755 | 0.0016352 | 0.00118705 | 4.59571e-05 | 2560 | 8480.65ms | 650573 |
| Glaze | 2(Loss) | true | 3001.45 | 206712 | 0.0495131 | 0.0787723 | 1.34085e+07 | 1.70001 | 8.02575 | 1.33859 | 0.00290665 | 5.49852e-05 | 2.71191e-05 | 1280 | 5474ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2632.16 | 235713 | 0.181563 | 0.0885949 | 1.1722e+08 | 1.93727 | 10.0224 | 1.52824 | 0.00340474 | 0.0137938 | 0.00010943 | 640 | 6221.23ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 2545.35 | 243752 | 0.0319525 | 0.140067 | 7.76458e+06 | 1.99996 | 11.2653 | 1.41062 | 0.000444956 | 0.00829899 | 8.0542e-06 | 1280 | 6467.13ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 2416.9 | 256707 | 0.0396349 | 0.0848639 | 1.32507e+07 | 2.11457 | 11.7498 | 1.81287 | 0.000433554 | 0.0187506 | 0.000114692 | 1280 | 6754.94ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5010.83 | 202916 | 0.0736067 | 0.258583 | 7.13866e+06 | 1.01787 | 5.36252 | 0.985543 | 0.00105033 | 0.00626235 | 5.96002e-05 | 320 | 5383.56ms | 1066167 |
| Glaze | 2(Loss) | true | 4159.94 | 244421 | 0.179234 | 0.0603652 | 1.22828e+08 | 1.21822 | 6.55107 | 1.25551 | 0.00182177 | 0.00981362 | 0.000130312 | 640 | 6418.5ms | 1066167 |
| Jsonifier (two-stage) | 3(Loss) | true | 3996.83 | 254396 | 0.145114 | 0.185249 | 4.36104e+07 | 1.2699 | 6.64066 | 0.950153 | 0.00165657 | 0.0250109 | 0.000216822 | 320 | 6707.16ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 3704.71 | 274455 | 0.0670248 | 0.0517474 | 4.33136e+07 | 1.36913 | 7.40973 | 0.873609 | 0.000311083 | 0.0329018 | 0.000198339 | 1280 | 7210.55ms | 1066167 |
| simdjson (reflection) | 5(Loss) | true | 3651.63 | 278444 | 0.165602 | 0.00734884 | 1.36078e+08 | 1.38829 | 7.694 | 1.11658 | 0.000273719 | 0.026795 | 0.000216825 | 640 | 7309.48ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5016.99 | 202667 | 0.0753753 | 0.128091 | 7.46747e+06 | 1.01675 | 5.36138 | 0.985287 | 0.00104403 | 0.0060099 | 8.4608e-05 | 320 | 5380.78ms | 1066167 |
| Glaze | 2(Loss) | true | 4384.55 | 231900 | 0.0314049 | 0.33562 | 6.78897e+06 | 1.16095 | 6.53901 | 1.25279 | 0.00177067 | 0.00111279 | 4.06392e-06 | 1280 | 6097.77ms | 1066167 |
| Jsonifier (two-stage) | 3(Loss) | true | 3988.73 | 254912 | 0.106838 | 0.0852208 | 2.37345e+07 | 1.27051 | 6.63953 | 0.949898 | 0.00163806 | 0.0242556 | 0.000192149 | 320 | 6684.29ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 3917.98 | 259516 | 0.0881846 | 0.0261826 | 1.67595e+07 | 1.30599 | 7.39726 | 0.870869 | 0.000278164 | 0.0140466 | 0.000118438 | 320 | 6846.4ms | 1066167 |
| simdjson (reflection) | 5(Loss) | true | 3694.89 | 275185 | 0.0718515 | 0.113248 | 2.50208e+07 | 1.37716 | 7.69286 | 1.11632 | 0.00027328 | 0.0249215 | 0.000187493 | 640 | 7230.3ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1753.25 | 4.67161e+06 | 0.194757 | 0.747388 | 6.62233e+09 | 2.89667 | 9.6853 | 1.88129 | 0.020788 | 0.0955934 | 0.0154922 | 80 | 7001.7ms | 8588350 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1375.8 | 5.95324e+06 | 0.143822 | 0.0492487 | 5.86471e+09 | 3.71203 | 13.5083 | 2.70165 | 0.0284315 | 0.0927764 | 0.0173162 | 80 | 8958.23ms | 8588350 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 1371.53 | 5.97178e+06 | 0.220157 | 0.35176 | 1.38281e+10 | 3.69232 | 12.2164 | 2.1977 | 0.0248459 | 0.13518 | 0.0343557 | 80 | 8986.92ms | 8588350 |
| Jsonifier (two-stage) | 4(Loss) | true | 1353.92 | 6.04946e+06 | 0.172042 | 0.882919 | 8.66542e+09 | 3.76343 | 12.7729 | 2.14777 | 0.030681 | 0.121879 | 0.0285536 | 80 | 9145.31ms | 8588350 |
| simdjson (ondemand) | 5(Loss) | true | 1295.42 | 6.32263e+06 | 0.179033 | 0.595316 | 1.02506e+10 | 3.92803 | 11.9462 | 2.29681 | 0.0301076 | 0.133539 | 0.0374684 | 80 | 9537.12ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2643.54 | 3.0983e+06 | 0.162242 | 0.181003 | 2.02146e+09 | 1.92723 | 6.92905 | 1.24913 | 0.0133372 | 0.0506359 | 0.0073526 | 80 | 6572.1ms | 8588350 |
| Glaze | 2(Loss) | true | 1908.79 | 4.29094e+06 | 0.124669 | 0.0525404 | 2.28934e+09 | 2.68022 | 10.6351 | 2.04488 | 0.0193951 | 0.0469133 | 0.00759557 | 80 | 8415.09ms | 8588350 |
| Jsonifier (two-stage) | 3(Loss) | true | 1855.64 | 4.41382e+06 | 0.122257 | 0.119366 | 2.32953e+09 | 2.75197 | 10.016 | 1.51539 | 0.0231628 | 0.0769135 | 0.0155575 | 80 | 8642.59ms | 8588350 |
| simdjson (ondemand) | 4(Loss) | true | 1816.2 | 4.50969e+06 | 0.132471 | 0.420495 | 2.85514e+09 | 2.79095 | 9.0719 | 1.641 | 0.0203569 | 0.0856585 | 0.0222112 | 80 | 8819.9ms | 8588350 |
| simdjson (reflection) | 5(Loss) | true | 1748.24 | 4.685e+06 | 0.216908 | 0.0341735 | 8.2615e+09 | 2.89865 | 9.80415 | 1.63746 | 0.0201412 | 0.105539 | 0.026799 | 80 | 8900.06ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11413.8 | 717613 | 0.510546 | 0.0864138 | 2.14768e+09 | 0.445075 | 1.03879 | 0.157262 | 0.00630933 | 0.049842 | 0.00262555 | 160 | 9294.65ms | 8588566 |
| Glaze | 2(Loss) | true | 4227.35 | 1.93755e+06 | 0.617624 | 0.385449 | 4.29609e+09 | 1.20493 | 2.43206 | 0.350335 | 0.0117549 | 0.0958159 | 0.0214053 | 30 | 6109.05ms | 8588562 |
| simdjson (reflection) | 3(Loss) | true | 3144.09 | 2.6051e+06 | 0.435535 | 0.0867843 | 1.02988e+10 | 0.864559 | 1.3188 | 0.193885 | 0.0105373 | 0.0491007 | 0.00279841 | 80 | 8155.69ms | 8588566 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11615.4 | 705156 | 0.680667 | 0.169718 | 9.2151e+08 | 0.440541 | 1.03875 | 0.157254 | 0.00631874 | 0.0497293 | 0.00216066 | 40 | 9289.2ms | 8588566 |
| simdjson (reflection) | 2(Loss) | true | 8811.27 | 929570 | 0.306914 | 0.339086 | 2.60464e+09 | 0.578429 | 1.31851 | 0.19363 | 0.00990037 | 0.0649304 | 0.00215551 | 320 | 5971.07ms | 8588566 |
| Glaze | 3(Loss) | true | 6430.8 | 1.27367e+06 | 0.50703 | 0.0151312 | 1.66816e+09 | 0.783975 | 2.43091 | 0.350063 | 0.0117585 | 0.0473089 | 0.00289916 | 40 | 8060.27ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1910.54 | 5.18027e+06 | 0.301407 | 0.348613 | 9.75153e+09 | 2.67844 | 8.78249 | 1.7036 | 0.0172025 | 0.0820814 | 0.0153571 | 40 | 7842.56ms | 10377903 |
| simdjson (reflection) | 2(Loss) | true | 1606.87 | 6.15925e+06 | 0.40588 | 0.000480035 | 1.87487e+10 | 3.16811 | 10.3461 | 1.82914 | 0.0202159 | 0.117811 | 0.0341335 | 30 | 9267.2ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 1512.34 | 6.54424e+06 | 0.223421 | 0.219217 | 8.55119e+09 | 3.34132 | 10.1222 | 1.91109 | 0.0246673 | 0.116318 | 0.0348104 | 40 | 9810.64ms | 10377903 |
| Jsonifier (two-stage) | 4(Loss) | true | 1498.37 | 6.60528e+06 | 0.198033 | 0.0495817 | 1.36883e+10 | 3.39039 | 11.2519 | 1.84709 | 0.0252411 | 0.106404 | 0.0291976 | 80 | 9943.95ms | 10377903 |
| Glaze | 5(Loss) | true | 1456.57 | 6.79481e+06 | 0.181884 | 0.274465 | 1.22189e+10 | 3.5079 | 12.5885 | 2.52534 | 0.0251079 | 0.0808881 | 0.0184078 | 80 | 10215.4ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2710.15 | 3.65188e+06 | 0.220671 | 0.291394 | 2.59768e+09 | 1.8777 | 6.50155 | 1.1803 | 0.0110794 | 0.0446734 | 0.00993105 | 40 | 7422.31ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 2138.53 | 4.62801e+06 | 0.202358 | 0.0648669 | 2.63117e+09 | 2.37355 | 7.74361 | 1.36855 | 0.0164713 | 0.0764249 | 0.0213281 | 30 | 9034.9ms | 10377903 |
| simdjson (reflection) | 3(Loss) | true | 2040.03 | 4.85146e+06 | 0.215983 | 0.0827769 | 8.7836e+09 | 2.48777 | 8.34925 | 1.36539 | 0.0163242 | 0.0931059 | 0.0269791 | 80 | 9156.7ms | 10377903 |
| Jsonifier (two-stage) | 4(Loss) | true | 2020.03 | 4.8995e+06 | 0.227075 | 0.178785 | 4.95111e+09 | 2.52252 | 8.97042 | 1.32377 | 0.0190099 | 0.0691634 | 0.0170043 | 40 | 9462.84ms | 10377903 |
| Glaze | 5(Loss) | true | 1943.12 | 5.09343e+06 | 0.10311 | 0.163441 | 2.20654e+09 | 2.62322 | 10.2108 | 1.98214 | 0.0175776 | 0.0423404 | 0.00782479 | 80 | 9657.92ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5290 | 1.99722e+06 | 0.68368 | 0.809354 | 7.45794e+09 | 0.960424 | 2.1531 | 0.322952 | 0.0159731 | 0.0852909 | 0.00597875 | 40 | 6226.04ms | 11078530 |
| Glaze | 2(Loss) | true | 4016.39 | 2.63055e+06 | 0.460171 | 0.187745 | 5.86125e+09 | 1.27205 | 2.91774 | 0.425162 | 0.00895565 | 0.0833216 | 0.0247687 | 40 | 8239.39ms | 11078526 |
| simdjson (reflection) | 3(Loss) | true | 310.281 | 3.40508e+07 | 0.0839996 | 0.271084 | 2.45431e+10 | 11.7449 | 28.0153 | 6.5907 | 0.058967 | 0.30446 | 0.163305 | 30 | 10207.3ms | 11078530 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10249.5 | 1.03081e+06 | 0.448016 | 0.909203 | 3.41241e+09 | 0.498324 | 1.10659 | 0.184502 | 0.00623896 | 0.059323 | 0.00398539 | 160 | 6664.27ms | 11078530 |
| Glaze | 2(Loss) | true | 5845.06 | 1.80756e+06 | 0.23337 | 0.296502 | 2.84706e+09 | 0.866333 | 2.91682 | 0.424954 | 0.00894189 | 0.0404794 | 0.00424122 | 160 | 5636.04ms | 11078526 |
| simdjson (reflection) | 3(Loss) | true | 448.246 | 2.35703e+07 | 0.208302 | 0.480052 | 7.23166e+10 | 11.0443 | 28.0159 | 6.59009 | 0.0594102 | 0.367611 | 0.210968 | 30 | 7086.72ms | 11078530 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7001.75 | 1.16978e+06 | 0.119526 | 0.342856 | 6.25578e+08 | 0.728698 | 2.13297 | 0.404418 | 0.00533022 | 0.0239071 | 0.000380362 | 320 | 7477.96ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 5447.94 | 1.50341e+06 | 0.272278 | 0.18173 | 1.3405e+09 | 0.943368 | 3.19465 | 0.395285 | 0.0112511 | 0.0502459 | 0.00048862 | 80 | 9612.36ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 4901.67 | 1.67096e+06 | 0.145356 | 0.0863565 | 9.43882e+08 | 1.03663 | 3.36056 | 0.403063 | 0.0107316 | 0.0522761 | 0.000660734 | 160 | 5215.74ms | 8588350 |
| simdjson (reflection) | 4(Loss) | true | 4796.84 | 1.70747e+06 | 0.13598 | 0.300675 | 8.62534e+08 | 1.05622 | 3.4747 | 0.426973 | 0.0110045 | 0.0495677 | 0.000625311 | 160 | 5323.2ms | 8588350 |
| Glaze | 5(Loss) | true | 4015.15 | 2.0399e+06 | 0.189905 | 0.158121 | 1.20055e+09 | 1.26951 | 4.86643 | 0.752005 | 0.00820698 | 0.0242698 | 0.000655065 | 80 | 6373.78ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7740.81 | 1.05809e+06 | 0.189585 | 0.301191 | 6.43834e+08 | 0.659517 | 1.88553 | 0.35051 | 0.00510458 | 0.0192639 | 0.000290861 | 160 | 7300.04ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 5832.09 | 1.40438e+06 | 0.297854 | 0.0665575 | 5.24928e+08 | 0.874764 | 2.94756 | 0.341466 | 0.0110655 | 0.0456917 | 0.000488188 | 30 | 9435.32ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 5395.25 | 1.51809e+06 | 0.312781 | 0.405332 | 6.76392e+08 | 0.942882 | 3.09885 | 0.346033 | 0.0101711 | 0.0456807 | 0.000469143 | 30 | 5001.65ms | 8588350 |
| simdjson (reflection) | 4(Loss) | true | 5134.59 | 1.59516e+06 | 0.169585 | 0.0782996 | 5.85424e+08 | 0.987201 | 3.24507 | 0.373599 | 0.0104462 | 0.0459094 | 0.000602416 | 80 | 5228.72ms | 8588350 |
| Glaze | 5(Loss) | true | 4253.13 | 1.92576e+06 | 0.150858 | 0.0049668 | 1.35038e+09 | 1.19694 | 4.61213 | 0.697175 | 0.0079972 | 0.01907 | 0.000607068 | 160 | 6271.14ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7420.37 | 1.33378e+06 | 0.117995 | 0.195597 | 7.92585e+08 | 0.687136 | 2.10935 | 0.392686 | 0.0044716 | 0.0227208 | 0.000421505 | 320 | 8482.09ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 6038.37 | 1.63904e+06 | 0.186797 | 0.0943107 | 7.49908e+08 | 0.841932 | 2.98951 | 0.337205 | 0.00878642 | 0.0471071 | 0.000516486 | 80 | 5114.94ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 5536.39 | 1.78765e+06 | 0.230832 | 0.0066011 | 1.36222e+09 | 0.910019 | 3.01668 | 0.343914 | 0.00841229 | 0.048829 | 0.00076081 | 80 | 5565.88ms | 10377903 |
| simdjson (reflection) | 4(Loss) | true | 5449.94 | 1.81601e+06 | 0.220367 | 0.00769604 | 1.28121e+09 | 0.93288 | 3.11146 | 0.363746 | 0.00870968 | 0.0465663 | 0.000819986 | 80 | 5673.3ms | 10377903 |
| Glaze | 5(Loss) | true | 4280.7 | 2.31204e+06 | 0.162987 | 0.251458 | 1.13603e+09 | 1.18498 | 4.78375 | 0.790696 | 0.0073962 | 0.0231507 | 0.000698649 | 80 | 7179.21ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8131.52 | 1.21713e+06 | 0.115357 | 0.0420907 | 6.3083e+08 | 0.627309 | 1.90489 | 0.348155 | 0.00429315 | 0.0188335 | 0.000371823 | 320 | 8295.85ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 6496.68 | 1.52342e+06 | 0.264831 | 0.273373 | 6.51079e+08 | 0.786995 | 2.78449 | 0.292551 | 0.00860559 | 0.0432565 | 0.000499925 | 40 | 5023.01ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 6066.41 | 1.63147e+06 | 0.167655 | 0.218131 | 1.19705e+09 | 0.834842 | 2.80044 | 0.296773 | 0.00796428 | 0.0432588 | 0.00067741 | 160 | 5326.31ms | 10377903 |
| simdjson (reflection) | 4(Loss) | true | 5815.22 | 1.70194e+06 | 0.227804 | 0.166939 | 1.20254e+09 | 0.872475 | 2.92127 | 0.319574 | 0.00829117 | 0.0434997 | 0.000614569 | 80 | 5566.57ms | 10377903 |
| Glaze | 5(Loss) | true | 4525.32 | 2.18706e+06 | 0.133359 | 0.0270156 | 1.36109e+09 | 1.12526 | 4.573 | 0.745319 | 0.00716925 | 0.0187585 | 0.000700596 | 160 | 7059.08ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2148.63 | 207238 | 0.0483786 | 0.156409 | 1.28663e+07 | 2.37697 | 7.00376 | 1.28298 | 0.0108258 | 0.0176965 | 0.000322527 | 1280 | 5500.4ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 1744.33 | 255271 | 0.0602824 | 0.132538 | 3.03106e+07 | 2.9277 | 9.4873 | 1.48587 | 0.01432 | 0.0371014 | 0.000533778 | 1280 | 6712.99ms | 466906 |
| Glaze | 3(Loss) | true | 1736.71 | 256390 | 0.0991081 | 0.356856 | 4.13239e+07 | 2.92671 | 10.3122 | 1.90423 | 0.0131569 | 0.0178774 | 0.000486383 | 640 | 6754.98ms | 466906 |
| simdjson (reflection) | 4(Loss) | true | 1663.8 | 267626 | 0.122421 | 0.0197557 | 6.86986e+07 | 3.05333 | 9.97786 | 1.51042 | 0.0134828 | 0.0320836 | 0.000503276 | 640 | 7048.19ms | 466906 |
| simdjson (ondemand) | 5(Loss) | true | 1471.09 | 302684 | 0.130531 | 0.188193 | 9.99043e+07 | 3.473 | 10.3752 | 1.95225 | 0.0131748 | 0.0512595 | 0.000563483 | 640 | 7957.61ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2836.4 | 156987 | 0.0703482 | 0.0249795 | 3.12227e+07 | 1.80425 | 5.56364 | 0.957004 | 0.00789584 | 0.00178771 | 8.72474e-05 | 2560 | 9838.58ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 2209.65 | 201514 | 0.0579412 | 0.516544 | 1.745e+07 | 2.30649 | 8.0492 | 1.16068 | 0.0107425 | 0.00628462 | 0.000164059 | 1280 | 6074.22ms | 466906 |
| Glaze | 3(Loss) | true | 2170.98 | 205104 | 0.206403 | 0.0216004 | 2.86748e+07 | 2.3362 | 8.86925 | 1.57697 | 0.0102482 | 0.00110436 | 6.49221e-05 | 160 | 6208.96ms | 466906 |
| simdjson (reflection) | 4(Loss) | true | 1928.83 | 230853 | 0.179089 | 0.340721 | 5.46963e+07 | 2.62355 | 8.92169 | 1.26373 | 0.00955926 | 0.0239546 | 0.000267104 | 320 | 6823.37ms | 466906 |
| simdjson (ondemand) | 5(Loss) | true | 1814.46 | 245404 | 0.147027 | 0.0934715 | 4.16589e+07 | 2.80637 | 8.91042 | 1.6194 | 0.00920659 | 0.0170527 | 0.000160471 | 320 | 7205.14ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20030.1 | 22661.2 | 0.108183 | 0.0940978 | 96161.5 | 0.257275 | 1.01976 | 0.137694 | 0.00027483 | 0.00154105 | 9.32338e-06 | 160 | 3038.55ms | 475954 |
| simdjson (reflection) | 2(Loss) | true | 13878.2 | 32706.5 | 0.0624512 | 0.0683767 | 534022 | 0.36848 | 1.13918 | 0.169184 | 0.000267517 | 0.00247621 | 2.15209e-05 | 1280 | 4018.24ms | 475954 |
| Glaze | 3(Loss) | true | 7675.31 | 59138.3 | 0.124245 | 0.0358142 | 1.38208e+07 | 0.665949 | 2.22677 | 0.325708 | 0.000274103 | 0.0191611 | 9.15562e-05 | 2560 | 6728.34ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19854.9 | 22861.2 | 0.0555962 | 0.0345034 | 206774 | 0.256491 | 1.01848 | 0.137394 | 0.000274209 | 0.00116386 | 1.05922e-05 | 1280 | 3037.99ms | 475954 |
| simdjson (reflection) | 2(Loss) | true | 13837.1 | 32803.5 | 0.0815812 | 0.0520253 | 229177 | 0.367842 | 1.13793 | 0.16889 | 0.000271744 | 0.00151674 | 3.09576e-05 | 320 | 4016.76ms | 475954 |
| Glaze | 3(Loss) | true | 9069.2 | 50049.1 | 0.161364 | 0.232326 | 1.66972e+07 | 0.560929 | 2.21273 | 0.322525 | 0.000266979 | 0.000991925 | 2.56598e-05 | 2560 | 5766.62ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2536.78 | 237410 | 0.0568691 | 0.0185095 | 1.16663e+07 | 2.02159 | 5.84369 | 1.05715 | 0.00827377 | 0.024252 | 0.000404264 | 640 | 6276.47ms | 631514 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 2173.78 | 277056 | 0.570325 | 0.0209448 | 9.98709e+07 | 2.35313 | 7.74095 | 1.13234 | 0.00972148 | 0.0358511 | 0.000405494 | 40 | 7304.6ms | 631514 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2166.29 | 278013 | 0.0940747 | 0.0311548 | 2.18891e+07 | 2.35249 | 7.68935 | 1.14709 | 0.0105674 | 0.0387554 | 0.000576254 | 320 | 7298.67ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 1928.02 | 312372 | 0.0902382 | 0.104683 | 1.01703e+08 | 2.63833 | 8.0346 | 1.45889 | 0.00929605 | 0.0512772 | 0.000521277 | 1280 | 8204.79ms | 631514 |
| Glaze | 5(Loss) | true | 1883.67 | 319727 | 0.111397 | 0.0430495 | 2.02968e+07 | 2.70666 | 9.23206 | 1.71966 | 0.0112605 | 0.0220085 | 0.000385057 | 160 | 8337.65ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3220.25 | 187022 | 0.0453009 | 0.164672 | 9.18778e+06 | 1.58734 | 4.78218 | 0.817307 | 0.00623316 | 0.00426497 | 0.000129515 | 1280 | 5698.16ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 2710.04 | 222232 | 0.049077 | 0.415097 | 1.52258e+07 | 1.88829 | 6.62964 | 0.907712 | 0.00818396 | 0.0103019 | 0.000173538 | 1280 | 6649.85ms | 631514 |
| simdjson (reflection) | 3(Loss) | true | 2532.63 | 237800 | 0.097129 | 0.394308 | 6.82859e+07 | 2.00959 | 6.96233 | 0.950648 | 0.00682284 | 0.0224516 | 0.000249277 | 1280 | 7025.78ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 2362.43 | 254931 | 0.114166 | 0.0580077 | 5.42124e+07 | 2.14643 | 6.95361 | 1.21342 | 0.00667216 | 0.0158345 | 0.000182884 | 640 | 7460.24ms | 631514 |
| Glaze | 5(Loss) | true | 2267.3 | 265628 | 0.158102 | 0.0902139 | 7.05479e+06 | 2.26429 | 8.17028 | 1.47962 | 0.00914707 | 0.00361413 | 4.29127e-05 | 40 | 7748.09ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10925 | 62533.4 | 0.124388 | 0.243321 | 1.9361e+06 | 0.466124 | 1.91553 | 0.281054 | 0.00044307 | 0.00735375 | 3.41612e-05 | 320 | 7026.29ms | 716365 |
| Glaze | 2(Loss) | true | 5156.18 | 132497 | 0.129844 | 0.262852 | 7.57697e+07 | 0.981966 | 2.70776 | 0.438354 | 0.00036067 | 0.0507487 | 0.000115703 | 2560 | 7172.07ms | 716365 |
| simdjson (reflection) | 3(Loss) | true | 542.439 | 1.25946e+06 | 0.337894 | 0.111799 | 2.89767e+09 | 9.35828 | 29.6763 | 6.74967 | 0.0672659 | 0.305867 | 0.00140246 | 160 | 7960.7ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10919.7 | 62564 | 0.0688328 | 0.00225014 | 2.37383e+06 | 0.466565 | 1.91468 | 0.280853 | 0.000438429 | 0.00701859 | 3.30804e-05 | 1280 | 7023.96ms | 716365 |
| Glaze | 2(Loss) | true | 6600.76 | 103500 | 0.279879 | 0.0610669 | 2.68517e+07 | 0.770071 | 2.69723 | 0.435874 | 0.000352849 | 0.00654203 | 5.50784e-05 | 320 | 5641.33ms | 716365 |
| simdjson (reflection) | 3(Loss) | true | 545.673 | 1.25199e+06 | 0.448801 | 0.115946 | 2.52581e+09 | 9.30869 | 29.6763 | 6.75015 | 0.0672683 | 0.30554 | 0.00162611 | 80 | 7975.78ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12146.2 | 36659.8 | 0.0440994 | 0.0511847 | 669093 | 0.421101 | 1.73943 | 0.296227 | 0.000371873 | 5.22556e-06 | 3.78238e-06 | 2560 | 4392.38ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 9134.94 | 48744.3 | 0.110374 | 0.159888 | 1.41542e+07 | 0.556131 | 2.86119 | 0.231856 | 0.000366973 | 8.96604e-06 | 6.33812e-06 | 4890 | 5620.42ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 7152.35 | 62255.9 | 0.0237715 | 0.051845 | 1.07098e+06 | 0.711991 | 3.54072 | 0.371705 | 0.000900222 | 9.73559e-06 | 4.29666e-06 | 4890 | 6969.41ms | 466906 |
| simdjson (reflection) | 4(Loss) | true | 7123.01 | 62512.4 | 0.0433124 | 0.000604884 | 938356 | 0.712061 | 3.5278 | 0.371677 | 0.000963751 | 2.07131e-05 | 1.59745e-05 | 1280 | 6969.54ms | 466906 |
| Glaze | 5(Loss) | true | 3345.56 | 133095 | 0.0662146 | 0.0411403 | 9.94122e+06 | 1.52675 | 6.52095 | 1.0714 | 0.00168744 | 6.50057e-06 | 4.74199e-06 | 1280 | 7225.45ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12463 | 35727.9 | 0.101999 | 0.0144472 | 849937 | 0.409836 | 1.70654 | 0.28848 | 0.000362466 | 4.59809e-06 | 3.33646e-06 | 640 | 4442.71ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 9402.09 | 47359.3 | 0.1714 | 0.058947 | 197676 | 0.547565 | 2.82856 | 0.224193 | 0.000386016 | 8.42425e-06 | 6.71084e-06 | 30 | 5661.06ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 7265.65 | 61285.1 | 0.0376708 | 0.139495 | 682227 | 0.70009 | 3.50797 | 0.364385 | 0.000932682 | 5.59702e-06 | 3.80664e-06 | 1280 | 6984.75ms | 466906 |
| simdjson (reflection) | 4(Loss) | true | 7213.12 | 61731.5 | 0.0263717 | 0.0464208 | 678470 | 0.706326 | 3.51296 | 0.368028 | 0.000993002 | 6.67961e-06 | 5.22305e-06 | 2560 | 7030ms | 466906 |
| Glaze | 5(Loss) | true | 3376.77 | 131864 | 0.122669 | 0.0119024 | 8.37291e+06 | 1.50839 | 6.47728 | 1.06143 | 0.00163687 | 3.0587e-06 | 1.58624e-06 | 320 | 7176.27ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13118 | 45911 | 0.141622 | 0.0375518 | 1.35283e+06 | 0.387009 | 1.61516 | 0.260251 | 0.000616173 | 4.10719e-06 | 3.14225e-06 | 320 | 5317.06ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 10144.8 | 59366.4 | 0.123849 | 0.59256 | 1.72989e+06 | 0.49767 | 2.55395 | 0.184401 | 0.000205493 | 1.0362e-05 | 1.37071e-06 | 320 | 6632.55ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 8466.39 | 71135.3 | 0.0340752 | 0.0672353 | 1.50413e+06 | 0.600597 | 2.98484 | 0.291294 | 0.000705957 | 1.35055e-05 | 4.81977e-06 | 2560 | 7846.76ms | 631514 |
| simdjson (reflection) | 4(Loss) | true | 8448.53 | 71285.7 | 0.0282989 | 0.0969839 | 1.0418e+06 | 0.600495 | 2.97513 | 0.291235 | 0.000741872 | 1.38618e-05 | 4.1641e-06 | 2560 | 7869.23ms | 631514 |
| Glaze | 5(Loss) | true | 3825.61 | 157428 | 0.0850113 | 0.0170889 | 4.58518e+07 | 1.33511 | 5.95971 | 1.01517 | 0.00158444 | 1.12416e-05 | 6.70079e-06 | 2560 | 8455.73ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13434.5 | 44829.3 | 0.098389 | 0.0257264 | 2.49015e+06 | 0.379741 | 1.59096 | 0.254563 | 0.000614529 | 1.4562e-05 | 8.99005e-06 | 1280 | 5348.23ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 10377.4 | 58035.5 | 0.0492899 | 0.13574 | 1.0474e+06 | 0.489022 | 2.52975 | 0.178713 | 0.000185577 | 9.16696e-06 | 2.93565e-06 | 1280 | 6684.76ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 8561.05 | 70348.7 | 0.0342177 | 0.129124 | 370846 | 0.592 | 2.9593 | 0.285591 | 0.000694561 | 6.80409e-06 | 5.42347e-06 | 640 | 7844.38ms | 631514 |
| simdjson (reflection) | 4(Loss) | true | 8538.58 | 70533.8 | 0.0206936 | 0.154042 | 1.04178e+06 | 0.595556 | 2.96301 | 0.288284 | 0.000734988 | 9.66516e-06 | 4.43023e-06 | 4890 | 7965.59ms | 631514 |
| Glaze | 5(Loss) | true | 3869.7 | 155634 | 0.0471745 | 0.0155346 | 1.37996e+07 | 1.32142 | 5.92742 | 1.0078 | 0.00157532 | 1.4643e-05 | 8.81315e-06 | 2560 | 8395.83ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1273.23 | 399197 | 0.203428 | 0.253287 | 2.63788e+07 | 3.99486 | 11.3993 | 2.2034 | 0.0392811 | 0.0399998 | 0.000812586 | 40 | 5143.34ms | 532959 |
| Glaze | 2(Loss) | true | 998.684 | 508939 | 0.114118 | 0.0132697 | 5.39714e+07 | 5.12649 | 15.68 | 3.17232 | 0.0544103 | 0.0295349 | 0.000883464 | 160 | 6582.74ms | 532959 |
| simdjson (reflection) | 3(Loss) | true | 972.726 | 522521 | 0.112259 | 0.0029294 | 5.50517e+07 | 5.26017 | 15.0307 | 2.72231 | 0.0476442 | 0.0610962 | 0.00107906 | 160 | 6761.23ms | 532959 |
| Jsonifier (two-stage) | 4(Loss) | true | 922.769 | 550809 | 0.120497 | 0.0576372 | 7.04814e+07 | 5.51655 | 16.2467 | 2.74829 | 0.0595822 | 0.073483 | 0.00108453 | 160 | 7108.02ms | 532959 |
| simdjson (ondemand) | 5(Loss) | true | 886.773 | 573167 | 0.0855926 | 0.026792 | 7.70167e+07 | 5.74683 | 14.9211 | 3.00217 | 0.0528764 | 0.0834928 | 0.00125064 | 320 | 7382.79ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1898.96 | 267657 | 0.0509783 | 0.18347 | 1.19154e+07 | 2.67115 | 8.4196 | 1.50877 | 0.026143 | 0.0213673 | 0.000309223 | 640 | 9905.21ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 1389.7 | 365739 | 0.130687 | 0.00686063 | 3.65532e+07 | 3.66099 | 11.8469 | 1.97636 | 0.0274387 | 0.0275228 | 0.000373985 | 160 | 6061.98ms | 532959 |
| Glaze | 3(Loss) | true | 1348.23 | 376989 | 0.0891986 | 0.113712 | 3.61846e+07 | 3.80184 | 12.6856 | 2.47481 | 0.0407612 | 0.0156006 | 0.000356741 | 320 | 6356.94ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 1240.5 | 409729 | 0.0962858 | 0.291653 | 4.98044e+07 | 4.11302 | 11.7648 | 2.26064 | 0.0326778 | 0.0416394 | 0.000481967 | 320 | 6712.57ms | 532959 |
| Jsonifier (two-stage) | 5(Loss) | true | 1216.33 | 417870 | 0.150666 | 0.0243408 | 3.17104e+07 | 4.1827 | 13.2692 | 2.05411 | 0.0462318 | 0.0470241 | 0.00083353 | 80 | 6876.73ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15973.6 | 33776.9 | 0.135699 | 0.511914 | 5.37817e+06 | 0.318395 | 1.28131 | 0.19488 | 6.78692e-05 | 0.0171957 | 4.64284e-05 | 2560 | 4156.49ms | 565748 |
| simdjson (reflection) | 2(Loss) | true | 10147.9 | 53167.7 | 0.380817 | 0.0803911 | 2.62368e+07 | 0.501958 | 1.59358 | 0.241496 | 0.00425763 | 0.0162324 | 6.91673e-05 | 640 | 6125.97ms | 565748 |
| Glaze | 3(Loss) | true | 3446.75 | 156536 | 0.185357 | 0.0790728 | 5.38795e+07 | 1.47078 | 3.83445 | 0.576174 | 0.0187054 | 0.0910632 | 0.000386027 | 640 | 8431.39ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16035.8 | 33645.8 | 0.299544 | 0.743941 | 6.50074e+06 | 0.317677 | 1.28023 | 0.194638 | 8.47771e-05 | 0.0166232 | 3.7362e-05 | 640 | 4134.85ms | 565748 |
| simdjson (reflection) | 2(Loss) | true | 10028.4 | 53800.9 | 0.269844 | 0.542589 | 2.69782e+07 | 0.505544 | 1.59251 | 0.241252 | 0.00423687 | 0.0177183 | 8.74865e-05 | 1280 | 6148.86ms | 565748 |
| Glaze | 3(Loss) | true | 4332.52 | 124533 | 0.0771894 | 0.13118 | 1.18275e+07 | 1.17569 | 3.82045 | 0.572849 | 0.0184593 | 0.0245205 | 0.000127235 | 1280 | 6833.87ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1474.69 | 455782 | 0.0637511 | 0.165294 | 5.40343e+07 | 3.45924 | 9.6854 | 1.87629 | 0.0298182 | 0.0391564 | 0.000903474 | 640 | 5916.49ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 1254.36 | 535841 | 0.13223 | 0.103269 | 4.01627e+07 | 4.05301 | 11.7142 | 2.07439 | 0.0351851 | 0.0625845 | 0.000949829 | 80 | 6896.27ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 1163.15 | 577857 | 0.136109 | 0.095621 | 4.94884e+07 | 4.41387 | 11.6318 | 2.28647 | 0.0391937 | 0.078441 | 0.000962581 | 80 | 7487.28ms | 704785 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 1129.86 | 594883 | 0.0597468 | 0.0149332 | 8.08485e+07 | 4.51506 | 13.7794 | 2.7176 | 0.0426182 | 0.0326437 | 0.000978561 | 640 | 7663.66ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 4(Tie) | true | 1127.47 | 596145 | 0.131603 | 0.127372 | 9.84824e+07 | 4.5253 | 13.2961 | 2.20402 | 0.044519 | 0.0706083 | 0.00138027 | 160 | 7685.72ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2077.96 | 323459 | 0.0530314 | 0.123542 | 1.88315e+07 | 2.45336 | 7.43315 | 1.35148 | 0.0199165 | 0.0224539 | 0.000409575 | 640 | 5670.42ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 1774.42 | 378792 | 0.246193 | 0.0501538 | 3.47866e+07 | 2.85247 | 9.31095 | 1.51166 | 0.0205083 | 0.0304708 | 0.000491746 | 40 | 6195.91ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 1603.19 | 419250 | 0.096658 | 0.00514636 | 5.25498e+07 | 3.18939 | 9.24719 | 1.72611 | 0.0243589 | 0.043761 | 0.00059931 | 320 | 6863.51ms | 704785 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 1454.37 | 462150 | 0.19392 | 0.0216243 | 3.21269e+07 | 3.5057 | 11.5136 | 2.19027 | 0.0324179 | 0.019186 | 0.000612846 | 40 | 7440.89ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 4(Tie) | true | 1453.66 | 462376 | 0.133702 | 0.0370642 | 3.05744e+07 | 3.50249 | 11.0424 | 1.67896 | 0.0344538 | 0.0476993 | 0.000698458 | 80 | 7442.16ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4571.97 | 172014 | 0.198733 | 0.16851 | 1.49582e+08 | 1.107 | 2.6837 | 0.395571 | 0.0188045 | 0.028328 | 0.000191571 | 1280 | 9218.21ms | 824646 |
| Glaze | 2(Loss) | true | 3682.74 | 213548 | 0.150941 | 0.315031 | 1.32989e+08 | 1.37278 | 3.99246 | 0.642945 | 0.0126839 | 0.073217 | 0.000361578 | 1280 | 5638.29ms | 824646 |
| simdjson (reflection) | 3(Loss) | true | 487.246 | 1.61406e+06 | 0.239056 | 0.142221 | 2.38209e+09 | 10.44 | 31.5349 | 6.95714 | 0.092992 | 0.341249 | 0.00215864 | 160 | 5011.99ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4588.66 | 171389 | 0.293323 | 0.0107948 | 8.08735e+07 | 1.11264 | 2.68296 | 0.395397 | 0.0189026 | 0.028187 | 0.000223225 | 320 | 9197.41ms | 824646 |
| Glaze | 2(Loss) | true | 4406.26 | 178483 | 0.103541 | 0.388661 | 8.74294e+07 | 1.15608 | 3.98298 | 0.640749 | 0.0125912 | 0.028594 | 0.000275107 | 2560 | 9523.57ms | 824646 |
| simdjson (reflection) | 3(Loss) | true | 490.098 | 1.60467e+06 | 0.243442 | 0.290878 | 2.44164e+09 | 10.3529 | 31.5334 | 6.9559 | 0.0926378 | 0.341354 | 0.0027604 | 160 | 10165.4ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3607.96 | 140874 | 0.0315185 | 0.151345 | 5.04703e+06 | 1.42422 | 3.59537 | 0.668668 | 0.00881433 | 5.81519e-05 | 2.49455e-05 | 2560 | 7581.08ms | 532959 |
| Jsonifier (two-stage) | 2(Loss) | true | 3599.12 | 141220 | 0.0510086 | 0.156034 | 1.32838e+07 | 1.41314 | 4.71436 | 0.682202 | 0.0136245 | 0.000643832 | 8.65305e-05 | 2560 | 7583.28ms | 532959 |
| simdjson (reflection) | 3(Loss) | true | 3369.91 | 150826 | 0.0573564 | 0.126807 | 9.57913e+06 | 1.50875 | 4.76573 | 0.657326 | 0.0131191 | 0.00101533 | 7.50263e-05 | 1280 | 8079.68ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 3278.09 | 155050 | 0.0731879 | 0.169028 | 3.29658e+07 | 1.55874 | 4.76822 | 0.668511 | 0.0146045 | 0.00104197 | 8.79223e-05 | 2560 | 8324.12ms | 532959 |
| Glaze | 5(Loss) | true | 2938.14 | 172990 | 0.0377535 | 0.301023 | 1.09194e+07 | 1.73225 | 6.60927 | 1.10191 | 0.0119173 | 5.16038e-05 | 2.52782e-05 | 2560 | 9212.55ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4402.47 | 115451 | 0.100427 | 0.00880592 | 8.60358e+06 | 1.15673 | 4.27916 | 0.586168 | 0.0106819 | 0.000350499 | 4.37651e-05 | 640 | 7028.43ms | 532959 |
| Jsonifier | 2(Loss) | true | 4272.34 | 118967 | 0.0574314 | 0.105928 | 2.98769e+06 | 1.19617 | 3.16017 | 0.572635 | 0.00656741 | 3.70016e-05 | 1.14836e-05 | 640 | 7164.24ms | 532959 |
| simdjson (reflection) | 3(Loss) | true | 4237.42 | 119948 | 0.0378296 | 0.219367 | 5.27093e+06 | 1.20456 | 4.33306 | 0.563537 | 0.0087496 | 0.000395067 | 3.02028e-05 | 2560 | 7233.17ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 4090.18 | 124266 | 0.223988 | 0.267258 | 6.19786e+06 | 1.25395 | 4.32376 | 0.572796 | 0.0103105 | 0.00058846 | 2.30083e-05 | 80 | 7488.36ms | 532959 |
| Glaze | 5(Loss) | true | 3390.08 | 149928 | 0.0467507 | 0.0936924 | 1.25772e+07 | 1.50614 | 6.17603 | 1.0065 | 0.00962425 | 3.42772e-05 | 1.20106e-05 | 2560 | 8790.45ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4404.96 | 152586 | 0.0352957 | 0.0508583 | 3.71265e+06 | 1.16706 | 3.23346 | 0.604929 | 0.00697258 | 0.000283225 | 3.4248e-05 | 1280 | 8198.19ms | 704785 |
| Jsonifier (two-stage) | 2(Loss) | true | 4261.15 | 157736 | 0.0552735 | 0.0568491 | 9.72979e+06 | 1.20391 | 4.08745 | 0.547952 | 0.0104822 | 0.0020759 | 5.94452e-05 | 1280 | 8486.02ms | 704785 |
| simdjson (reflection) | 3(Loss) | true | 4204.46 | 159863 | 0.0374514 | 0.192721 | 9.17635e+06 | 1.21415 | 3.94911 | 0.512265 | 0.00987056 | 0.00245132 | 6.64171e-05 | 2560 | 8556.8ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 4063.96 | 165389 | 0.12861 | 0.00277573 | 1.44782e+07 | 1.2567 | 3.95206 | 0.521009 | 0.0110634 | 0.00279524 | 7.54574e-05 | 320 | 8875.63ms | 704785 |
| Glaze | 5(Loss) | true | 3168.68 | 212118 | 0.0677748 | 0.297375 | 1.32273e+07 | 1.61222 | 6.13162 | 1.09271 | 0.0108154 | 0.000321091 | 5.28153e-05 | 640 | 5608.03ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5289.64 | 127066 | 0.0466097 | 0.133583 | 2.24489e+06 | 0.967493 | 2.90602 | 0.532696 | 0.00451725 | 0.000120453 | 1.41422e-05 | 640 | 7586.02ms | 704785 |
| Jsonifier (two-stage) | 2(Loss) | true | 5272.32 | 127484 | 0.065534 | 0.00415633 | 4.46708e+06 | 0.969104 | 3.76001 | 0.475717 | 0.00720401 | 0.00126066 | 4.17791e-05 | 640 | 7618.88ms | 704785 |
| simdjson (reflection) | 3(Loss) | true | 5139.47 | 130779 | 0.033178 | 0.145789 | 4.81966e+06 | 0.993771 | 3.62328 | 0.44166 | 0.0069894 | 0.00126888 | 4.52909e-05 | 2560 | 7812.54ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 4944.66 | 135932 | 0.0557651 | 0.0185807 | 7.35488e+06 | 1.03091 | 3.615 | 0.448386 | 0.00785748 | 0.00153328 | 6.39557e-05 | 1280 | 8066.46ms | 704785 |
| Glaze | 5(Loss) | true | 3561.66 | 188714 | 0.0834165 | 0.413997 | 1.58597e+07 | 1.44018 | 5.80439 | 1.02066 | 0.00925941 | 0.000180161 | 2.20258e-05 | 640 | 5390.85ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3284.94 | 764.114 | 0.299549 | 0.3064 | 6705.98 | 1.67331 | 6.42857 | 1.15046 | 0.00150729 | 0.00010389 | 8.37054e-05 | 1280 | 807.474ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2094.78 | 1198.25 | 0.180826 | 0.223742 | 375.582 | 2.54952 | 10.6109 | 1.6269 | 0.00104483 | 0.000147226 | 6.64894e-05 | 80 | 839.026ms | 2632 |
| Glaze | 3(Loss) | true | 1888.52 | 1329.12 | 0.0734683 | 0.0186285 | 4662.72 | 2.82721 | 10.8043 | 2.17971 | 0.000556467 | 3.24774e-05 | 1.29754e-05 | 4890 | 852.528ms | 2632 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 1768.06 | 1419.68 | 0.157159 | 0.0375446 | 12743.8 | 3.01115 | 9.76026 | 1.62614 | 0.0023672 | 4.14074e-05 | 1.14279e-05 | 2560 | 860.764ms | 2632 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 1764.21 | 1422.78 | 0.180434 | 0.284429 | 263.615 | 3.00768 | 10.7264 | 1.97302 | 0.00130129 | 0.000104483 | 5.69909e-05 | 40 | 892.29ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4012.69 | 625.533 | 0.305706 | 0.181508 | 109.706 | 1.37325 | 5.52964 | 0.909574 | 0.00162107 | 8.86525e-05 | 8.86525e-05 | 30 | 792.051ms | 2632 |
| Glaze | 2(Loss) | true | 2492.75 | 1006.95 | 0.247431 | 0.0347464 | 248.305 | 2.15375 | 9.02204 | 1.74468 | 0.00162424 | 1.8997e-05 | 1.8997e-05 | 40 | 822.88ms | 2632 |
| Jsonifier (two-stage) | 3(Loss) | true | 2406.04 | 1043.24 | 0.142394 | 0.00599132 | 176.538 | 2.23897 | 9.70479 | 1.38564 | 0.000778875 | 4.27432e-05 | 2.37462e-05 | 80 | 824.225ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1952.95 | 1285.27 | 0.10824 | 0.169424 | 309.657 | 2.72726 | 9.40578 | 1.64742 | 0.00355956 | 2.84954e-05 | 4.74924e-06 | 160 | 857.489ms | 2632 |
| simdjson (reflection) | 5(Loss) | true | 1850.14 | 1356.69 | 0.0384086 | 0.0176241 | 173.78 | 2.875 | 9.37956 | 1.49316 | 0.00289051 | 2.31525e-05 | 1.78097e-06 | 640 | 870.332ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11714.2 | 214.276 | 0.158899 | 0.886105 | 296.774 | 0.530834 | 1.6423 | 0.272077 | 0.000382017 | 3.96265e-05 | 2.47851e-05 | 2560 | 733.781ms | 2632 |
| simdjson (reflection) | 2(Loss) | true | 8624.65 | 291.034 | 0.116736 | 0.00536907 | 36.9361 | 0.684773 | 2.37158 | 0.358283 | 0.000379939 | 5.93655e-06 | 1.18731e-06 | 320 | 747.966ms | 2632 |
| Glaze | 3(Loss) | true | 4171.5 | 601.719 | 0.286642 | 0.649096 | 475.977 | 1.32871 | 4.1459 | 0.68579 | 0.000460676 | 2.13716e-05 | 0 | 160 | 778.457ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12950.3 | 193.823 | 0.887803 | 0.24848 | 1895.07 | 0.483131 | 1.51862 | 0.242022 | 0.000380533 | 6.53021e-06 | 5.93655e-07 | 640 | 731.532ms | 2632 |
| simdjson (reflection) | 2(Loss) | true | 9573.34 | 262.194 | 0.105891 | 0.00238368 | 12.3333 | 0.62845 | 2.24582 | 0.327888 | 0.000379939 | 9.49848e-06 | 0 | 160 | 740.878ms | 2632 |
| Glaze | 3(Loss) | true | 5173.84 | 485.147 | 0.349587 | 0.140002 | 14065.8 | 1.08327 | 3.63868 | 0.578268 | 0.000381649 | 1.83365e-05 | 7.38123e-06 | 4890 | 764.425ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3360.57 | 956.35 | 0.246324 | 0.0365841 | 221.977 | 1.60039 | 6.08516 | 1.13947 | 0.00158754 | 1.48368e-05 | 0 | 40 | 810.738ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 2424.43 | 1325.62 | 0.0756154 | 0.0426505 | 321.521 | 2.18663 | 9.19881 | 1.38368 | 0.000597181 | 9.273e-06 | 0 | 320 | 849.144ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 2237.49 | 1436.38 | 0.0681476 | 0.165183 | 153.307 | 2.37178 | 8.57003 | 1.53027 | 0.00140579 | 1.8546e-05 | 3.7092e-06 | 160 | 889.232ms | 3370 |
| simdjson (reflection) | 4(Loss) | true | 2186.62 | 1469.8 | 0.097327 | 0.19244 | 10006.7 | 2.42188 | 7.92819 | 1.28368 | 0.0018803 | 4.08998e-05 | 1.44424e-05 | 4890 | 869.954ms | 3370 |
| Glaze | 5(Loss) | true | 2112.17 | 1521.6 | 0.0435999 | 0.0240502 | 2152.21 | 2.5182 | 10.3056 | 2.07596 | 0.000573022 | 3.16154e-05 | 1.49278e-05 | 4890 | 869.026ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4022.35 | 799.006 | 0.165634 | 0.141382 | 280.233 | 1.37362 | 5.3819 | 0.951335 | 0.00145401 | 6.4911e-05 | 3.89466e-05 | 160 | 807.226ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 2735.82 | 1174.74 | 0.16185 | 0.0542379 | 2313.6 | 1.95294 | 8.4908 | 1.19407 | 0.00059579 | 2.96736e-05 | 9.73665e-06 | 640 | 842.655ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 2544.24 | 1263.2 | 0.0547079 | 0.0175305 | 1222.6 | 2.08411 | 7.49347 | 1.26825 | 0.00108239 | 3.72079e-05 | 1.79664e-05 | 2560 | 857.032ms | 3370 |
| Glaze | 4(Loss) | true | 2474.03 | 1299.05 | 0.0996244 | 0.00303717 | 4287.68 | 2.14584 | 8.92285 | 1.73531 | 0.00122925 | 2.58485e-05 | 1.14753e-05 | 2560 | 853.935ms | 3370 |
| simdjson (reflection) | 5(Loss) | true | 2390.66 | 1344.35 | 0.179905 | 0.294688 | 233.977 | 2.22802 | 7.43353 | 1.13976 | 0.00114243 | 9.64392e-05 | 5.19288e-05 | 40 | 869.705ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12848.4 | 270.403 | 0.101391 | 0.188732 | 24.0533 | 0.466981 | 1.52539 | 0.281362 | 0.000276215 | 1.88718e-05 | 8.57809e-07 | 320 | 741.83ms | 3643 |
| Glaze | 2(Loss) | true | 4149.98 | 846.131 | 0.382732 | 0.0790987 | 1677.98 | 1.30618 | 4.24606 | 0.709125 | 0.000274986 | 1.35796e-05 | 0 | 160 | 805.387ms | 3682 |
| simdjson (reflection) | 3(Loss) | true | 544.34 | 6382.48 | 0.109384 | 0.141215 | 62386.7 | 9.48367 | 34.5622 | 7.36838 | 0.0161916 | 0.000125455 | 5.21119e-05 | 1280 | 1364.5ms | 3643 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14879.9 | 233.484 | 0.0618329 | 0.369373 | 13.3393 | 0.414274 | 1.40351 | 0.252265 | 0.000274928 | 6.00467e-06 | 4.28905e-07 | 640 | 737.488ms | 3643 |
| Glaze | 2(Loss) | true | 4799.58 | 731.612 | 0.348706 | 0.136924 | 16661.7 | 1.14248 | 3.91852 | 0.636882 | 0.000275199 | 3.51159e-05 | 1.63379e-05 | 2560 | 792.71ms | 3682 |
| simdjson (reflection) | 3(Loss) | true | 543.762 | 6389.26 | 0.0497959 | 0.00877187 | 49499.1 | 9.51451 | 34.5657 | 7.36893 | 0.0166678 | 0.000154539 | 8.11709e-05 | 4890 | 1366.55ms | 3643 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4849.5 | 517.594 | 0.221349 | 0.53512 | 6418.61 | 1.15118 | 4.53495 | 0.75 | 0.000381959 | 1.82588e-05 | 4.97262e-06 | 4890 | 768.902ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 3353.81 | 748.423 | 0.123576 | 0.0764566 | 1094.89 | 1.62203 | 6.85904 | 0.996961 | 0.000762253 | 1.69192e-05 | 5.63972e-06 | 1280 | 792.854ms | 2632 |
| simdjson (reflection) | 3(Loss) | true | 2939.32 | 853.962 | 0.153947 | 0.170968 | 138.264 | 1.87396 | 6.22378 | 0.881459 | 0.00128229 | 5.69909e-05 | 0 | 80 | 806.638ms | 2632 |
| Glaze | 4(Loss) | true | 2894 | 867.337 | 0.0846001 | 0.491897 | 172.293 | 1.87745 | 7.99316 | 1.4943 | 0.000382314 | 1.06858e-05 | 4.74924e-06 | 320 | 800.914ms | 2632 |
| simdjson (ondemand) | 5(Loss) | true | 2683.49 | 935.375 | 0.154146 | 0.711196 | 166.313 | 2.04432 | 7.40008 | 1.22378 | 0.000389438 | 9.49848e-06 | 0 | 80 | 817.341ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5222.24 | 480.65 | 0.268444 | 0.0312175 | 66.5923 | 1.08335 | 4.27926 | 0.681231 | 0.000379939 | 0 | 0 | 40 | 768.348ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 3559.44 | 705.188 | 0.316584 | 0.00709082 | 1594.91 | 1.53639 | 6.6003 | 0.928191 | 0.000761066 | 1.06858e-05 | 0 | 320 | 793.265ms | 2632 |
| Glaze | 3(Loss) | true | 3414.26 | 735.173 | 0.157255 | 0.00198826 | 6535.75 | 1.60055 | 7.01368 | 1.24886 | 0.000383125 | 1.09553e-05 | 1.86473e-06 | 4890 | 788.125ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 3072.07 | 817.061 | 0.262907 | 0.00587746 | 22564.3 | 1.7601 | 6.34537 | 0.977204 | 0.000764307 | 4.83276e-05 | 2.55624e-05 | 4890 | 805.609ms | 2632 |
| simdjson (reflection) | 5(Loss) | true | 3024.39 | 829.944 | 0.355956 | 0.0271029 | 5585.61 | 1.79052 | 5.96201 | 0.81193 | 0.0011416 | 1.5435e-05 | 5.93655e-06 | 640 | 806.589ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4645.3 | 691.856 | 0.0535251 | 0.187773 | 175.532 | 1.18715 | 4.61721 | 0.809199 | 0.000643314 | 1.34458e-05 | 4.40467e-06 | 1280 | 785.267ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 3719.84 | 863.984 | 0.0636397 | 0.111164 | 96.7427 | 1.45467 | 6.26588 | 0.878042 | 0.000601818 | 8.3457e-06 | 0 | 320 | 801.727ms | 3370 |
| simdjson (reflection) | 3(Loss) | true | 3488.03 | 921.403 | 0.12398 | 0.125986 | 417.596 | 1.54227 | 5.16617 | 0.702077 | 0.00101632 | 1.57641e-05 | 6.4911e-06 | 320 | 808.314ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 3256.4 | 986.944 | 0.101312 | 0.083027 | 639.862 | 1.65395 | 6.08487 | 0.969436 | 0.000303227 | 3.94102e-05 | 2.04006e-05 | 640 | 815.493ms | 3370 |
| Glaze | 5(Loss) | true | 2874.06 | 1118.24 | 0.0695572 | 0.121138 | 193.599 | 1.86205 | 7.97448 | 1.53739 | 0.000297663 | 9.273e-06 | 1.8546e-06 | 320 | 829.067ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4939.86 | 650.602 | 0.0396169 | 0.0437287 | 85.0358 | 1.11387 | 4.41691 | 0.75549 | 0.000593935 | 2.08642e-05 | 3.7092e-06 | 1280 | 786.024ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 3919.15 | 820.046 | 0.0819884 | 0.0608109 | 2210.5 | 1.38063 | 6.0638 | 0.824333 | 0.000598326 | 1.44424e-05 | 4.12639e-06 | 4890 | 801.564ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 3770.77 | 852.315 | 0.246722 | 0.0103251 | 21623.4 | 1.43192 | 5.26113 | 0.776855 | 0.00059596 | 2.51224e-05 | 1.31074e-05 | 4890 | 807.571ms | 3370 |
| simdjson (reflection) | 4(Loss) | true | 3711.8 | 865.854 | 0.130673 | 0.0134759 | 6259.9 | 1.45993 | 4.96172 | 0.647775 | 0.000890754 | 1.80226e-05 | 6.00754e-06 | 4890 | 806.68ms | 3370 |
| Glaze | 5(Loss) | true | 3210.41 | 1001.08 | 0.173018 | 0.0276187 | 1920 | 1.67408 | 7.20356 | 1.3457 | 0.0012194 | 3.47737e-05 | 2.08642e-05 | 640 | 820.944ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1062.54 | 4445.52 | 0.0840048 | 0.0343159 | 557.846 | 4.8965 | 24.0123 | 4.67454 | 0.0067232 | 3.53321e-05 | 0 | 40 | 1160.16ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 933.904 | 5057.85 | 0.0595602 | 0.096608 | 23231.9 | 5.55119 | 26.3927 | 5.04422 | 0.00797828 | 7.04276e-05 | 3.02058e-05 | 2560 | 1231.3ms | 4953 |
| simdjson (reflection) | 3(Loss) | true | 856.539 | 5514.69 | 0.037707 | 0.21812 | 21144.3 | 6.04342 | 26.804 | 4.78135 | 0.00742914 | 6.56065e-05 | 2.5103e-05 | 4890 | 1276.17ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 823.539 | 5735.67 | 0.0657129 | 0.0235586 | 18183.6 | 6.29492 | 29.1169 | 5.11912 | 0.00643407 | 9.36932e-05 | 4.35342e-05 | 1280 | 1297.41ms | 4953 |
| Glaze | 5(Loss) | true | 789.497 | 5982.99 | 0.140282 | 0.023603 | 11271 | 6.57853 | 30.4335 | 5.59318 | 0.00991949 | 8.07591e-05 | 2.39754e-05 | 160 | 1313.08ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1328.04 | 3556.78 | 0.117596 | 0.146649 | 699.769 | 3.92881 | 19.9043 | 3.73996 | 0.00569352 | 5.04745e-05 | 1.00949e-05 | 40 | 1166.47ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 1128.99 | 4183.86 | 0.14907 | 0.0271305 | 190213 | 4.60125 | 22.2863 | 4.11044 | 0.00661445 | 4.33936e-05 | 1.13955e-05 | 4890 | 1228.31ms | 4953 |
| simdjson (reflection) | 3(Loss) | true | 999.306 | 4726.83 | 0.0359214 | 0.0616554 | 14097.9 | 5.20973 | 23.5712 | 4.04725 | 0.0066047 | 4.13292e-05 | 1.13542e-05 | 4890 | 1286.84ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 976.779 | 4835.84 | 0.0308038 | 0.0728361 | 10850.8 | 5.32228 | 25.6612 | 4.3406 | 0.00363982 | 5.85462e-05 | 2.01485e-05 | 4890 | 1303.89ms | 4953 |
| Glaze | 5(Loss) | true | 927.142 | 5094.74 | 0.0405024 | 0.132676 | 20821.6 | 5.60863 | 26.281 | 4.64809 | 0.00759759 | 5.28485e-05 | 2.05201e-05 | 4890 | 1319.07ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1878.02 | 2351.16 | 0.0721279 | 0.183359 | 14063 | 2.79217 | 9.7162 | 0.733694 | 0.000272386 | 6.59432e-05 | 2.53967e-05 | 4890 | 949.173ms | 4630 |
| simdjson (reflection) | 2(Loss) | true | 1763.94 | 2503.2 | 0.055047 | 0.174844 | 9284.73 | 2.97185 | 9.84795 | 0.594601 | 0.000443538 | 2.76935e-05 | 1.05562e-05 | 4890 | 964.568ms | 4630 |
| Glaze | 3(Loss) | true | 1532.6 | 2881.06 | 0.0448008 | 0.0926964 | 8146.75 | 3.40562 | 9.99482 | 0.717279 | 0.000220709 | 6.32931e-05 | 1.58122e-05 | 4890 | 1002.89ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1913.69 | 2307.32 | 0.22599 | 0.0227484 | 2175.13 | 2.74535 | 9.61296 | 0.709071 | 0.000337473 | 3.23974e-05 | 0 | 80 | 948.528ms | 4630 |
| simdjson (reflection) | 2(Loss) | true | 1849.56 | 2387.34 | 0.0646332 | 0.18188 | 380.942 | 2.88725 | 9.73261 | 0.567171 | 0.000365821 | 1.07991e-05 | 0 | 160 | 954.847ms | 4630 |
| Glaze | 3(Loss) | true | 1755.13 | 2515.78 | 0.0857105 | 0.0305478 | 743.933 | 2.98594 | 9.48531 | 0.604752 | 0.000240281 | 1.34989e-05 | 2.69978e-06 | 160 | 962.7ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2161.19 | 5252.04 | 0.132892 | 0.221091 | 3897.1 | 2.40329 | 11.6073 | 2.23391 | 0.00283776 | 0.000156486 | 0.00013023 | 80 | 1244.92ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 2051.71 | 5532.29 | 0.0748229 | 0.0447738 | 10966.3 | 2.53039 | 11.8409 | 2.11553 | 0.00285312 | 1.14214e-05 | 1.83793e-06 | 640 | 1280.79ms | 11902 |
| simdjson (reflection) | 3(Loss) | true | 1938.37 | 5855.76 | 0.0364542 | 0.389207 | 22282.8 | 2.65667 | 11.944 | 2.02395 | 0.00305429 | 3.86765e-05 | 1.4261e-05 | 4890 | 1308.28ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 1886.14 | 6017.9 | 0.157329 | 0.0886151 | 28685.1 | 2.74676 | 12.8573 | 2.15401 | 0.00237644 | 3.6496e-05 | 1.47034e-05 | 320 | 1329.8ms | 11902 |
| Glaze | 5(Loss) | true | 1481.12 | 7663.52 | 0.0315147 | 0.0603857 | 7466.07 | 3.49833 | 16.0314 | 2.90128 | 0.00568175 | 3.2295e-05 | 7.87683e-06 | 1280 | 1498.38ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2621.96 | 4329.07 | 0.129932 | 0.0169369 | 949.168 | 1.98626 | 9.91237 | 1.84843 | 0.00203887 | 2.24052e-05 | 2.80065e-06 | 30 | 1246.57ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 2429.72 | 4671.58 | 0.0438663 | 0.0059532 | 10750.5 | 2.13777 | 10.1376 | 1.7282 | 0.00198023 | 1.31609e-05 | 4.29943e-06 | 2560 | 1281.15ms | 11902 |
| simdjson (reflection) | 3(Loss) | true | 2231.4 | 5086.77 | 0.076113 | 0.0199467 | 19187.2 | 2.30693 | 10.5976 | 1.71778 | 0.00228993 | 2.04798e-05 | 8.53323e-06 | 1280 | 1322.87ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 2169.99 | 5230.74 | 0.11338 | 0.171577 | 11255.1 | 2.37458 | 11.4466 | 1.83457 | 0.00131884 | 1.70665e-05 | 3.67585e-06 | 320 | 1338.41ms | 11902 |
| Glaze | 5(Loss) | true | 1655.43 | 6856.62 | 0.1861 | 0.0124864 | 26051.4 | 3.13037 | 14.3066 | 2.50907 | 0.00517508 | 2.67812e-05 | 6.30146e-06 | 160 | 1498.84ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4424.65 | 3188.87 | 0.135325 | 0.17592 | 11918.2 | 1.17807 | 3.6436 | 0.382156 | 0.000412935 | 1.65808e-05 | 1.37293e-06 | 640 | 1042.29ms | 14795 |
| Glaze | 2(Loss) | true | 3527.98 | 3999.34 | 0.0935016 | 0.0330804 | 17898.8 | 1.47247 | 4.55134 | 0.522542 | 7.18676e-05 | 1.94322e-05 | 5.43892e-06 | 1280 | 1127.76ms | 14795 |
| simdjson (reflection) | 3(Loss) | true | 465.484 | 30311.7 | 0.145733 | 0.362385 | 1.24887e+06 | 11.0093 | 36.6581 | 5.01232 | 0.00451282 | 9.61051e-05 | 5.60789e-05 | 640 | 3774.58ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4608.47 | 3061.67 | 0.155765 | 0.0468374 | 682.299 | 1.13416 | 3.60264 | 0.372288 | 0.000403289 | 1.35181e-05 | 0 | 30 | 1029.91ms | 14795 |
| Glaze | 2(Loss) | true | 3870.21 | 3645.69 | 0.03814 | 0.0591041 | 9454.35 | 1.33728 | 4.3437 | 0.475026 | 0.0001312 | 1.66281e-05 | 7.60219e-06 | 4890 | 1087.5ms | 14795 |
| simdjson (reflection) | 3(Loss) | true | 460.767 | 30622 | 0.0461696 | 0.0562807 | 977439 | 11.1147 | 36.6493 | 5.00952 | 0.0056675 | 0.000127496 | 7.65748e-05 | 4890 | 3793.45ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20474.9 | 230.7 | 0.375908 | 0.388601 | 22.5621 | 0.297281 | 1.09065 | 0.12336 | 0.000403796 | 0 | 0 | 30 | 739.626ms | 4953 |
| Glaze | 2(Loss) | true | 13756.6 | 343.367 | 0.177444 | 0.251767 | 11.1368 | 0.420695 | 1.62164 | 0.209772 | 0.000201898 | 2.69197e-05 | 1.34599e-05 | 30 | 751.02ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 8484.19 | 556.747 | 0.132971 | 0.207808 | 175.381 | 0.654856 | 3.00787 | 0.205936 | 0.00028455 | 1.26186e-05 | 2.52372e-06 | 320 | 775.922ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 7000.76 | 674.719 | 0.0678815 | 0.0590691 | 1025.79 | 0.782385 | 3.80598 | 0.451847 | 0.00040491 | 1.33773e-05 | 8.34016e-06 | 4890 | 781.49ms | 4953 |
| simdjson (reflection) | 5(Loss) | true | 6719.41 | 702.971 | 0.101314 | 0.122687 | 2480.4 | 0.816229 | 3.78114 | 0.44357 | 0.000404085 | 1.0322e-05 | 4.25265e-06 | 4890 | 782.923ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21573 | 218.956 | 0.158569 | 0.739015 | 19.2874 | 0.28128 | 1.06441 | 0.116697 | 0.000407581 | 2.52372e-06 | 0 | 160 | 736.339ms | 4953 |
| Glaze | 2(Loss) | true | 13986.4 | 337.725 | 0.116616 | 0.0765508 | 6.20449 | 0.414612 | 1.59156 | 0.202705 | 0.000201898 | 0 | 0 | 40 | 750.349ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 8817.53 | 535.7 | 0.18395 | 0.0676227 | 155.369 | 0.641368 | 2.98062 | 0.199273 | 0.000259943 | 3.78558e-06 | 0 | 160 | 772.03ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 7163.1 | 659.428 | 0.0872021 | 0.18495 | 105.813 | 0.766357 | 3.77266 | 0.444579 | 0.000404427 | 1.13568e-05 | 5.04745e-06 | 320 | 779.885ms | 4953 |
| simdjson (reflection) | 5(Loss) | true | 6804.49 | 694.182 | 0.137121 | 0.147725 | 4430.59 | 0.806167 | 3.75247 | 0.436705 | 0.00040458 | 1.08587e-05 | 4.50038e-06 | 4890 | 780.786ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 23904.5 | 474.833 | 0.111569 | 0.210158 | 8.41954 | 0.23554 | 0.966812 | 0.106957 | 0.000168039 | 5.6013e-06 | 5.6013e-06 | 30 | 758.218ms | 11902 |
| Glaze | 2(Loss) | true | 15608.7 | 727.2 | 0.0803346 | 0.146897 | 13.6513 | 0.349807 | 1.41178 | 0.145858 | 0.000170139 | 2.94068e-05 | 0 | 40 | 788.192ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 13158.6 | 862.6 | 0.180334 | 0.555663 | 72.5931 | 0.414449 | 1.92421 | 0.110738 | 0.000252058 | 5.6013e-06 | 0 | 30 | 797.579ms | 11902 |
| simdjson (reflection) | 4(Loss) | true | 11262.2 | 1007.85 | 0.130907 | 0.146253 | 4456.13 | 0.472655 | 2.36767 | 0.219795 | 0.000168663 | 1.02071e-05 | 4.62764e-06 | 2560 | 815.824ms | 11902 |
| simdjson (ondemand) | 5(Loss) | true | 11179.6 | 1015.3 | 0.0664653 | 0.186787 | 18.2154 | 0.480155 | 2.378 | 0.22324 | 0.000168039 | 4.20097e-06 | 0 | 40 | 813.441ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 24469.5 | 463.869 | 0.218664 | 0.0687584 | 5031.01 | 0.231276 | 0.955806 | 0.104184 | 0.000168108 | 3.95184e-06 | 8.24731e-07 | 4890 | 758.698ms | 11902 |
| Glaze | 2(Loss) | true | 16111.9 | 704.487 | 0.0917074 | 0.286487 | 33.3922 | 0.345399 | 1.39892 | 0.142749 | 0.000168039 | 2.10049e-06 | 0 | 80 | 784.533ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 13424.9 | 845.493 | 0.0791733 | 0.218127 | 1147.14 | 0.403743 | 1.91287 | 0.107965 | 0.000177721 | 5.18558e-06 | 1.08306e-06 | 2560 | 796.036ms | 11902 |
| simdjson (reflection) | 4(Loss) | true | 11527.7 | 984.638 | 0.139281 | 0.036802 | 150.462 | 0.466742 | 2.35574 | 0.216938 | 0.000168039 | 3.15073e-06 | 1.05024e-06 | 80 | 814.169ms | 11902 |
| simdjson (ondemand) | 5(Loss) | true | 11251.7 | 1008.79 | 0.114083 | 0.0221054 | 3390.67 | 0.475549 | 2.36414 | 0.220215 | 0.000168925 | 7.22043e-06 | 2.69125e-06 | 2560 | 817.347ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2010.48 | 1528.83 | 0.0636762 | 0.0308555 | 303.267 | 2.63463 | 10.0977 | 1.95005 | 0.000823185 | 1.45439e-05 | 3.87837e-06 | 320 | 876.02ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1497.3 | 2052.82 | 0.112657 | 0.13292 | 427.868 | 3.51318 | 13.7015 | 2.38939 | 0.000837729 | 3.87837e-05 | 7.75675e-06 | 80 | 929.169ms | 3223 |
| Glaze | 3(Loss) | true | 1348.19 | 2279.87 | 0.0871734 | 0.505108 | 19315.1 | 3.89048 | 14.6156 | 2.87622 | 0.00183586 | 6.94776e-05 | 2.84255e-05 | 4890 | 950.574ms | 3223 |
| simdjson (reflection) | 4(Loss) | true | 1241.14 | 2476.5 | 0.229161 | 0.0645656 | 1288.31 | 4.22213 | 14.8917 | 2.5529 | 0.00119454 | 0.000116351 | 5.42972e-05 | 40 | 976.798ms | 3223 |
| simdjson (ondemand) | 5(Loss) | true | 1228.11 | 2502.78 | 0.137754 | 0.143302 | 475.461 | 4.2669 | 15.6531 | 2.73627 | 0.00155911 | 1.55135e-05 | 0 | 40 | 975.519ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2466.95 | 1245.95 | 0.0675677 | 0.190204 | 3465.67 | 2.17301 | 8.7189 | 1.58641 | 0.000831701 | 6.37037e-05 | 3.02656e-05 | 4890 | 862.035ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1745.81 | 1760.61 | 0.0623671 | 0.0628005 | 5895.85 | 3.01521 | 12.3205 | 2.02544 | 0.000870215 | 6.08484e-05 | 1.68142e-05 | 4890 | 920.143ms | 3223 |
| Glaze | 3(Loss) | true | 1591.45 | 1931.38 | 0.152795 | 0.0181185 | 696.693 | 3.31163 | 13.063 | 2.47657 | 0.000992864 | 5.42972e-05 | 3.1027e-05 | 80 | 935.409ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 1408.79 | 2181.79 | 0.0894633 | 0.0256676 | 4876.69 | 3.68277 | 14.0864 | 2.3337 | 0.00130313 | 9.28386e-05 | 2.54518e-05 | 1280 | 966.307ms | 3223 |
| simdjson (reflection) | 5(Loss) | true | 1356.96 | 2265.14 | 0.0487438 | 0.0791941 | 5961.22 | 3.8533 | 13.7243 | 2.23193 | 0.00205038 | 0.000117763 | 3.98465e-05 | 4890 | 979.229ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8646.11 | 355.5 | 0.436353 | 0.482889 | 192.506 | 0.666669 | 2.24418 | 0.282346 | 0.00031027 | 0.000209432 | 5.42972e-05 | 80 | 755.083ms | 3223 |
| simdjson (reflection) | 2(Loss) | true | 7864.63 | 390.825 | 0.220809 | 0.17729 | 29.7891 | 0.72711 | 2.23798 | 0.28793 | 0.00031027 | 3.1027e-05 | 1.55135e-05 | 40 | 761.516ms | 3223 |
| Glaze | 3(Loss) | true | 3294 | 933.117 | 0.786669 | 0.0908425 | 34485.5 | 1.64415 | 5.00621 | 0.763886 | 0.000318027 | 4.55709e-05 | 1.30895e-05 | 640 | 818.899ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9955.82 | 308.733 | 0.137099 | 0.477327 | 5.37471 | 0.600507 | 2.09184 | 0.245424 | 0.00031027 | 2.06847e-05 | 0 | 30 | 754.486ms | 3223 |
| simdjson (reflection) | 2(Loss) | true | 8561.02 | 359.033 | 0.175386 | 0.223318 | 11.8954 | 0.672417 | 2.13776 | 0.263419 | 0.00031027 | 6.2054e-05 | 4.13693e-05 | 30 | 756.969ms | 3223 |
| Glaze | 3(Loss) | true | 4085.13 | 752.409 | 0.321731 | 0.24982 | 1875.19 | 1.33535 | 4.43221 | 0.634502 | 0.000461527 | 0.000125078 | 7.27195e-05 | 320 | 798.754ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2720.87 | 2046.59 | 0.0760955 | 0.083701 | 6208.98 | 1.9193 | 7.12468 | 1.41052 | 0.000612463 | 3.30483e-05 | 1.64572e-05 | 2560 | 930.119ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 2415.31 | 2305.5 | 0.0506752 | 0.19656 | 436.79 | 2.1724 | 8.53108 | 1.41154 | 0.000560349 | 7.01105e-05 | 3.63932e-05 | 320 | 950.887ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 2157.92 | 2580.5 | 0.0549835 | 0.401907 | 9844.24 | 2.4242 | 8.79843 | 1.43449 | 0.000772046 | 5.0433e-05 | 2.01382e-05 | 4890 | 978.932ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 2142.15 | 2599.49 | 0.0783444 | 0.00808518 | 10617.7 | 2.44591 | 9.21904 | 1.53502 | 0.000883004 | 6.14136e-05 | 3.09075e-05 | 2560 | 982.674ms | 5839 |
| Glaze | 5(Loss) | true | 1771.55 | 3143.3 | 0.0888592 | 0.179872 | 9985.87 | 2.92456 | 11.2035 | 2.15448 | 0.00198129 | 5.03083e-05 | 1.56544e-05 | 1280 | 1039.84ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3188.56 | 1746.4 | 0.0765624 | 0.0620187 | 4576.76 | 1.65558 | 6.3629 | 1.20963 | 0.000405677 | 2.89005e-05 | 5.88714e-06 | 2560 | 914.451ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 2763.05 | 2015.35 | 0.11416 | 0.0536019 | 6775.51 | 1.89827 | 7.7688 | 1.21065 | 0.000418254 | 4.41535e-05 | 1.04363e-05 | 1280 | 944.887ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 2416.08 | 2304.77 | 0.0890383 | 0.058829 | 10780.8 | 2.1631 | 8.35426 | 1.31435 | 0.00101366 | 7.14485e-05 | 2.67597e-05 | 2560 | 970.66ms | 5839 |
| simdjson (reflection) | 4(Loss) | true | 2324.08 | 2396 | 0.103213 | 0.323488 | 7827.98 | 2.23127 | 8.17683 | 1.26195 | 0.000857381 | 6.70331e-05 | 2.97033e-05 | 1280 | 988.909ms | 5839 |
| Glaze | 5(Loss) | true | 1986.82 | 2802.72 | 0.0428675 | 0.0344527 | 7058.68 | 2.61618 | 10.3432 | 1.93389 | 0.00148161 | 3.29216e-05 | 7.95021e-06 | 4890 | 1025.08ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11242.2 | 588.55 | 0.0988438 | 0.104178 | 54.1484 | 0.491099 | 1.60738 | 0.244739 | 0.000144134 | 1.98184e-05 | 2.70251e-06 | 160 | 780.298ms | 6938 |
| Glaze | 2(Loss) | true | 3069.46 | 2162.46 | 0.241792 | 0.14271 | 69987 | 1.69677 | 4.34066 | 0.707759 | 0.000294091 | 7.03237e-05 | 2.65468e-05 | 2560 | 938.723ms | 6960 |
| simdjson (reflection) | 3(Loss) | true | 525.728 | 12585.6 | 0.0754721 | 0.0903849 | 441193 | 9.75772 | 37.6767 | 7.17188 | 0.00746295 | 0.000182452 | 9.04594e-05 | 4890 | 1989.45ms | 6938 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12298.5 | 538 | 0.266214 | 0.517751 | 82.0513 | 0.455924 | 1.53099 | 0.226722 | 0.000144134 | 0 | 0 | 40 | 772.776ms | 6938 |
| Glaze | 2(Loss) | true | 3506.46 | 1892.95 | 0.447423 | 0.410098 | 91817.5 | 1.50606 | 3.96853 | 0.628305 | 0.000350889 | 4.95016e-05 | 3.04194e-05 | 1280 | 914.228ms | 6960 |
| simdjson (reflection) | 3(Loss) | true | 524.446 | 12616.3 | 0.10374 | 0.336373 | 438529 | 9.83248 | 37.6905 | 7.17462 | 0.00797488 | 0.000204321 | 0.000114744 | 2560 | 1998.17ms | 6938 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7480.67 | 410.884 | 0.121418 | 0.352412 | 79.6449 | 0.759852 | 2.70307 | 0.520943 | 0.000814459 | 5.81756e-06 | 9.69594e-07 | 320 | 757.723ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 5198.5 | 591.265 | 0.144405 | 0.35129 | 1866.24 | 1.06439 | 4.6134 | 0.431586 | 0.00081155 | 1.87859e-05 | 1.10291e-05 | 2560 | 776.275ms | 3223 |
| simdjson (reflection) | 3(Loss) | true | 4577.35 | 671.5 | 0.110734 | 0.00648523 | 2703.75 | 1.19768 | 5.15048 | 0.627677 | 0.000926051 | 2.05578e-05 | 7.93124e-06 | 4890 | 784.819ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 4281.58 | 717.888 | 0.121903 | 0.402091 | 245.072 | 1.27662 | 5.39187 | 0.662426 | 0.00160274 | 4.55709e-05 | 2.32702e-05 | 320 | 787.307ms | 3223 |
| Glaze | 5(Loss) | true | 3927.9 | 782.527 | 0.244262 | 0.233864 | 9353.01 | 1.37656 | 5.29693 | 0.874651 | 0.00111176 | 1.66043e-05 | 7.15075e-06 | 2560 | 795.057ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7530.75 | 408.152 | 0.380719 | 0.366939 | 11807.6 | 0.756557 | 2.65374 | 0.509774 | 0.000805369 | 1.07865e-05 | 3.29939e-06 | 4890 | 756.258ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 5252.6 | 585.175 | 0.188782 | 0.338649 | 48.8147 | 1.05403 | 4.56841 | 0.420416 | 0.000767918 | 0 | 0 | 40 | 799.383ms | 3223 |
| simdjson (reflection) | 3(Loss) | true | 4693.11 | 654.938 | 0.155115 | 0.264591 | 82.5657 | 1.16917 | 5.10456 | 0.616196 | 0.000911418 | 1.16351e-05 | 0 | 80 | 785.563ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 4439.77 | 692.308 | 0.348632 | 0.0458934 | 14913.3 | 1.2302 | 5.2023 | 0.623643 | 0.00160492 | 1.15139e-05 | 4.84797e-06 | 2560 | 784.311ms | 3223 |
| Glaze | 5(Loss) | true | 4148.79 | 740.864 | 0.0574534 | 0.193772 | 115.955 | 1.31563 | 5.13342 | 0.836177 | 0.000621509 | 4.84797e-06 | 4.84797e-07 | 640 | 793.072ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10293.2 | 540.987 | 0.132208 | 0.00231054 | 40.9239 | 0.545288 | 1.99401 | 0.333619 | 0.000580151 | 4.28156e-06 | 0 | 80 | 771.603ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 7595.57 | 733.125 | 0.211061 | 0.111164 | 6129.31 | 0.712141 | 3.14095 | 0.259976 | 0.000531381 | 1.09715e-05 | 4.41535e-06 | 2560 | 790.245ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 6981.38 | 797.622 | 0.0513632 | 0.041121 | 53.7092 | 0.778481 | 3.42148 | 0.37181 | 0.000403001 | 5.88714e-06 | 5.35194e-07 | 320 | 795.293ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 6695.53 | 831.675 | 0.116326 | 0.267495 | 299.512 | 0.809395 | 3.55472 | 0.390992 | 0.000698429 | 5.35194e-06 | 5.35194e-07 | 320 | 798.912ms | 5839 |
| Glaze | 5(Loss) | true | 5588.63 | 996.399 | 0.0794287 | 0.027631 | 1603.47 | 0.952321 | 3.79294 | 0.611577 | 0.000773958 | 1.07708e-05 | 4.28156e-06 | 2560 | 820.315ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10447.5 | 533 | 0.166189 | 0.0937207 | 31.3846 | 0.534047 | 1.96952 | 0.327453 | 0.000432437 | 8.56311e-06 | 0 | 40 | 772.759ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 7744.39 | 719.038 | 0.0730091 | 0.184476 | 705.5 | 0.701871 | 3.11612 | 0.253811 | 0.000534057 | 1.29785e-05 | 7.09133e-06 | 2560 | 786.769ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 7101.72 | 784.106 | 0.0786336 | 0.160916 | 1858.98 | 0.764165 | 3.45008 | 0.369584 | 0.000589296 | 1.3764e-05 | 6.8645e-06 | 4890 | 793.979ms | 5839 |
| simdjson (reflection) | 4(Loss) | true | 7071.73 | 787.431 | 0.0792271 | 0.0261859 | 62.272 | 0.76769 | 3.39613 | 0.365474 | 0.000399255 | 1.9267e-05 | 9.6335e-06 | 160 | 795.479ms | 5839 |
| Glaze | 5(Loss) | true | 5853.54 | 951.305 | 0.0852148 | 0.0225539 | 3213.5 | 0.917065 | 3.70235 | 0.590341 | 0.000359405 | 8.23039e-06 | 4.23778e-06 | 4890 | 810.96ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2418.91 | 1914.91 | 0.07153 | 0.0163383 | 9174.5 | 2.16368 | 8.41682 | 1.62518 | 0.00104506 | 4.61038e-05 | 1.4568e-05 | 4890 | 919.313ms | 4857 |
| Glaze | 2(Loss) | true | 1819.52 | 2545.72 | 0.10198 | 0.000982031 | 8627.1 | 2.89236 | 11.5075 | 2.34528 | 0.000306581 | 9.23281e-05 | 2.94356e-05 | 1280 | 985.649ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 1734.75 | 2670.12 | 0.0742856 | 0.162798 | 10071.9 | 3.00989 | 12.0542 | 2.01984 | 0.00120203 | 9.18455e-05 | 4.9381e-05 | 2560 | 995.203ms | 4857 |
| simdjson (reflection) | 4(Loss) | true | 1540.66 | 3006.5 | 0.234834 | 0.222235 | 1495.43 | 3.37087 | 12.9622 | 2.19395 | 0.00171574 | 0.000164711 | 4.11777e-05 | 30 | 1025.54ms | 4857 |
| simdjson (ondemand) | 5(Loss) | true | 1395.59 | 3319.01 | 0.110226 | 0.137277 | 1070.72 | 3.74008 | 13.7144 | 2.58802 | 0.000594503 | 3.60305e-05 | 2.57361e-06 | 80 | 1064.43ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3322.01 | 1394.33 | 0.0982293 | 0.273924 | 4802.37 | 1.5808 | 6.34116 | 1.14247 | 0.000214172 | 5.54129e-05 | 1.52004e-05 | 2560 | 889.053ms | 4857 |
| Glaze | 2(Loss) | true | 2454.48 | 1887.16 | 0.0645237 | 0.102299 | 7250.45 | 2.13204 | 8.81779 | 1.71835 | 0.00133183 | 5.15774e-05 | 2.08836e-05 | 4890 | 940.044ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 2188.23 | 2116.78 | 0.140159 | 0.191399 | 1408.36 | 2.40608 | 9.99485 | 1.53963 | 0.000613805 | 8.23554e-05 | 3.34569e-05 | 160 | 965.153ms | 4857 |
| simdjson (reflection) | 4(Loss) | true | 1863.45 | 2485.71 | 0.110413 | 0.0422593 | 1205.21 | 2.81394 | 11.2397 | 1.79061 | 0.00104874 | 0.000100371 | 1.02944e-05 | 160 | 999.026ms | 4857 |
| simdjson (ondemand) | 5(Loss) | true | 1659.69 | 2790.89 | 0.142208 | 0.00778142 | 10081.2 | 3.13531 | 11.554 | 2.10953 | 0.00149108 | 0.000159564 | 9.7797e-05 | 640 | 1029.09ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10811.4 | 428.438 | 0.11078 | 0.0961875 | 18.0214 | 0.525945 | 1.64072 | 0.262096 | 0.000208462 | 1.02944e-05 | 0 | 80 | 760.091ms | 4857 |
| simdjson (reflection) | 2(Loss) | true | 8922.08 | 519.161 | 0.139673 | 0.225515 | 2571.22 | 0.627398 | 1.8672 | 0.309451 | 0.000206267 | 3.14938e-05 | 1.37259e-05 | 4890 | 769.349ms | 4857 |
| Glaze | 3(Loss) | true | 4199.05 | 1103.11 | 0.202202 | 0.0353988 | 12736.4 | 1.27676 | 3.8567 | 0.613754 | 0.000207336 | 5.78257e-05 | 1.44765e-05 | 2560 | 833.693ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11986.4 | 386.438 | 0.103022 | 0.0809323 | 12.6796 | 0.478186 | 1.5734 | 0.247478 | 0.000205888 | 1.2868e-05 | 2.57361e-06 | 80 | 759.422ms | 4857 |
| simdjson (reflection) | 2(Loss) | true | 9660.81 | 479.462 | 0.0900407 | 0.226303 | 14.91 | 0.589893 | 1.79967 | 0.294626 | 0.000205888 | 1.54416e-05 | 0 | 80 | 770.333ms | 4857 |
| Glaze | 3(Loss) | true | 4902.97 | 944.732 | 0.217659 | 0.205006 | 20676.5 | 1.09833 | 3.37183 | 0.50278 | 0.000385083 | 2.49255e-05 | 1.23365e-05 | 4890 | 820.519ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2676.58 | 2387.59 | 0.10651 | 0.0305196 | 8277.75 | 1.93711 | 7.127 | 1.39188 | 0.00103483 | 6.24907e-05 | 3.34605e-05 | 1280 | 958.137ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 2162.23 | 2955.55 | 0.20753 | 0.00507546 | 1504.87 | 2.41811 | 9.50754 | 1.53917 | 0.000686465 | 2.98463e-05 | 3.73079e-06 | 40 | 1017.38ms | 6701 |
| simdjson (reflection) | 3(Loss) | true | 2057.76 | 3105.6 | 0.0931725 | 0.0513928 | 10717.1 | 2.53431 | 9.78205 | 1.6017 | 0.00107272 | 4.23211e-05 | 1.91203e-05 | 1280 | 1036.75ms | 6701 |
| Glaze | 4(Loss) | true | 1996.73 | 3200.53 | 0.0870759 | 0.274978 | 1242.68 | 2.61559 | 10.4928 | 2.19519 | 0.00112297 | 2.42501e-05 | 5.59618e-06 | 160 | 1049.3ms | 6701 |
| simdjson (ondemand) | 5(Loss) | true | 1818.64 | 3513.94 | 0.117784 | 0.0316496 | 1370.41 | 2.86884 | 10.338 | 1.89017 | 0.000414117 | 7.46157e-05 | 5.59618e-05 | 80 | 1077.84ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3581.1 | 1784.53 | 0.147256 | 0.121064 | 4419.5 | 1.4543 | 5.53589 | 1.02403 | 0.000593895 | 1.93535e-05 | 3.49761e-06 | 640 | 922.621ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 2684.85 | 2380.24 | 0.0868642 | 0.249956 | 10943.7 | 1.95225 | 7.90658 | 1.16804 | 0.000304117 | 5.39215e-05 | 1.78378e-05 | 2560 | 988.749ms | 6701 |
| Glaze | 3(Loss) | true | 2600.19 | 2457.73 | 0.0706372 | 0.0669631 | 7715.71 | 2.01226 | 8.52291 | 1.73795 | 0.00112145 | 3.47429e-05 | 1.42236e-05 | 2560 | 994.658ms | 6701 |
| simdjson (reflection) | 4(Loss) | true | 2485.91 | 2570.72 | 0.099147 | 0.261945 | 8315.32 | 2.1181 | 8.60275 | 1.32503 | 0.000525225 | 5.78272e-05 | 1.76046e-05 | 1280 | 1010.84ms | 6701 |
| simdjson (ondemand) | 5(Loss) | true | 2143.09 | 2981.95 | 0.0442191 | 0.0097118 | 8502.16 | 2.43082 | 8.80745 | 1.55029 | 0.00150745 | 5.04457e-05 | 1.28785e-05 | 4890 | 1048.27ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11815.1 | 595.367 | 0.0759543 | 0.165851 | 130.874 | 0.472691 | 1.48861 | 0.269116 | 0.000135575 | 1.24983e-05 | 1.90652e-06 | 640 | 778.79ms | 7376 |
| Glaze | 2(Loss) | true | 3480.46 | 2021.08 | 0.0883331 | 0.286573 | 15585.6 | 1.49936 | 4.25542 | 0.696719 | 0.000138042 | 6.35732e-05 | 2.05719e-05 | 4890 | 926.365ms | 7376 |
| simdjson (reflection) | 3(Loss) | true | 519.622 | 13537.3 | 0.0890433 | 0.0865518 | 371971 | 9.90727 | 38.1474 | 7.93994 | 0.0163867 | 0.000182867 | 9.67559e-05 | 2560 | 2092.21ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12623.2 | 557.25 | 0.200093 | 0.0688375 | 49.7308 | 0.44739 | 1.44428 | 0.258541 | 0.000135575 | 6.77874e-06 | 0 | 40 | 776.773ms | 7376 |
| Glaze | 2(Loss) | true | 3545.29 | 1984.12 | 0.201603 | 0.0175214 | 78242.5 | 1.48134 | 3.92909 | 0.62256 | 0.000146693 | 2.87785e-05 | 1.46665e-05 | 4890 | 920.403ms | 7376 |
| simdjson (reflection) | 3(Loss) | true | 513.429 | 13700.6 | 0.0616817 | 0.307626 | 349223 | 9.96679 | 38.1588 | 7.94238 | 0.0157532 | 0.000181654 | 0.000101889 | 4890 | 2097.94ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5538.9 | 836.267 | 0.182744 | 0.194932 | 70.0644 | 0.977167 | 3.56681 | 0.670579 | 0.000597076 | 0 | 0 | 30 | 804.491ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 4060.33 | 1140.79 | 0.110763 | 0.233386 | 255.46 | 1.31699 | 5.61787 | 0.711756 | 0.000573914 | 3.08833e-05 | 1.80152e-05 | 160 | 830.885ms | 4857 |
| simdjson (reflection) | 3(Loss) | true | 3806.65 | 1216.82 | 0.0623457 | 0.421408 | 1473.34 | 1.40024 | 5.37739 | 0.712168 | 0.000935586 | 2.35646e-05 | 1.32702e-05 | 2560 | 840.806ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 3775.77 | 1226.77 | 0.12772 | 0.139908 | 392.795 | 1.41307 | 5.68314 | 0.78217 | 0.0004388 | 1.54416e-05 | 1.2868e-06 | 160 | 843.714ms | 4857 |
| Glaze | 5(Loss) | true | 2827.08 | 1638.44 | 0.0816993 | 0.116505 | 4587.1 | 1.87272 | 8.80523 | 1.65452 | 0.00115603 | 1.55221e-05 | 7.31869e-06 | 2560 | 879.615ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5913.64 | 783.273 | 0.435319 | 0.280284 | 14881.7 | 0.918154 | 3.36607 | 0.615812 | 0.000498153 | 1.0777e-05 | 1.44765e-06 | 1280 | 804.311ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 4333.95 | 1068.77 | 0.0689236 | 0.162651 | 1389.14 | 1.23701 | 5.41507 | 0.65699 | 0.000241678 | 1.59242e-05 | 7.07741e-06 | 2560 | 829.149ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 4184.59 | 1106.92 | 0.10411 | 0.0188481 | 3399.82 | 1.27259 | 5.11921 | 0.659255 | 0.00112129 | 4.43947e-05 | 2.66207e-05 | 2560 | 832.034ms | 4857 |
| simdjson (reflection) | 4(Loss) | true | 3989.18 | 1161.14 | 0.0945956 | 0.174061 | 3088.52 | 1.33547 | 5.1713 | 0.65699 | 0.000906633 | 2.3082e-05 | 1.24659e-05 | 2560 | 838.162ms | 4857 |
| Glaze | 5(Loss) | true | 3068.29 | 1509.64 | 0.107571 | 0.0950531 | 6751.1 | 1.7132 | 8.29174 | 1.53243 | 0.000944835 | 1.20638e-05 | 6.03189e-06 | 2560 | 871.657ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6134.75 | 1041.7 | 0.160022 | 0.625147 | 1778.38 | 0.874248 | 3.23788 | 0.608865 | 0.000300795 | 1.16587e-05 | 8.1611e-06 | 640 | 822.132ms | 6701 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 4922.97 | 1298.11 | 0.102751 | 0.0683218 | 284.654 | 1.10006 | 4.31801 | 0.535144 | 0.000720974 | 1.02597e-05 | 0 | 160 | 849.06ms | 6701 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 4920.56 | 1298.75 | 0.0887459 | 0.205544 | 212.553 | 1.08182 | 4.66498 | 0.555738 | 0.000359088 | 1.39904e-05 | 2.79809e-06 | 160 | 849.787ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 4783.52 | 1335.95 | 0.10242 | 0.149599 | 1198.22 | 1.11467 | 4.53962 | 0.585883 | 0.000347663 | 2.98463e-05 | 1.77212e-05 | 640 | 856.716ms | 6701 |
| Glaze | 5(Loss) | true | 2905.73 | 2199.3 | 0.162851 | 0.0432142 | 1026.21 | 1.80778 | 8.23549 | 1.65871 | 0.00200903 | 5.59618e-06 | 1.86539e-06 | 80 | 936.319ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6453.07 | 990.316 | 0.0445946 | 0.164135 | 62.411 | 0.834487 | 3.09163 | 0.569169 | 0.000313386 | 1.25914e-05 | 0 | 320 | 823.516ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 5301.59 | 1205.41 | 0.0709182 | 0.0736809 | 233.847 | 1.00667 | 4.13088 | 0.496792 | 0.00081471 | 9.32697e-06 | 3.73079e-06 | 320 | 842.709ms | 6701 |
| Jsonifier (two-stage) | 3(Loss) | true | 5161.39 | 1238.15 | 0.168091 | 0.0228784 | 173.259 | 1.03341 | 4.51798 | 0.516042 | 0.00028354 | 3.73079e-06 | 0 | 40 | 847.692ms | 6701 |
| simdjson (reflection) | 4(Loss) | true | 5042.32 | 1267.39 | 0.0648579 | 0.0260528 | 3304.1 | 1.05014 | 4.16863 | 0.49515 | 0.000656435 | 2.63673e-05 | 9.52152e-06 | 4890 | 849.569ms | 6701 |
| Glaze | 5(Loss) | true | 3130.44 | 2041.43 | 0.0909417 | 0.0705043 | 8823.39 | 1.67335 | 7.85346 | 1.56977 | 0.00138092 | 7.75304e-06 | 2.91468e-06 | 2560 | 927.871ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2376.15 | 678.688 | 0.0726348 | 0.372503 | 77.7641 | 2.30551 | 7.06328 | 1.31934 | 0.00118458 | 7.20727e-05 | 2.21762e-05 | 320 | 784.774ms | 1691 |
| Glaze | 2(Loss) | true | 1962.18 | 821.875 | 0.202518 | 0.0578281 | 221.63 | 2.76389 | 10.0266 | 2.0343 | 0.000887049 | 5.91366e-05 | 2.21762e-05 | 80 | 802.476ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 1792.89 | 899.475 | 0.151758 | 0.271641 | 149.063 | 3.00858 | 9.62744 | 1.71082 | 0.000591366 | 8.87049e-05 | 0 | 80 | 813.214ms | 1691 |
| simdjson (reflection) | 4(Loss) | true | 1753.12 | 919.883 | 0.104104 | 0.0198058 | 4484.4 | 3.07748 | 9.89355 | 1.6647 | 0.00162063 | 0.000352643 | 0.000238723 | 4890 | 815.385ms | 1691 |
| Jsonifier (two-stage) | 5(Loss) | true | 1692.13 | 953.039 | 0.197147 | 0.462197 | 17262.7 | 3.20128 | 10.7292 | 1.68362 | 0.000593785 | 9.54167e-05 | 4.70432e-05 | 4890 | 812.964ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3247.63 | 496.567 | 0.200381 | 0.0201423 | 29.7023 | 1.74875 | 5.6505 | 0.960378 | 0.000591366 | 0 | 0 | 30 | 772.729ms | 1691 |
| Glaze | 2(Loss) | true | 2418.56 | 666.788 | 0.259743 | 0.234883 | 239.967 | 2.26948 | 8.52395 | 1.65996 | 0.000879657 | 0.000147842 | 0 | 80 | 792.697ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 2223.91 | 725.148 | 0.200471 | 0.302735 | 10334 | 2.45883 | 8.20639 | 1.35186 | 0.000594268 | 9.95285e-05 | 4.30524e-05 | 4890 | 800.041ms | 1691 |
| Jsonifier (two-stage) | 4(Loss) | true | 2065.67 | 780.697 | 0.12853 | 0.00200138 | 322.199 | 2.63265 | 9.31461 | 1.32466 | 0.000591366 | 2.58723e-05 | 1.84802e-06 | 320 | 806.396ms | 1691 |
| simdjson (reflection) | 5(Loss) | true | 2036.05 | 792.056 | 0.204227 | 0.119294 | 418.657 | 2.67074 | 8.90834 | 1.3974 | 0.00159299 | 7.76168e-05 | 2.95683e-05 | 160 | 811.953ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9733.85 | 195.558 | 0.139256 | 0.499857 | 189.854 | 0.6457 | 1.62575 | 0.276052 | 0.000501002 | 2.15274e-05 | 1.17422e-05 | 2560 | 736.752ms | 1996 |
| simdjson (reflection) | 2(Loss) | true | 6858.65 | 277.538 | 0.0986637 | 0.0045041 | 5.99858 | 0.851653 | 1.76553 | 0.283567 | 0.000501002 | 1.25251e-05 | 1.25251e-05 | 80 | 747.902ms | 1996 |
| Glaze | 3(Loss) | true | 4657.72 | 408.683 | 0.396556 | 0.148186 | 12843.7 | 1.22546 | 3.46994 | 0.569639 | 0.000501719 | 7.82752e-05 | 4.64118e-05 | 4890 | 758.44ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11860.8 | 160.489 | 0.236821 | 0.208884 | 92.4506 | 0.550943 | 1.38527 | 0.21994 | 0.000501002 | 3.67923e-05 | 7.04534e-06 | 640 | 734.372ms | 1996 |
| simdjson (reflection) | 2(Loss) | true | 8412.02 | 226.287 | 0.0759543 | 0.291915 | 9.45313 | 0.73259 | 1.52555 | 0.226954 | 0.000571455 | 2.03532e-05 | 0 | 320 | 743.212ms | 1996 |
| Glaze | 3(Loss) | true | 5014.34 | 379.618 | 0.39503 | 0.864015 | 10996.7 | 1.13879 | 2.97495 | 0.463928 | 0.000501822 | 3.37075e-05 | 1.68025e-05 | 4890 | 755.705ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2662.26 | 773.038 | 0.191754 | 0.175943 | 175.783 | 2.04318 | 6.48193 | 1.22243 | 0.000463392 | 3.47544e-05 | 1.15848e-05 | 80 | 798.384ms | 2158 |
| simdjson (reflection) | 2(Loss) | true | 2196.77 | 936.844 | 0.199544 | 0.062005 | 559.152 | 2.45555 | 8.0139 | 1.31557 | 0.00117875 | 6.37164e-05 | 2.8962e-06 | 160 | 818.672ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 2112.62 | 974.159 | 0.134198 | 0.100947 | 546.893 | 2.51524 | 7.80538 | 1.35171 | 0.00185212 | 0.000134673 | 4.3443e-05 | 320 | 815.752ms | 2158 |
| Jsonifier (two-stage) | 4(Loss) | true | 2048.2 | 1004.8 | 0.222516 | 0.0962975 | 199.959 | 2.62208 | 9.16219 | 1.39991 | 0.000463392 | 0.000139018 | 1.15848e-05 | 40 | 819.717ms | 2158 |
| Glaze | 5(Loss) | true | 2034.35 | 1011.64 | 0.146947 | 0.0506861 | 176.791 | 2.67995 | 9.52224 | 1.89805 | 0.000480769 | 2.31696e-05 | 0 | 80 | 823.238ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3434.06 | 599.3 | 0.14243 | 0.174898 | 58.2886 | 1.64016 | 5.35542 | 0.939296 | 0.000926784 | 0.000110056 | 0 | 80 | 789.146ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 2681.38 | 767.525 | 0.175741 | 0.221983 | 291.106 | 2.03361 | 6.75348 | 1.08295 | 0.000463392 | 8.97822e-05 | 2.02734e-05 | 160 | 810.459ms | 2158 |
| simdjson (reflection) | 3(Loss) | true | 2490.79 | 826.256 | 0.167996 | 0.0703969 | 308.28 | 2.18112 | 7.30352 | 1.11863 | 0.00121061 | 8.10936e-05 | 1.15848e-05 | 160 | 816.916ms | 2158 |
| Glaze | 4(Loss) | true | 2433.79 | 845.606 | 0.0668671 | 0.233016 | 102.308 | 2.22658 | 8.4013 | 1.61631 | 0.000463392 | 3.47544e-05 | 0 | 320 | 815.861ms | 2158 |
| Jsonifier (two-stage) | 5(Loss) | true | 2385.22 | 862.825 | 0.305228 | 0.499884 | 277.43 | 2.27264 | 8.05375 | 1.11863 | 0.00104263 | 6.95088e-05 | 0 | 40 | 814.653ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10332.3 | 264.534 | 0.342555 | 0.662634 | 4015.42 | 0.577827 | 1.4522 | 0.256106 | 0.00034899 | 2.66148e-05 | 1.25582e-05 | 4890 | 744.549ms | 2866 |
| Glaze | 2(Loss) | true | 3779.08 | 723.253 | 0.496399 | 0.378357 | 4124.7 | 1.44416 | 4.15213 | 0.683531 | 0.000348918 | 4.03437e-05 | 6.54222e-06 | 320 | 793.822ms | 2866 |
| simdjson (reflection) | 3(Loss) | true | 551.458 | 4956.37 | 0.0826526 | 0.19106 | 42961.6 | 9.41355 | 34.2694 | 7.34473 | 0.00843537 | 0.000223662 | 0.00010045 | 2560 | 1231.72ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11560.7 | 236.425 | 0.113218 | 0.438658 | 2.86603 | 0.528385 | 1.3395 | 0.228542 | 0.000348918 | 1.74459e-05 | 0 | 40 | 741.059ms | 2866 |
| Glaze | 2(Loss) | true | 4753.98 | 574.935 | 0.415835 | 0.297828 | 27950.4 | 1.1773 | 3.47872 | 0.536637 | 0.00035113 | 2.01217e-05 | 8.84783e-06 | 4890 | 776.212ms | 2866 |
| simdjson (reflection) | 3(Loss) | true | 548.681 | 4981.45 | 0.148655 | 0.0203526 | 35095.6 | 9.45363 | 34.299 | 7.35171 | 0.00851252 | 0.000115579 | 5.07022e-05 | 640 | 1233.44ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6492.57 | 248.386 | 0.185473 | 0.0119343 | 1037.82 | 0.928877 | 3.01064 | 0.490243 | 0.000593422 | 2.10425e-05 | 5.68389e-06 | 4890 | 739.588ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 4978.46 | 323.928 | 0.0678116 | 0.24636 | 30.8806 | 1.17323 | 4.33116 | 0.540509 | 0.00059229 | 1.10881e-05 | 1.84802e-06 | 640 | 748.372ms | 1691 |
| simdjson (reflection) | 3(Loss) | true | 4854.01 | 332.233 | 0.225281 | 0.0802005 | 16.8057 | 1.19537 | 4.5618 | 0.596688 | 0.000591366 | 0 | 0 | 30 | 750.018ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 4108.31 | 392.537 | 0.263514 | 0.138515 | 1369.55 | 1.38649 | 4.76641 | 0.659374 | 0.00117626 | 1.75562e-05 | 5.08205e-06 | 1280 | 758.286ms | 1691 |
| Glaze | 5(Loss) | true | 3872.23 | 416.469 | 0.139866 | 0.258951 | 54.2883 | 1.46927 | 5.45121 | 0.967475 | 0.000591366 | 1.10881e-05 | 3.69604e-06 | 160 | 757.455ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6774.65 | 238.044 | 0.0729282 | 0.519926 | 4.82197 | 0.900647 | 2.86103 | 0.451212 | 0.000591366 | 3.69604e-05 | 0 | 160 | 741.413ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 5256.83 | 306.775 | 0.0987164 | 0.520865 | 29.3473 | 1.11841 | 4.18155 | 0.50148 | 0.000595062 | 2.03282e-05 | 7.39208e-06 | 320 | 751.257ms | 1691 |
| simdjson (reflection) | 3(Loss) | true | 5060.87 | 318.653 | 0.119543 | 0.0441116 | 46.4342 | 1.15416 | 4.41336 | 0.557067 | 0.000591366 | 2.40242e-05 | 3.69604e-06 | 320 | 750.645ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 4740.34 | 340.2 | 0.305621 | 0.601281 | 43.241 | 1.24463 | 4.44707 | 0.58427 | 0.00115316 | 0.000133057 | 0 | 40 | 752.859ms | 1691 |
| Glaze | 5(Loss) | true | 4178.43 | 385.95 | 0.243019 | 0.0129534 | 70.3772 | 1.39334 | 5.14193 | 0.892963 | 0.000591366 | 2.21762e-05 | 7.39208e-06 | 80 | 755.989ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6339.35 | 324.644 | 0.0714742 | 0.746176 | 34.4582 | 0.919885 | 2.93188 | 0.503244 | 0.000467012 | 1.08608e-05 | 7.2405e-07 | 640 | 752.361ms | 2158 |
| simdjson (reflection) | 2(Loss) | true | 5764.01 | 357.048 | 0.0795825 | 0.179537 | 51.6737 | 1.0004 | 3.83596 | 0.478684 | 0.000463392 | 9.41265e-06 | 7.2405e-07 | 640 | 753.138ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 5588.93 | 368.233 | 0.0327627 | 0.115686 | 71.1728 | 1.03252 | 3.93605 | 0.460612 | 0.000463676 | 2.3217e-05 | 7.77058e-06 | 4890 | 752.173ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 4953.03 | 415.509 | 0.0940455 | 0.0203023 | 97.7276 | 1.1508 | 3.99629 | 0.527804 | 0.000977468 | 8.6886e-06 | 7.2405e-07 | 640 | 760.028ms | 2158 |
| Glaze | 5(Loss) | true | 3799.1 | 541.716 | 0.121642 | 0.394746 | 138.95 | 1.44364 | 5.34615 | 0.993049 | 0.00046484 | 1.4481e-05 | 2.8962e-06 | 320 | 771.178ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6836.04 | 301.056 | 0.0776098 | 0.155034 | 139.755 | 0.863259 | 2.81511 | 0.47266 | 0.000463573 | 2.24456e-05 | 8.6886e-06 | 2560 | 749.646ms | 2158 |
| simdjson (reflection) | 2(Loss) | true | 5995.39 | 343.269 | 0.179786 | 0.0818658 | 60.9399 | 0.987323 | 3.71965 | 0.447637 | 0.000926784 | 1.73772e-05 | 0 | 160 | 751.529ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 5875.42 | 350.278 | 0.291517 | 0.1104 | 5098.71 | 0.98604 | 3.81881 | 0.430028 | 0.000464529 | 3.64838e-05 | 9.95014e-06 | 4890 | 752.519ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 5547.39 | 370.991 | 0.099327 | 0.00425839 | 664.002 | 1.03485 | 3.74606 | 0.468953 | 0.00091835 | 2.3217e-05 | 1.2414e-05 | 4890 | 755.678ms | 2158 |
| Glaze | 5(Loss) | true | 4169 | 493.65 | 0.160954 | 0.0936022 | 101.009 | 1.3433 | 5.0987 | 0.934662 | 0.000466288 | 2.02734e-05 | 0 | 160 | 766.784ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2952.94 | 1417.78 | 0.0701545 | 0.0383092 | 4837.7 | 1.78645 | 8.36697 | 1.43759 | 0.000232076 | 2.37573e-05 | 1.03414e-05 | 4890 | 859.538ms | 4390 |
| Glaze | 2(Loss) | true | 1858.65 | 2252.52 | 0.0449969 | 0.00740805 | 5023.55 | 2.82418 | 12.6064 | 2.62301 | 0.00082517 | 3.75458e-05 | 1.14594e-05 | 4890 | 945.665ms | 4390 |
| Jsonifier (two-stage) | 3(Loss) | true | 1761.23 | 2377.1 | 0.0982961 | 0.0388978 | 436.775 | 2.97824 | 14.2333 | 2.259 | 0.00272494 | 2.2779e-05 | 2.84738e-06 | 80 | 956.721ms | 4390 |
| simdjson (reflection) | 4(Loss) | true | 1473.31 | 2841.65 | 0.108026 | 0.00461901 | 6030.84 | 3.54571 | 13.6169 | 2.17768 | 0.00357595 | 6.76253e-05 | 4.05752e-05 | 640 | 1004.93ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 1262.73 | 3315.53 | 0.0922918 | 0.0302933 | 5992.54 | 4.12942 | 16.6907 | 2.94169 | 0.00220743 | 2.42027e-05 | 3.55923e-06 | 640 | 1053.13ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3422.52 | 1223.26 | 0.0935469 | 0.0984328 | 6403.33 | 1.55126 | 7.5246 | 1.2303 | 0.000231377 | 3.02789e-05 | 1.21116e-05 | 4890 | 857.464ms | 4390 |
| Glaze | 2(Loss) | true | 2129 | 1966.47 | 0.0784939 | 0.0457881 | 190.607 | 2.47417 | 11.4089 | 2.34146 | 0.000848519 | 5.69476e-06 | 0 | 80 | 933.429ms | 4390 |
| Jsonifier (two-stage) | 3(Loss) | true | 1924.74 | 2175.17 | 0.0506673 | 0.0795111 | 388.678 | 2.74045 | 13.3918 | 2.05171 | 0.0028004 | 2.13554e-05 | 2.13554e-06 | 320 | 957.029ms | 4390 |
| simdjson (reflection) | 4(Loss) | true | 1557.79 | 2687.54 | 0.0910392 | 0.0656816 | 3831.31 | 3.3589 | 13.0314 | 2.02255 | 0.00384254 | 2.42027e-05 | 2.13554e-06 | 640 | 1009.8ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 1381.22 | 3031.1 | 0.117655 | 0.349581 | 381.541 | 3.78432 | 15.446 | 2.66105 | 0.00320425 | 7.59301e-05 | 3.03721e-05 | 30 | 1045.6ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11452 | 365.582 | 0.257785 | 0.277678 | 1136.83 | 0.501944 | 1.98793 | 0.26082 | 0.000227968 | 2.86518e-05 | 8.36418e-06 | 1280 | 757.069ms | 4390 |
| simdjson (reflection) | 2(Loss) | true | 8798.16 | 475.853 | 0.150849 | 0.620482 | 164.884 | 0.640556 | 2.23804 | 0.32164 | 0.000228502 | 9.96583e-06 | 0 | 320 | 764.847ms | 4390 |
| Glaze | 3(Loss) | true | 3755.71 | 1114.74 | 0.210708 | 0.191967 | 26978.4 | 1.42631 | 4.76948 | 0.759681 | 0.000229933 | 3.01857e-05 | 1.33693e-05 | 4890 | 828.523ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12937.7 | 323.6 | 0.199719 | 0.0927931 | 16.7077 | 0.450074 | 1.86674 | 0.232346 | 0.00022779 | 0 | 0 | 40 | 749.691ms | 4390 |
| simdjson (reflection) | 2(Loss) | true | 10801.4 | 387.6 | 0.237826 | 0.0773395 | 33.9897 | 0.530063 | 2.08633 | 0.281777 | 0.00022779 | 1.13895e-05 | 0 | 40 | 755.738ms | 4390 |
| Glaze | 3(Loss) | true | 4025.76 | 1039.96 | 0.593486 | 0.261345 | 48760 | 1.33355 | 4.36173 | 0.666287 | 0.000229214 | 2.36688e-05 | 9.25399e-06 | 1280 | 821.81ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4531.37 | 1973.7 | 0.054653 | 0.0834674 | 5689.82 | 1.14957 | 5.29292 | 0.9807 | 0.00102239 | 2.39433e-05 | 9.24585e-06 | 4890 | 917.627ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 3087.41 | 2896.78 | 0.0894157 | 0.106914 | 1073.44 | 1.69318 | 8.05129 | 1.22606 | 0.00193072 | 1.93271e-05 | 7.99744e-06 | 160 | 1010.87ms | 9378 |
| simdjson (reflection) | 3(Loss) | true | 2905.22 | 3078.45 | 0.0498483 | 0.0785975 | 6028.42 | 1.78528 | 7.04415 | 1.04681 | 0.0015685 | 2.10349e-05 | 8.62224e-06 | 2560 | 1032.51ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 2493.29 | 3587.05 | 0.0986866 | 0.0457165 | 8019.94 | 2.08827 | 8.4984 | 1.40744 | 0.000926537 | 1.56617e-05 | 1.99936e-06 | 640 | 1084.1ms | 9378 |
| Glaze | 5(Loss) | true | 2375 | 3765.7 | 0.0328348 | 0.149761 | 7475.99 | 2.1976 | 9.29985 | 1.82864 | 0.00360494 | 3.24695e-05 | 1.81864e-05 | 4890 | 1097.81ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5073 | 1762.97 | 0.0727517 | 0.0214177 | 8044.27 | 1.02804 | 4.88622 | 0.881212 | 0.00104938 | 1.87534e-05 | 6.89077e-06 | 4890 | 916.838ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 3360.53 | 2661.36 | 0.0470928 | 0.0668854 | 251.325 | 1.55874 | 7.64481 | 1.12657 | 0.00161948 | 1.99936e-05 | 9.9968e-06 | 160 | 1010.81ms | 9378 |
| simdjson (reflection) | 3(Loss) | true | 3056.12 | 2926.44 | 0.133896 | 0.199928 | 1228.3 | 1.71275 | 6.77127 | 0.974302 | 0.00190606 | 2.53252e-05 | 9.33035e-06 | 80 | 1037.17ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 2746.55 | 3256.29 | 0.0758924 | 0.18508 | 7817.24 | 1.88921 | 7.87396 | 1.26765 | 0.00122461 | 2.78244e-05 | 8.33067e-06 | 1280 | 1069.85ms | 9378 |
| Glaze | 5(Loss) | true | 2602.14 | 3437 | 0.105662 | 0.0223113 | 527.538 | 2.00487 | 8.69652 | 1.68906 | 0.00383077 | 5.33163e-06 | 0 | 40 | 1082.85ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17065.1 | 643.845 | 0.124967 | 0.0859361 | 3165.64 | 0.322156 | 1.24651 | 0.230102 | 8.71353e-05 | 1.75016e-05 | 5.60903e-06 | 4890 | 785.681ms | 11521 |
| Glaze | 2(Loss) | true | 5563.74 | 1974.8 | 0.0877575 | 0.259815 | 14686.7 | 0.946681 | 3.89063 | 0.661141 | 0.000303207 | 2.42644e-05 | 8.5733e-06 | 4890 | 926.838ms | 11521 |
| simdjson (reflection) | 3(Loss) | true | 515.723 | 21304.6 | 0.246364 | 0.0949147 | 1.34714e+07 | 9.85283 | 36.9333 | 6.86691 | 0.0133204 | 0.000152846 | 8.85198e-05 | 4890 | 2874.55ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19821.9 | 554.3 | 0.185375 | 0.108362 | 84.4658 | 0.280339 | 1.19217 | 0.216735 | 8.6798e-05 | 2.82094e-05 | 0 | 80 | 776.582ms | 11521 |
| Glaze | 2(Loss) | true | 7362.93 | 1492.24 | 0.0947172 | 0.0942025 | 9768.89 | 0.720294 | 3.61861 | 0.601077 | 0.000313698 | 1.54248e-05 | 5.57353e-06 | 4890 | 868.66ms | 11521 |
| simdjson (reflection) | 3(Loss) | true | 513.296 | 21405.4 | 0.281648 | 0.0374156 | 1.77733e+07 | 9.90657 | 36.9555 | 6.87289 | 0.0139205 | 0.000260785 | 0.000155562 | 4890 | 2871.6ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3230.03 | 1296.16 | 0.0887477 | 0.117613 | 1693.72 | 1.64737 | 6.6082 | 1.00342 | 0.000229036 | 1.08556e-05 | 3.02534e-06 | 1280 | 847.141ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2903.52 | 1441.91 | 0.157137 | 0.00487609 | 3285.62 | 1.8247 | 8.59567 | 1.27836 | 0.00142725 | 3.13212e-05 | 1.49487e-05 | 640 | 857.693ms | 4390 |
| Glaze | 3(Loss) | true | 2608.08 | 1605.25 | 0.0615462 | 0.228049 | 4773.09 | 2.02466 | 9.10638 | 1.56765 | 0.00104402 | 9.5495e-06 | 4.75146e-06 | 4890 | 874.691ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 2339.4 | 1789.62 | 0.0365209 | 0.0521837 | 136.695 | 2.25569 | 9.9 | 1.57882 | 0.00183727 | 1.13895e-05 | 7.11845e-07 | 320 | 894.335ms | 4390 |
| simdjson (reflection) | 5(Loss) | true | 2250.33 | 1860.45 | 0.0933509 | 0.0845469 | 14749.7 | 2.34 | 8.44852 | 1.24738 | 0.0029166 | 2.79032e-05 | 1.48599e-05 | 4890 | 900.8ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3295.29 | 1270.49 | 0.0757186 | 0.37236 | 4525.4 | 1.60916 | 6.4385 | 0.958315 | 0.000333021 | 7.6396e-06 | 1.53724e-06 | 4890 | 843.396ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 3049.47 | 1372.91 | 0.106571 | 0.184712 | 342.513 | 1.77471 | 8.4303 | 1.23326 | 0.00145074 | 9.96583e-06 | 2.84738e-06 | 160 | 858.934ms | 4390 |
| Glaze | 3(Loss) | true | 2710.57 | 1544.56 | 0.15502 | 0.247435 | 917.28 | 1.95599 | 8.82187 | 1.49818 | 0.00176965 | 2.84738e-06 | 0 | 160 | 876.48ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 2464.37 | 1698.86 | 0.060532 | 0.0242868 | 84.6011 | 2.14253 | 9.58998 | 1.50888 | 0.00136674 | 0 | 0 | 80 | 888.065ms | 4390 |
| simdjson (reflection) | 5(Loss) | true | 2318.3 | 1805.9 | 0.0491207 | 0.331795 | 3847.92 | 2.2745 | 8.28109 | 1.20205 | 0.00288823 | 1.89127e-05 | 9.22342e-06 | 4890 | 902.532ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4943.78 | 1809.05 | 0.0512305 | 0.0278393 | 4200.17 | 1.06896 | 4.9759 | 0.68874 | 0.0016129 | 1.81864e-05 | 6.6291e-06 | 4890 | 898.112ms | 9378 |
| Jsonifier | 2(Loss) | true | 4647.21 | 1924.5 | 0.132389 | 0.263967 | 194.741 | 1.13428 | 4.40637 | 0.725226 | 0.00170612 | 3.55442e-06 | 3.55442e-06 | 30 | 908.525ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 4357.69 | 2052.36 | 0.0783304 | 0.327249 | 12638 | 1.1972 | 5.31958 | 0.769461 | 0.000973322 | 1.48937e-05 | 5.64782e-06 | 4890 | 929.27ms | 9378 |
| simdjson (reflection) | 4(Loss) | true | 4319.65 | 2070.44 | 0.0813969 | 0.113026 | 227.211 | 1.2206 | 4.64012 | 0.614311 | 0.00146753 | 0 | 0 | 80 | 921.597ms | 9378 |
| Glaze | 5(Loss) | true | 3445.81 | 2595.49 | 0.0866153 | 0.260715 | 6468.99 | 1.51071 | 6.87535 | 1.19109 | 0.00293539 | 8.99712e-06 | 3.16565e-06 | 1280 | 988.12ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5062.21 | 1766.73 | 0.056156 | 0.22894 | 4813.28 | 1.04037 | 4.89849 | 0.667627 | 0.00160073 | 1.1034e-05 | 3.66345e-06 | 4890 | 897.456ms | 9378 |
| Jsonifier | 2(Loss) | true | 4797.95 | 1864.04 | 0.0718123 | 0.42773 | 8762.26 | 1.10097 | 4.32907 | 0.704095 | 0.00169875 | 1.2604e-05 | 5.08086e-06 | 4890 | 905.478ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 4650.68 | 1923.06 | 0.0462945 | 0.0364135 | 126.814 | 1.13304 | 5.17445 | 0.736724 | 0.000642461 | 7.33099e-06 | 0 | 160 | 918.727ms | 9378 |
| simdjson (reflection) | 4(Loss) | true | 4509.74 | 1983.17 | 0.0393971 | 0.0206382 | 195.342 | 1.19142 | 4.56174 | 0.59309 | 0.00136923 | 1.16629e-05 | 0 | 320 | 919.175ms | 9378 |
| Glaze | 5(Loss) | true | 3652.72 | 2448.47 | 0.111103 | 0.0287725 | 4736.09 | 1.43825 | 6.74056 | 1.15856 | 0.00237074 | 1.11631e-05 | 1.83275e-06 | 640 | 964.896ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3250.57 | 1369.83 | 0.0760211 | 0.10392 | 86.7538 | 1.66467 | 6.53716 | 1.38574 | 0.000642536 | 6.42536e-05 | 4.28357e-05 | 80 | 859.451ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 2320.54 | 1918.83 | 0.0683097 | 0.0937195 | 274.887 | 2.27086 | 9.21653 | 1.68087 | 0.000639859 | 2.27565e-05 | 0 | 160 | 910.051ms | 4669 |
| Glaze | 3(Loss) | true | 2078.88 | 2141.88 | 0.120622 | 0.0210052 | 533.984 | 2.5353 | 9.5997 | 1.8278 | 0.0010227 | 6.96081e-05 | 2.94496e-05 | 80 | 930.598ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 1788.5 | 2489.63 | 0.0687181 | 0.0239059 | 7492.95 | 2.93819 | 12.2885 | 1.78497 | 0.000970581 | 0.000148252 | 7.37076e-05 | 2560 | 973.267ms | 4669 |
| simdjson (ondemand) | 5(Loss) | true | 1524.06 | 2921.6 | 0.0778164 | 0.175963 | 826.996 | 3.44056 | 13.2819 | 2.30392 | 0.00112979 | 2.00792e-05 | 1.33862e-06 | 160 | 1014.11ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3393.76 | 1312.03 | 0.0690844 | 0.175263 | 4017.48 | 1.57034 | 6.26622 | 1.3142 | 0.00064512 | 2.18997e-05 | 6.70129e-06 | 4890 | 852.143ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 2418.54 | 1841.07 | 0.134717 | 0.0280996 | 3936.99 | 2.17881 | 8.94367 | 1.60934 | 0.000646552 | 2.7107e-05 | 1.17129e-05 | 640 | 908.576ms | 4669 |
| Glaze | 3(Loss) | true | 2319.73 | 1919.49 | 0.0556336 | 0.0688618 | 5576.45 | 2.27812 | 8.89184 | 1.66288 | 0.00100638 | 2.47904e-05 | 9.24165e-06 | 4890 | 913.572ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 1838.28 | 2422.21 | 0.0340853 | 0.0592116 | 3333.25 | 2.84989 | 12.0203 | 1.71386 | 0.000949043 | 6.27644e-05 | 2.42648e-05 | 4890 | 972.553ms | 4669 |
| simdjson (ondemand) | 5(Loss) | true | 1658.31 | 2685.09 | 0.0434164 | 0.375168 | 6645.58 | 3.16692 | 12.5417 | 2.13857 | 0.00142011 | 4.61645e-05 | 2.11989e-05 | 4890 | 992.455ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14881.6 | 299.209 | 0.118343 | 0.0616587 | 40.1222 | 0.396564 | 1.34033 | 0.179053 | 0.000214179 | 8.0317e-06 | 6.69308e-07 | 320 | 744.118ms | 4669 |
| simdjson (reflection) | 2(Loss) | true | 11845.2 | 375.909 | 0.151807 | 0.232477 | 104.208 | 0.481467 | 1.42772 | 0.18805 | 0.000215517 | 3.94892e-05 | 8.70101e-06 | 320 | 759.511ms | 4669 |
| Glaze | 3(Loss) | true | 3763.12 | 1183.25 | 0.118529 | 0.298304 | 5035.44 | 1.42594 | 3.46434 | 0.500322 | 0.000215685 | 6.18273e-05 | 1.53941e-05 | 2560 | 837.061ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17004.5 | 261.854 | 0.061765 | 0.155796 | 33.4822 | 0.357323 | 1.23517 | 0.154637 | 0.000214346 | 8.86833e-06 | 2.17525e-06 | 1280 | 745.111ms | 4669 |
| simdjson (reflection) | 2(Loss) | true | 13403.7 | 332.2 | 0.161624 | 0.0100351 | 8.64828 | 0.434904 | 1.32127 | 0.163418 | 0.000214179 | 3.56964e-05 | 7.13929e-06 | 30 | 754.424ms | 4669 |
| Glaze | 3(Loss) | true | 4656.16 | 956.304 | 0.131694 | 0.0231551 | 4060.37 | 1.15641 | 2.95931 | 0.386379 | 0.000215015 | 2.50154e-05 | 1.11272e-05 | 2560 | 810.782ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4065.98 | 1860.45 | 0.0586091 | 0.292735 | 5813.98 | 1.28396 | 5.02408 | 1.0377 | 0.00065485 | 1.70674e-05 | 6.90945e-06 | 4890 | 907.416ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 3476.25 | 2176.06 | 0.0697777 | 0.51067 | 2951.12 | 1.5218 | 6.21596 | 1.04778 | 0.000461639 | 1.73348e-05 | 5.31865e-06 | 1280 | 943.251ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 2834.28 | 2668.94 | 0.0470284 | 0.331252 | 7703.86 | 1.83786 | 7.80005 | 1.07426 | 0.000466465 | 4.22817e-05 | 2.19659e-05 | 4890 | 992.349ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 2441.12 | 3098.8 | 0.101087 | 0.0678141 | 294.372 | 2.14075 | 8.38477 | 1.37973 | 0.000949739 | 5.88334e-05 | 8.40477e-06 | 30 | 1032.99ms | 7932 |
| Glaze | 5(Loss) | true | 2347.92 | 3221.81 | 0.0424174 | 0.160036 | 9132.64 | 2.21527 | 8.5029 | 1.67045 | 0.0019828 | 2.5369e-05 | 9.30713e-06 | 4890 | 1049.34ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4276.65 | 1768.8 | 0.0682514 | 0.0175821 | 1865.49 | 1.23348 | 4.86473 | 0.995588 | 0.000643261 | 1.85168e-05 | 8.86441e-06 | 1280 | 902.603ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 3601.08 | 2100.63 | 0.0530956 | 0.00783468 | 6083.12 | 1.45414 | 6.05537 | 1.00568 | 0.00044633 | 2.02901e-05 | 8.06961e-06 | 4890 | 938.169ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 2931.66 | 2580.29 | 0.121806 | 0.105113 | 6322.02 | 1.78569 | 7.64221 | 1.0324 | 0.000460555 | 6.57936e-05 | 4.07763e-05 | 640 | 985.94ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 2662.53 | 2841.12 | 0.0584287 | 0.00307968 | 1763.64 | 1.96453 | 7.94907 | 1.2824 | 0.000829512 | 1.5365e-05 | 2.36384e-06 | 640 | 1010.57ms | 7932 |
| Glaze | 5(Loss) | true | 2513.77 | 3009.24 | 0.0385467 | 0.0685958 | 6579.54 | 2.07335 | 8.08623 | 1.57325 | 0.00211197 | 1.57783e-05 | 7.27039e-06 | 4890 | 1028.11ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13879.9 | 635.487 | 0.144124 | 0.0334277 | 268.432 | 0.398666 | 1.21246 | 0.212672 | 0.00010812 | 2.09482e-05 | 4.73024e-06 | 320 | 782.83ms | 9249 |
| Glaze | 2(Loss) | true | 2767.88 | 3186.74 | 0.130984 | 0.0497542 | 44603.5 | 1.89232 | 3.80917 | 0.629907 | 0.00032871 | 4.58242e-05 | 1.75272e-05 | 2560 | 1043.31ms | 9249 |
| simdjson (reflection) | 3(Loss) | true | 511.955 | 17229.1 | 0.0981884 | 0.423567 | 732633 | 9.95827 | 39.5924 | 8.1092 | 0.013522 | 0.000155845 | 8.90721e-05 | 2560 | 2442.16ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16680.7 | 528.788 | 0.109754 | 0.165747 | 53.8917 | 0.334356 | 1.12401 | 0.190507 | 0.00010812 | 6.75749e-06 | 6.75749e-07 | 160 | 771.948ms | 9249 |
| Glaze | 2(Loss) | true | 3622.87 | 2434.68 | 0.205567 | 0.032054 | 122490 | 1.44309 | 3.52611 | 0.566224 | 0.000347133 | 1.43718e-05 | 8.71149e-06 | 4890 | 966.824ms | 9249 |
| simdjson (reflection) | 3(Loss) | true | 515.338 | 17116 | 0.0985769 | 0.1643 | 728777 | 9.95231 | 39.5733 | 8.10412 | 0.013247 | 0.000146722 | 9.05926e-05 | 2560 | 2444.73ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8034.47 | 554.2 | 0.141726 | 0.0240645 | 24.6769 | 0.69079 | 2.66631 | 0.513172 | 0.000214179 | 0 | 0 | 40 | 771.437ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 4958.72 | 897.954 | 0.0970638 | 0.165207 | 1944.75 | 1.09158 | 4.93789 | 0.492825 | 0.000264711 | 1.29678e-05 | 4.85248e-06 | 2560 | 805.57ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 4387.46 | 1014.87 | 0.106704 | 0.120233 | 3002.1 | 1.22426 | 5.39259 | 0.676376 | 0.00170941 | 1.61471e-05 | 5.2708e-06 | 2560 | 818.075ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 4278.55 | 1040.7 | 0.0713864 | 0.228452 | 2698.95 | 1.258 | 5.17327 | 0.639752 | 0.00182398 | 2.00601e-05 | 5.78151e-06 | 4890 | 818.144ms | 4669 |
| Glaze | 5(Loss) | true | 3915.75 | 1137.13 | 0.0617481 | 0.0521982 | 2410.88 | 1.3627 | 6.28057 | 1.14457 | 0.00098855 | 1.40596e-05 | 8.27807e-06 | 4890 | 829.621ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8322.72 | 535.006 | 0.0382899 | 0.19122 | 26.8576 | 0.667711 | 2.59542 | 0.494967 | 0.000214513 | 7.36239e-06 | 1.67327e-06 | 640 | 772.096ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 5061.88 | 879.655 | 0.0902787 | 0.0122547 | 403.622 | 1.05974 | 4.86592 | 0.47462 | 0.000254337 | 1.90753e-05 | 8.0317e-06 | 640 | 805.541ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 4731.75 | 941.027 | 0.109317 | 0.0429403 | 1354.54 | 1.12577 | 5.11994 | 0.618334 | 0.00133192 | 1.22149e-05 | 4.85248e-06 | 1280 | 809.423ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 4374.23 | 1017.94 | 0.111396 | 0.0440344 | 3291.72 | 1.22608 | 5.09874 | 0.621118 | 0.00172958 | 2.54337e-05 | 1.11272e-05 | 2560 | 815.42ms | 4669 |
| Glaze | 5(Loss) | true | 4170.8 | 1067.59 | 0.141493 | 0.346232 | 2920.71 | 1.27997 | 6.04348 | 1.08717 | 0.000990409 | 4.85248e-06 | 1.67327e-07 | 1280 | 821.498ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9530.77 | 793.697 | 0.0952008 | 0.034266 | 182.701 | 0.570641 | 2.19995 | 0.3941 | 0.000252931 | 3.15179e-06 | 3.93974e-07 | 320 | 799.189ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 7109 | 1064.08 | 0.0791907 | 0.216268 | 908.88 | 0.752753 | 3.54072 | 0.31291 | 0.000150104 | 6.40207e-06 | 6.89454e-07 | 1280 | 826.081ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 6373.9 | 1186.8 | 0.183692 | 0.0589474 | 142.579 | 0.837901 | 3.74092 | 0.42171 | 0.00129013 | 0 | 0 | 30 | 837.317ms | 7932 |
| simdjson (reflection) | 4(Loss) | true | 6313.6 | 1198.14 | 0.0800309 | 0.0629644 | 4496.1 | 0.838723 | 3.61183 | 0.400151 | 0.0009707 | 1.27876e-05 | 6.31647e-06 | 4890 | 837.367ms | 7932 |
| Glaze | 5(Loss) | true | 4825.46 | 1567.63 | 0.0815737 | 0.220513 | 2093.14 | 1.09223 | 4.97554 | 0.942385 | 0.000589877 | 3.0533e-06 | 2.9548e-07 | 1280 | 875.696ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9651.81 | 783.744 | 0.0741257 | 0.182151 | 108.003 | 0.563479 | 2.15809 | 0.383384 | 0.000255295 | 1.02433e-05 | 2.36384e-06 | 320 | 799.06ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 7260.74 | 1041.84 | 0.0464413 | 0.0553373 | 1144.78 | 0.737222 | 3.49836 | 0.302194 | 0.000166445 | 9.82276e-06 | 3.66098e-06 | 4890 | 823.117ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 6863.55 | 1102.13 | 0.185475 | 0.0332577 | 125.361 | 0.778833 | 3.58043 | 0.387544 | 0.00103379 | 4.20239e-06 | 4.20239e-06 | 30 | 828.175ms | 7932 |
| simdjson (reflection) | 4(Loss) | true | 6488.23 | 1165.89 | 0.137263 | 0.00321633 | 204.886 | 0.828344 | 3.56795 | 0.389183 | 0.00108106 | 3.15179e-06 | 0 | 80 | 835.655ms | 7932 |
| Glaze | 5(Loss) | true | 5081.83 | 1488.55 | 0.0597931 | 0.173878 | 3873.8 | 1.04654 | 4.83447 | 0.908472 | 0.000812453 | 5.1563e-06 | 1.70158e-06 | 4890 | 867.759ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 959.991 | 4573.71 | 0.291563 | 0.143414 | 28452.5 | 5.39874 | 21.7661 | 4.3712 | 0.00594049 | 6.51607e-05 | 1.90052e-05 | 160 | 1180.33ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 827.665 | 5304.94 | 0.0620419 | 0.198442 | 52971.4 | 6.25819 | 25.8564 | 4.79757 | 0.0058479 | 9.88293e-05 | 4.05978e-05 | 4890 | 1260.38ms | 4604 |
| simdjson (reflection) | 3(Loss) | true | 677.355 | 6482.15 | 0.031094 | 0.00447999 | 19865.5 | 7.61358 | 27.6942 | 5.33819 | 0.00590133 | 0.000140049 | 7.36889e-05 | 4890 | 1377.11ms | 4604 |
| Glaze | 4(Loss) | true | 656.673 | 6686.31 | 0.0356461 | 0.151763 | 27778.4 | 7.84814 | 33.2076 | 6.79464 | 0.00567138 | 0.00011402 | 4.51284e-05 | 4890 | 1392.8ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 564.43 | 7779.03 | 0.0789762 | 0.0928986 | 1132.31 | 9.18641 | 34.9844 | 6.90052 | 0.00713872 | 0.000101361 | 7.24008e-06 | 30 | 1511.07ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1174.52 | 3738.3 | 0.0866778 | 0.164993 | 3359.81 | 4.43468 | 17.6768 | 3.44396 | 0.00589908 | 0.000104529 | 3.46166e-05 | 320 | 1186.67ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 987.099 | 4448.1 | 0.0488194 | 0.178819 | 12071.9 | 5.25464 | 21.7878 | 3.87489 | 0.00447683 | 7.26271e-05 | 1.71386e-05 | 2560 | 1261.3ms | 4604 |
| simdjson (reflection) | 3(Loss) | true | 767.433 | 5721.3 | 0.0603609 | 0.141037 | 30531 | 6.74291 | 25.485 | 4.80764 | 0.00225678 | 0.00013957 | 5.77792e-05 | 2560 | 1390.4ms | 4604 |
| Glaze | 4(Loss) | true | 763.287 | 5752.38 | 0.0434046 | 0.126868 | 15959 | 6.7732 | 28.9603 | 5.81625 | 0.00408561 | 8.15358e-05 | 3.50409e-05 | 2560 | 1388.05ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 613.149 | 7160.93 | 0.055465 | 0.30279 | 20192.4 | 8.42406 | 32.4814 | 6.31929 | 0.00736011 | 0.000159847 | 6.87242e-05 | 1280 | 1542.9ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2406.8 | 1948.71 | 0.162001 | 0.125566 | 3189.2 | 2.18883 | 4.9575 | 0.692558 | 0.000655754 | 0.000149324 | 5.71879e-05 | 320 | 913.979ms | 4918 |
| simdjson (reflection) | 2(Loss) | true | 1898.13 | 2470.95 | 0.114899 | 0.0331989 | 39415.7 | 2.75243 | 9.4146 | 0.810086 | 0.000514283 | 5.25177e-05 | 1.7298e-05 | 4890 | 967.889ms | 4918 |
| Glaze | 3(Loss) | true | 1149.29 | 3820.38 | 0.063871 | 0.0825355 | 29115.9 | 4.5232 | 12.7391 | 1.0821 | 0.000730893 | 9.79854e-05 | 3.65113e-05 | 4890 | 1107.9ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2595.98 | 1806.7 | 0.081071 | 0.273587 | 10490.9 | 2.04619 | 4.83062 | 0.661245 | 0.000876585 | 0.000108944 | 4.94407e-05 | 4890 | 901.878ms | 4918 |
| simdjson (reflection) | 2(Loss) | true | 1961.77 | 2390.79 | 0.0853694 | 0.318752 | 20370.2 | 2.65912 | 9.28813 | 0.781009 | 0.000718907 | 3.58019e-05 | 1.4512e-05 | 4890 | 962.035ms | 4918 |
| Glaze | 3(Loss) | true | 1261.7 | 3480.01 | 0.0814211 | 0.228903 | 20552.9 | 4.12787 | 12.2422 | 0.969592 | 0.00072398 | 6.25305e-05 | 1.90052e-05 | 2560 | 1072.13ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2875.51 | 6051.02 | 0.0918444 | 0.052185 | 19767.1 | 1.80469 | 7.54333 | 1.27366 | 0.0017623 | 1.97828e-05 | 8.39271e-06 | 640 | 1334.23ms | 18245 |
| Jsonifier | 2(Loss) | true | 2673.64 | 6507.9 | 0.123522 | 0.00204875 | 2584.81 | 1.93987 | 7.66802 | 1.66385 | 0.00260482 | 1.09619e-05 | 0 | 40 | 1381.79ms | 18245 |
| simdjson (reflection) | 3(Loss) | true | 2457.76 | 7079.53 | 0.0615 | 0.133724 | 24264.4 | 2.10655 | 7.96114 | 1.37928 | 0.0013973 | 1.94403e-05 | 5.35249e-06 | 1280 | 1441.97ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 2072.41 | 8395.94 | 0.0560931 | 0.0557576 | 56780.3 | 2.49268 | 9.69241 | 1.74881 | 0.00197935 | 3.95656e-05 | 2.03181e-05 | 2560 | 1571.14ms | 18245 |
| Glaze | 5(Loss) | true | 1818.18 | 9569.89 | 0.0431935 | 0.0342146 | 83552.5 | 2.81376 | 12.0455 | 2.37375 | 0.00344018 | 4.40045e-05 | 1.98278e-05 | 4890 | 1692.51ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3323.6 | 5235.22 | 0.236647 | 0.20858 | 49115.9 | 1.55826 | 6.53565 | 1.0444 | 0.00136579 | 1.78131e-05 | 2.91176e-06 | 320 | 1334.07ms | 18245 |
| Jsonifier | 2(Loss) | true | 3054.68 | 5696.12 | 0.0523016 | 0.0376092 | 43400.6 | 1.68482 | 6.66107 | 1.43475 | 0.00222456 | 2.96577e-05 | 1.04463e-05 | 4890 | 1383.55ms | 18245 |
| simdjson (reflection) | 3(Loss) | true | 2764.98 | 6292.91 | 0.0726991 | 0.0184021 | 13395 | 1.87516 | 7.39896 | 1.24412 | 0.000578926 | 2.51781e-05 | 8.05015e-06 | 640 | 1458.55ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 2291.06 | 7594.64 | 0.106072 | 0.179327 | 10383.2 | 2.26221 | 9.1128 | 1.61414 | 0.00115443 | 2.15813e-05 | 7.53631e-06 | 160 | 1589.19ms | 18245 |
| Glaze | 5(Loss) | true | 2011.2 | 8651.44 | 0.0759734 | 0.0344567 | 55298 | 2.55549 | 10.9812 | 2.12987 | 0.00361644 | 2.84324e-05 | 1.28888e-05 | 1280 | 1698.11ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8170.81 | 2905.44 | 0.0992847 | 0.169799 | 21302.4 | 0.644775 | 1.68063 | 0.312176 | 0.000216112 | 2.87637e-05 | 6.9987e-06 | 2560 | 1014.1ms | 24893 |
| Glaze | 2(Loss) | true | 3239.91 | 7234.88 | 0.290013 | 0.0769979 | 140880 | 1.5995 | 3.93417 | 0.481183 | 0.000319887 | 1.8944e-05 | 5.97563e-06 | 320 | 1452.15ms | 24579 |
| simdjson (reflection) | 3(Loss) | true | 538.708 | 44068.1 | 0.12288 | 0.485123 | 1.43391e+07 | 9.51747 | 34.6184 | 5.49874 | 0.00850085 | 0.000171088 | 0.000104077 | 4890 | 5126.79ms | 24893 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8315.49 | 2854.89 | 0.116919 | 0.0979817 | 14261.4 | 0.627249 | 1.6577 | 0.306512 | 0.000237925 | 1.83912e-05 | 9.69776e-06 | 1280 | 1013.66ms | 24893 |
| Glaze | 2(Loss) | true | 3897.64 | 6013.99 | 0.173808 | 0.134155 | 139855 | 1.33327 | 3.76976 | 0.442492 | 0.000344107 | 1.79587e-05 | 7.05633e-06 | 1280 | 1326.46ms | 24579 |
| simdjson (reflection) | 3(Loss) | true | 521.387 | 45532.1 | 0.125078 | 0.195937 | 1.586e+07 | 9.83445 | 34.6203 | 5.49922 | 0.00828356 | 0.000166069 | 0.000103182 | 4890 | 5244.94ms | 24893 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11665.8 | 376.374 | 0.458908 | 0.152536 | 14588.1 | 0.490685 | 1.70287 | 0.2298 | 0.000431429 | 2.03433e-05 | 4.84153e-06 | 4890 | 753.709ms | 4604 |
| Glaze | 2(Loss) | true | 6917.37 | 634.737 | 0.133818 | 0.0216578 | 230.871 | 0.796751 | 3.1199 | 0.491964 | 0.000230778 | 1.62902e-05 | 7.46633e-06 | 320 | 775.807ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 4231.42 | 1037.65 | 0.0633726 | 0.00742697 | 2114.51 | 1.26946 | 5.84427 | 0.437446 | 0.000481621 | 2.28751e-05 | 1.09712e-05 | 4890 | 818.269ms | 4604 |
| simdjson (reflection) | 4(Loss) | true | 3966.98 | 1106.82 | 0.0788323 | 0.397923 | 243.618 | 1.37325 | 6.87511 | 0.943745 | 0.000717447 | 4.07255e-06 | 0 | 320 | 822.867ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 3890.49 | 1128.58 | 0.0574142 | 0.145387 | 2053.1 | 1.37718 | 6.89509 | 0.952216 | 0.000456036 | 1.49243e-05 | 6.35173e-06 | 4890 | 824.599ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12083.6 | 363.363 | 0.098038 | 0.390638 | 81.2174 | 0.484513 | 1.6351 | 0.212424 | 0.000407255 | 1.05207e-05 | 4.7513e-06 | 640 | 751.713ms | 4604 |
| Glaze | 2(Loss) | true | 7087.34 | 619.516 | 0.0927948 | 0.295224 | 105.755 | 0.791108 | 3.04322 | 0.473719 | 0.000347524 | 9.50261e-06 | 6.78758e-07 | 320 | 777.157ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 4329.85 | 1014.06 | 0.0558645 | 0.189269 | 1569.3 | 1.24212 | 5.77368 | 0.42007 | 0.000480688 | 1.59904e-05 | 3.509e-06 | 4890 | 817.459ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 4056.84 | 1082.3 | 0.0723467 | 0.0853932 | 49.0481 | 1.34363 | 6.81494 | 0.933319 | 0.000434405 | 0 | 0 | 80 | 823.224ms | 4604 |
| simdjson (reflection) | 5(Loss) | true | 3976.92 | 1104.05 | 0.0971435 | 0.0951949 | 92.0228 | 1.34551 | 6.80083 | 0.925934 | 0.000651607 | 4.61555e-05 | 3.52954e-05 | 80 | 825.48ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20288.1 | 857.633 | 0.156783 | 0.0427716 | 54.2402 | 0.266853 | 1.14799 | 0.124911 | 5.48095e-05 | 0 | 0 | 30 | 801.765ms | 18245 |
| Glaze | 2(Loss) | true | 12028.2 | 1446.59 | 0.041249 | 0.225788 | 1741.11 | 0.442517 | 1.77194 | 0.226144 | 0.000350478 | 4.00143e-06 | 1.0536e-06 | 4890 | 856.168ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 11016.5 | 1579.42 | 0.0695317 | 0.40681 | 3087.47 | 0.481547 | 2.3276 | 0.143272 | 0.000110283 | 1.46872e-05 | 6.08043e-06 | 2560 | 875.453ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 10008.8 | 1738.45 | 0.130343 | 0.068022 | 205.382 | 0.527602 | 2.73609 | 0.277227 | 0.000141135 | 1.91833e-05 | 1.09619e-05 | 40 | 891.003ms | 18245 |
| simdjson (reflection) | 5(Loss) | true | 9687.4 | 1796.13 | 0.0844005 | 0.131958 | 11237.6 | 0.540255 | 2.73105 | 0.275089 | 0.000184413 | 8.35033e-06 | 1.5804e-06 | 4890 | 898.195ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20186 | 861.972 | 0.126198 | 0.0811433 | 757.308 | 0.267696 | 1.13061 | 0.120526 | 5.48095e-05 | 8.90655e-06 | 5.05275e-06 | 640 | 801.898ms | 18245 |
| Glaze | 2(Loss) | true | 12226.7 | 1423.1 | 0.183312 | 0.140341 | 204.162 | 0.43445 | 1.75325 | 0.22154 | 0.000376359 | 1.64429e-05 | 0 | 30 | 857.832ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 11189.8 | 1554.97 | 0.0644636 | 0.123643 | 160.767 | 0.47335 | 2.30978 | 0.138887 | 0.000109619 | 8.90655e-06 | 6.85119e-07 | 160 | 876.175ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 10178.2 | 1709.52 | 0.108343 | 0.0328233 | 2195.48 | 0.518284 | 2.71587 | 0.272458 | 0.000132999 | 8.30707e-06 | 2.141e-06 | 640 | 888.261ms | 18245 |
| simdjson (reflection) | 5(Loss) | true | 9604.31 | 1811.66 | 0.217991 | 0.194173 | 9981.89 | 0.540794 | 2.7123 | 0.270595 | 0.00019406 | 1.13045e-05 | 6.76555e-06 | 640 | 897.118ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1182.77 | 982.888 | 0.0652259 | 0.129888 | 65.7608 | 4.54945 | 18.0295 | 3.59885 | 0.0029276 | 5.63987e-05 | 5.12715e-06 | 160 | 814.14ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 994.945 | 1168.44 | 0.0547467 | 0.0111649 | 1047.53 | 5.38078 | 20.9016 | 3.86464 | 0.00249244 | 7.5946e-05 | 3.30061e-05 | 2560 | 830.005ms | 1219 |
| Glaze | 3(Loss) | true | 820.325 | 1417.16 | 0.479478 | 0.209926 | 14774.9 | 6.42895 | 27.2002 | 5.21001 | 0.00309167 | 0.000182014 | 0.000105107 | 320 | 856.66ms | 1219 |
| simdjson (reflection) | 4(Loss) | true | 740.684 | 1569.53 | 0.0741707 | 0.053928 | 433.667 | 7.14958 | 25.9893 | 4.85644 | 0.00579881 | 4.61444e-05 | 2.56358e-06 | 320 | 869.761ms | 1219 |
| simdjson (ondemand) | 5(Loss) | true | 713.718 | 1628.84 | 0.0589226 | 0.0542644 | 4504.29 | 7.4315 | 28.2527 | 4.92535 | 0.00382609 | 0.000106527 | 4.3282e-05 | 4890 | 878.671ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1304.62 | 891.087 | 0.0418402 | 0.187975 | 88.9626 | 4.13403 | 16.5636 | 3.19606 | 0.00325318 | 1.92268e-05 | 6.40894e-06 | 640 | 810.956ms | 1219 |
| Glaze | 2(Loss) | true | 1143.43 | 1016.7 | 0.236507 | 0.189797 | 173.459 | 4.69943 | 20.8064 | 3.75964 | 0.00281652 | 0.000109379 | 5.46896e-05 | 30 | 831.998ms | 1219 |
| Jsonifier (two-stage) | 3(Loss) | true | 1092.46 | 1064.13 | 0.0744397 | 0.22984 | 3068.39 | 4.90396 | 19.4331 | 3.46185 | 0.00318945 | 6.57618e-05 | 2.56672e-05 | 4890 | 828.623ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 943.095 | 1232.67 | 0.0959071 | 0.012389 | 3577.98 | 5.68888 | 21.7006 | 3.44135 | 0.00195601 | 0.000176887 | 0.000116322 | 2560 | 854.1ms | 1219 |
| simdjson (reflection) | 5(Loss) | true | 845.678 | 1374.67 | 0.126246 | 0.094025 | 3855.15 | 6.29516 | 22.9065 | 4.15259 | 0.0053489 | 7.94709e-05 | 3.0122e-05 | 1280 | 870.708ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1915 | 622.999 | 0.587442 | 0.56865 | 34288.3 | 2.86813 | 10.1759 | 1.17986 | 0.0008131 | 4.43395e-05 | 1.4988e-05 | 2560 | 776.806ms | 1251 |
| simdjson (reflection) | 2(Loss) | true | 1625.68 | 733.875 | 0.415688 | 0.0221378 | 1489.02 | 3.39461 | 10.5396 | 0.883293 | 0.00160372 | 2.9976e-05 | 0 | 160 | 790.921ms | 1251 |
| Glaze | 3(Loss) | true | 1282.71 | 878.053 | 0.301145 | 0.478478 | 17899.1 | 4.22662 | 12.6054 | 1.0144 | 0.000932737 | 0.00010485 | 4.79599e-05 | 2560 | 806.31ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2020.21 | 590.556 | 0.235966 | 0.338749 | 621.401 | 2.74341 | 9.92006 | 1.11751 | 0.000806855 | 9.74221e-05 | 5.9952e-05 | 320 | 776.589ms | 1251 |
| simdjson (reflection) | 2(Loss) | true | 1662.43 | 717.652 | 0.239208 | 0.095941 | 14410.8 | 3.29233 | 10.2798 | 0.820144 | 0.00160101 | 4.60981e-05 | 2.14144e-05 | 4890 | 786.746ms | 1251 |
| Glaze | 3(Loss) | true | 1295.72 | 869.235 | 0.265254 | 0.11621 | 25996.1 | 4.18242 | 12.166 | 0.912787 | 0.00101938 | 6.2683e-05 | 3.35926e-05 | 4890 | 802.878ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1656.11 | 1242.11 | 0.191434 | 0.107921 | 3618.62 | 3.20351 | 12.561 | 2.25498 | 0.00241438 | 2.17316e-05 | 5.79509e-06 | 640 | 837.893ms | 2157 |
| Jsonifier | 2(Loss) | true | 1484.25 | 1385.94 | 0.0740976 | 0.00293131 | 337.479 | 3.56452 | 14.3296 | 2.77376 | 0.00234121 | 7.09898e-05 | 2.75267e-05 | 320 | 854.921ms | 2157 |
| simdjson (reflection) | 3(Loss) | true | 1261.37 | 1630.82 | 0.0887999 | 0.150647 | 10255.3 | 4.18273 | 15.191 | 2.75012 | 0.00374839 | 8.7981e-05 | 3.80177e-05 | 4890 | 879.997ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 1248.73 | 1647.33 | 0.0622739 | 0.103594 | 5146.16 | 4.23587 | 16.3528 | 2.76588 | 0.00207959 | 9.20577e-05 | 4.71191e-05 | 4890 | 881.425ms | 2157 |
| Glaze | 5(Loss) | true | 1227.71 | 1675.54 | 0.0808842 | 0.0752922 | 146.935 | 4.30481 | 18.7084 | 3.69866 | 0.00291493 | 0 | 0 | 80 | 882.683ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1817.96 | 1131.53 | 0.0654143 | 0.000552346 | 87.6594 | 2.94722 | 11.7311 | 2.02735 | 0.00207174 | 1.44877e-05 | 5.79509e-06 | 160 | 835.35ms | 2157 |
| Jsonifier | 2(Loss) | true | 1735.5 | 1185.29 | 0.118971 | 0.0680014 | 2545.34 | 3.08006 | 12.5308 | 2.3593 | 0.00171209 | 6.22972e-05 | 3.0062e-05 | 1280 | 850.1ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1614.37 | 1274.23 | 0.079134 | 0.258812 | 4972 | 3.29006 | 12.7673 | 1.95039 | 0.000980021 | 4.95841e-05 | 2.4555e-05 | 4890 | 858.848ms | 2157 |
| Glaze | 4(Loss) | true | 1552.93 | 1324.64 | 0.147039 | 0.0860642 | 2427.95 | 3.42951 | 15.2072 | 2.90218 | 0.00238395 | 2.31803e-05 | 1.37633e-05 | 640 | 863.348ms | 2157 |
| simdjson (reflection) | 5(Loss) | true | 1450.25 | 1418.43 | 0.0411164 | 0.12949 | 1663.23 | 3.66301 | 13.4488 | 2.35234 | 0.00291352 | 8.2577e-05 | 4.49386e-05 | 4890 | 876.384ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3164.68 | 773.263 | 0.303869 | 0.172457 | 1766.76 | 1.71848 | 5.77747 | 0.755651 | 0.000800127 | 1.94856e-05 | 0 | 320 | 803.319ms | 2566 |
| Glaze | 2(Loss) | true | 1698.96 | 1407.25 | 0.223842 | 0.457703 | 48521.5 | 3.13547 | 8.44595 | 0.982051 | 0.00114338 | 3.43415e-05 | 1.11753e-05 | 4890 | 858.585ms | 2507 |
| simdjson (reflection) | 3(Loss) | true | 311.394 | 7858.63 | 0.0426808 | 0.0416447 | 55013.3 | 16.583 | 58.113 | 8.4926 | 0.00808369 | 0.000246658 | 8.83028e-05 | 4890 | 1515.89ms | 2566 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3451.28 | 709.05 | 0.225686 | 0.0846919 | 204.858 | 1.58465 | 5.5569 | 0.701091 | 0.00080378 | 1.46142e-05 | 4.8714e-06 | 80 | 788.717ms | 2566 |
| Glaze | 2(Loss) | true | 1919.96 | 1245.26 | 0.218415 | 0.066853 | 36173.8 | 2.78 | 7.70802 | 0.819705 | 0.00105651 | 2.36556e-05 | 1.142e-05 | 4890 | 842.497ms | 2507 |
| simdjson (reflection) | 3(Loss) | true | 311.708 | 7850.71 | 0.0465821 | 0.110531 | 65398.1 | 16.4985 | 57.9306 | 8.45908 | 0.00766433 | 0.000218446 | 8.87809e-05 | 4890 | 1515.48ms | 2566 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3243.69 | 358.397 | 0.104427 | 0.0653526 | 44.8232 | 1.77727 | 5.9032 | 1.05578 | 0.00210726 | 2.30722e-05 | 5.12715e-06 | 320 | 751.717ms | 1219 |
| Glaze | 2(Loss) | true | 2869.13 | 405.185 | 0.126255 | 0.223452 | 669.953 | 1.99091 | 7.22806 | 1.26907 | 0.000820985 | 2.7238e-05 | 1.08952e-05 | 2560 | 756.807ms | 1219 |
| Jsonifier (two-stage) | 3(Loss) | true | 2549.96 | 455.9 | 0.13799 | 0.153779 | 31.6608 | 2.21144 | 8.50451 | 1.13618 | 0.00164069 | 0 | 0 | 80 | 764.787ms | 1219 |
| simdjson (reflection) | 4(Loss) | true | 2206.31 | 526.91 | 0.362305 | 0.297027 | 17821 | 2.53933 | 9.1813 | 1.39623 | 0.00224228 | 5.25088e-05 | 2.36541e-05 | 4890 | 768.299ms | 1219 |
| simdjson (ondemand) | 5(Loss) | true | 2102.35 | 552.966 | 0.0908468 | 0.21124 | 80.7543 | 2.64015 | 10.2116 | 1.47088 | 0.000820345 | 1.53815e-05 | 5.12715e-06 | 320 | 772.148ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3512.7 | 330.95 | 0.285826 | 0.227135 | 35.7923 | 1.68542 | 5.71534 | 1.00656 | 0.00182527 | 0 | 0 | 40 | 748.405ms | 1219 |
| Glaze | 2(Loss) | true | 3453.68 | 336.606 | 0.153551 | 0.213985 | 42.7434 | 1.67994 | 6.0525 | 0.983593 | 0.0021534 | 2.56358e-05 | 0 | 160 | 747.86ms | 1219 |
| Jsonifier (two-stage) | 3(Loss) | true | 2617.13 | 444.2 | 0.185202 | 0.455666 | 20.3034 | 2.15874 | 8.31583 | 1.08696 | 0.00164069 | 5.46896e-05 | 0 | 30 | 763.835ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 2469.1 | 470.831 | 0.252931 | 0.0451126 | 453.821 | 2.29351 | 8.84824 | 1.17227 | 0.000897252 | 0.000112797 | 6.6653e-05 | 320 | 761.428ms | 1219 |
| simdjson (reflection) | 5(Loss) | true | 2218.67 | 523.975 | 0.318302 | 0.19999 | 222.531 | 2.53493 | 9.02871 | 1.35685 | 0.0048913 | 0 | 0 | 80 | 769.996ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4689.53 | 438.653 | 0.142987 | 0.12197 | 125.889 | 1.2124 | 4.29115 | 0.753825 | 0.00115032 | 2.89754e-05 | 1.30389e-05 | 320 | 761.655ms | 2157 |
| Jsonifier (two-stage) | 2(Loss) | true | 4039.62 | 509.225 | 0.0566195 | 0.241206 | 26.6013 | 1.38495 | 5.37367 | 0.65554 | 0.00121407 | 1.44877e-05 | 0 | 320 | 765.176ms | 2157 |
| Glaze | 3(Loss) | true | 3882.01 | 529.9 | 0.32878 | 0.347178 | 91.0586 | 1.43707 | 5.38248 | 0.962448 | 0.000494514 | 6.18142e-05 | 3.09071e-05 | 30 | 768.32ms | 2157 |
| simdjson (reflection) | 4(Loss) | true | 3751.63 | 548.316 | 0.0852361 | 0.037059 | 139.794 | 1.48454 | 5.69217 | 0.794622 | 0.00132056 | 1.01414e-05 | 2.17316e-06 | 640 | 773.426ms | 2157 |
| simdjson (ondemand) | 5(Loss) | true | 3565.12 | 577 | 0.170314 | 0.0650336 | 154.516 | 1.55448 | 6.27446 | 0.83681 | 0.000501275 | 7.24386e-05 | 2.60779e-05 | 160 | 772.877ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4886.43 | 420.977 | 0.028026 | 0.128214 | 35.6353 | 1.15835 | 4.17478 | 0.724154 | 0.00113801 | 1.53932e-05 | 4.70851e-06 | 2560 | 754.971ms | 2157 |
| Glaze | 2(Loss) | true | 4593.76 | 447.798 | 0.225112 | 0.0225362 | 4969.02 | 1.23122 | 4.68289 | 0.801113 | 0.000947313 | 1.53588e-05 | 6.44688e-06 | 4890 | 759.99ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 4184.5 | 491.594 | 0.114283 | 0.288159 | 101.001 | 1.34088 | 5.50394 | 0.668057 | 0.000463607 | 4.34631e-05 | 1.01414e-05 | 320 | 764.496ms | 2157 |
| Jsonifier (two-stage) | 4(Loss) | true | 4154.97 | 495.087 | 0.0772555 | 0.152984 | 46.8136 | 1.34901 | 5.26704 | 0.627724 | 0.00118365 | 3.04242e-05 | 1.44877e-05 | 320 | 765.06ms | 2157 |
| simdjson (reflection) | 5(Loss) | true | 3734.7 | 550.8 | 0.183533 | 0.0499025 | 327.013 | 1.48351 | 5.60593 | 0.772369 | 0.0024209 | 1.73853e-05 | 2.89754e-06 | 320 | 771.653ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3067.98 | 1072.42 | 0.0980755 | 0.00815841 | 177.001 | 1.74486 | 6.52464 | 1.10203 | 0.000376812 | 1.63043e-05 | 0 | 160 | 827.877ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 2134.16 | 1541.67 | 0.0638481 | 0.161179 | 4737.94 | 2.47805 | 9.70696 | 1.39391 | 0.000309475 | 6.47876e-05 | 3.76989e-05 | 4890 | 872.997ms | 3450 |
| simdjson (reflection) | 3(Loss) | true | 1974.83 | 1666.05 | 0.139073 | 0.0263465 | 13743.6 | 2.65541 | 9.33884 | 1.47478 | 0.00148596 | 4.22328e-05 | 1.55118e-05 | 2560 | 888.92ms | 3450 |
| Glaze | 4(Loss) | true | 1896.19 | 1735.15 | 0.177963 | 0.0163264 | 381.413 | 2.7873 | 11.0403 | 2.14435 | 0.00166667 | 6.52174e-05 | 1.44928e-05 | 40 | 890.755ms | 3450 |
| simdjson (ondemand) | 5(Loss) | true | 1822.75 | 1805.06 | 0.256857 | 0.0507512 | 6878.85 | 2.88792 | 9.85652 | 1.80957 | 0.00166395 | 4.16667e-05 | 1.44928e-05 | 320 | 899.455ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3536.9 | 930.244 | 0.13733 | 0.116789 | 4177.96 | 1.51806 | 5.81391 | 0.911595 | 0.000361639 | 2.49094e-05 | 1.01902e-05 | 2560 | 822.984ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 2382.78 | 1380.81 | 0.159101 | 0.0153871 | 386.104 | 2.23157 | 8.99565 | 1.20348 | 0.000293478 | 2.53623e-05 | 7.24638e-06 | 80 | 872.801ms | 3450 |
| Glaze | 3(Loss) | true | 2264.67 | 1452.83 | 0.137494 | 0.3356 | 2553.71 | 2.31062 | 9.66493 | 1.80551 | 0.00147418 | 4.16667e-05 | 1.22283e-05 | 640 | 876.494ms | 3450 |
| simdjson (reflection) | 4(Loss) | true | 2198.73 | 1496.4 | 0.0571233 | 0.137366 | 3572.98 | 2.40302 | 8.56667 | 1.26957 | 0.0014306 | 3.73433e-05 | 1.39296e-05 | 4890 | 887.939ms | 3450 |
| simdjson (ondemand) | 5(Loss) | true | 2194.87 | 1499.03 | 0.048551 | 0.172713 | 2590.15 | 2.40741 | 8.57536 | 1.49449 | 0.00143861 | 5.45331e-05 | 1.89087e-05 | 4890 | 885.671ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13545.4 | 242.9 | 0.164381 | 0.0686625 | 4.78276 | 0.439275 | 1.3742 | 0.213623 | 0.000289855 | 1.93237e-05 | 0 | 30 | 744.847ms | 3450 |
| simdjson (reflection) | 2(Loss) | true | 10901.4 | 301.812 | 0.313227 | 0.276722 | 71.496 | 0.539859 | 1.52377 | 0.237681 | 0.000289855 | 3.26087e-05 | 2.53623e-05 | 80 | 748.795ms | 3450 |
| Glaze | 3(Loss) | true | 5131.13 | 641.219 | 0.152223 | 0.284798 | 4658.89 | 1.0692 | 3.43015 | 0.528116 | 0.000571589 | 6.31872e-05 | 2.46584e-05 | 4890 | 784.813ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15510.4 | 212.127 | 0.0832669 | 0.104119 | 79.8683 | 0.400834 | 1.27768 | 0.190435 | 0.000289855 | 2.25317e-05 | 1.4606e-05 | 2560 | 739.787ms | 3450 |
| simdjson (reflection) | 2(Loss) | true | 12297.8 | 267.542 | 0.0460991 | 0.0379469 | 9.73531 | 0.493275 | 1.42812 | 0.214493 | 0.000290761 | 1.22283e-05 | 4.52899e-07 | 640 | 745.239ms | 3450 |
| Glaze | 3(Loss) | true | 7447.81 | 441.764 | 0.195778 | 0.191716 | 478.728 | 0.758607 | 2.91522 | 0.411101 | 0.000523551 | 2.85326e-05 | 1.08696e-05 | 640 | 763.434ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3127.96 | 1317.42 | 0.0838789 | 0.0659869 | 195.377 | 1.70079 | 6.17797 | 1.06202 | 0.000413677 | 3.61606e-05 | 4.33927e-06 | 160 | 852.477ms | 4321 |
| simdjson (reflection) | 2(Loss) | true | 2421.37 | 1701.86 | 0.093598 | 0.106431 | 811.952 | 2.18164 | 7.73941 | 1.19 | 0.00111736 | 4.04999e-05 | 1.51875e-05 | 320 | 891.654ms | 4321 |
| Jsonifier (two-stage) | 3(Loss) | true | 2359.19 | 1746.72 | 0.195911 | 0.0662395 | 7494.52 | 2.23628 | 8.55172 | 1.19995 | 0.000358352 | 6.72587e-05 | 3.86919e-05 | 640 | 896.224ms | 4321 |
| simdjson (ondemand) | 4(Loss) | true | 2229.76 | 1848.1 | 0.167197 | 0.163864 | 286.438 | 2.36275 | 8.15274 | 1.4573 | 0.00141942 | 2.31428e-05 | 7.71426e-06 | 30 | 900.743ms | 4321 |
| Glaze | 5(Loss) | true | 1965.03 | 2097.08 | 0.0614022 | 0.22379 | 8107.84 | 2.67442 | 10.5522 | 2.05323 | 0.00153287 | 3.05258e-05 | 1.39141e-05 | 4890 | 923.276ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3574.57 | 1152.82 | 0.0939207 | 0.0200555 | 187.571 | 1.49582 | 5.61097 | 0.909975 | 0.000413677 | 2.02499e-05 | 0 | 160 | 849.338ms | 4321 |
| simdjson (reflection) | 2(Loss) | true | 2678.83 | 1538.29 | 0.0995951 | 0.270586 | 6008.87 | 1.96273 | 7.12289 | 1.02615 | 0.00120162 | 4.39351e-05 | 1.69955e-05 | 2560 | 891.431ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 2632.41 | 1565.42 | 0.0586161 | 0.140838 | 538.857 | 2.01116 | 7.12983 | 1.20574 | 0.0011669 | 3.00133e-05 | 5.7857e-06 | 640 | 889.382ms | 4321 |
| Jsonifier (two-stage) | 4(Loss) | true | 2609.17 | 1579.36 | 0.0412018 | 0.0876759 | 271.005 | 2.02957 | 7.9838 | 1.04791 | 0.000234682 | 1.88035e-05 | 7.59373e-06 | 640 | 893.233ms | 4321 |
| Glaze | 5(Loss) | true | 2347.56 | 1755.37 | 0.164123 | 0.165481 | 248.999 | 2.2904 | 9.4499 | 1.78199 | 0.00177428 | 0 | 0 | 30 | 911.604ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11654.3 | 380.837 | 0.225591 | 0.0624015 | 59.0492 | 0.493355 | 1.41878 | 0.238719 | 0.000214869 | 6.17748e-05 | 3.22303e-05 | 80 | 757.166ms | 4654 |
| Glaze | 2(Loss) | true | 4283.01 | 1036.28 | 0.338996 | 0.125517 | 31592.6 | 1.24883 | 3.75806 | 0.563172 | 0.000425709 | 9.15711e-05 | 5.1451e-05 | 2560 | 826.327ms | 4654 |
| simdjson (reflection) | 3(Loss) | true | 567.974 | 7814.45 | 0.205286 | 0.726915 | 164701 | 9.04432 | 32.4963 | 7.25548 | 0.00851183 | 0.000209497 | 8.82977e-05 | 640 | 1540.67ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13976.9 | 317.553 | 0.0483584 | 0.112674 | 60.3692 | 0.419425 | 1.28363 | 0.20434 | 0.000214953 | 2.28298e-05 | 9.23265e-06 | 2560 | 751.244ms | 4654 |
| Glaze | 2(Loss) | true | 5151.2 | 861.625 | 0.506825 | 0.138496 | 762.804 | 1.06998 | 3.31865 | 0.470993 | 0.000408251 | 2.68586e-05 | 0 | 40 | 809.603ms | 4654 |
| simdjson (reflection) | 3(Loss) | true | 544.464 | 8151.87 | 0.215155 | 0.10596 | 196877 | 9.42494 | 32.5054 | 7.25763 | 0.00818617 | 7.48684e-05 | 3.3909e-05 | 640 | 1534.94ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7612.79 | 432.191 | 0.078241 | 0.0108471 | 73.1811 | 0.750204 | 2.54522 | 0.492174 | 0.000576993 | 6.79348e-06 | 9.05797e-07 | 640 | 758.899ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 6091.23 | 540.15 | 0.164997 | 0.0463049 | 31.7718 | 0.928884 | 3.74986 | 0.47971 | 0.000289855 | 0 | 0 | 40 | 769.887ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 5066.44 | 649.406 | 0.0979081 | 0.068285 | 64.683 | 1.08282 | 4.07507 | 0.485217 | 0.000307971 | 1.63043e-05 | 3.62319e-06 | 160 | 782.522ms | 3450 |
| simdjson (reflection) | 4(Loss) | true | 5011.31 | 656.55 | 0.223062 | 0.0989044 | 85.7923 | 1.10939 | 4.18493 | 0.506087 | 0.00057971 | 2.89855e-05 | 0 | 40 | 781.782ms | 3450 |
| Glaze | 5(Loss) | true | 3500.36 | 939.953 | 0.128373 | 0.362029 | 465.919 | 1.54209 | 6.55478 | 1.02696 | 0.000356884 | 2.44565e-05 | 3.62319e-06 | 320 | 807.348ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8066.57 | 407.878 | 0.102655 | 0.00995909 | 56.1011 | 0.705681 | 2.41971 | 0.458261 | 0.000289855 | 9.96377e-06 | 0 | 320 | 760.522ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 6243.71 | 526.959 | 0.149488 | 0.0701745 | 1588.56 | 0.886207 | 3.62522 | 0.445797 | 0.000290648 | 1.89085e-05 | 9.62409e-06 | 2560 | 771.561ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 5538.78 | 594.025 | 0.20765 | 0.299705 | 121.721 | 1.01757 | 3.82783 | 0.428696 | 0.000467391 | 7.24638e-06 | 0 | 80 | 779.323ms | 3450 |
| simdjson (reflection) | 4(Loss) | true | 5233.67 | 628.656 | 0.0890907 | 0.188255 | 50.1893 | 1.06433 | 4.05768 | 0.471884 | 0.000585145 | 1.81159e-06 | 0 | 160 | 782.84ms | 3450 |
| Glaze | 5(Loss) | true | 3617.61 | 909.489 | 0.136409 | 0.15753 | 3940.23 | 1.4917 | 6.35188 | 0.978551 | 0.000318388 | 1.15489e-05 | 2.94384e-06 | 2560 | 808ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7336.35 | 561.7 | 0.0653187 | 0.0701489 | 43.0759 | 0.755961 | 2.52418 | 0.487387 | 0.000232874 | 1.59107e-05 | 0 | 320 | 774.949ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 6707.21 | 614.388 | 0.0955711 | 0.287696 | 27.5821 | 0.821696 | 3.3881 | 0.395279 | 0.000237214 | 5.7857e-06 | 0 | 80 | 780.724ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 5927.54 | 695.2 | 0.208271 | 0.00958865 | 83.8564 | 0.928749 | 3.53668 | 0.399907 | 0.000242999 | 1.15714e-05 | 0 | 40 | 789.202ms | 4321 |
| simdjson (reflection) | 4(Loss) | true | 5848.36 | 704.612 | 0.102245 | 0.104558 | 83.0439 | 0.935531 | 3.62439 | 0.41657 | 0.000235767 | 8.67855e-06 | 4.33927e-06 | 160 | 785.323ms | 4321 |
| Glaze | 5(Loss) | true | 3625.05 | 1136.76 | 0.0880099 | 0.278231 | 4894.55 | 1.46752 | 6.37399 | 1.07313 | 0.000617898 | 2.70709e-05 | 1.54285e-05 | 4890 | 830.123ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7674.6 | 536.944 | 0.0521775 | 0.0221208 | 50.2347 | 0.73749 | 2.42421 | 0.46031 | 0.000462856 | 4.33927e-06 | 3.61606e-07 | 640 | 773.728ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 6996.71 | 588.967 | 0.249655 | 0.283785 | 64.8609 | 0.791985 | 3.28859 | 0.368202 | 0.000239142 | 0 | 0 | 30 | 778.57ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 6234.49 | 660.972 | 0.294322 | 0.248772 | 9688.4 | 0.881533 | 3.33927 | 0.354779 | 0.000348317 | 1.68147e-05 | 6.0569e-06 | 2560 | 785.92ms | 4321 |
| simdjson (reflection) | 4(Loss) | true | 6092.18 | 676.413 | 0.12751 | 0.175867 | 59.5112 | 0.899338 | 3.5228 | 0.389262 | 0.000240106 | 1.15714e-05 | 0 | 80 | 789.084ms | 4321 |
| Glaze | 5(Loss) | true | 3821.11 | 1078.44 | 0.121279 | 0.0527662 | 547.407 | 1.39862 | 6.14626 | 1.02268 | 0.0006574 | 1.88035e-05 | 0 | 320 | 826.546ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3189.22 | 863.898 | 0.075176 | 0.541281 | 269.938 | 1.70189 | 5.46971 | 0.946348 | 0.000692281 | 3.56957e-05 | 3.24507e-06 | 640 | 802.801ms | 2889 |
| Glaze | 2(Loss) | true | 2381.48 | 1156.91 | 0.0805787 | 0.00786648 | 2224.76 | 2.24001 | 8.71824 | 1.5784 | 0.00064969 | 3.04225e-05 | 1.82535e-05 | 2560 | 834.766ms | 2889 |
| Jsonifier (two-stage) | 3(Loss) | true | 2322.88 | 1186.1 | 0.170622 | 0.264297 | 10484.6 | 2.31646 | 8.28487 | 1.19592 | 0.000511774 | 7.65295e-05 | 4.00225e-05 | 2560 | 830.085ms | 2889 |
| simdjson (reflection) | 4(Loss) | true | 2004.25 | 1374.66 | 0.131942 | 0.142332 | 8421.64 | 2.64407 | 9.03011 | 1.2866 | 0.000664968 | 0.000112496 | 5.44901e-05 | 2560 | 858.498ms | 2889 |
| simdjson (ondemand) | 5(Loss) | true | 1955.61 | 1408.85 | 0.262777 | 0.0611465 | 17543.5 | 2.73012 | 9.02977 | 1.63967 | 0.000351549 | 7.38253e-05 | 3.35324e-05 | 1280 | 857.485ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3618.08 | 761.5 | 0.236901 | 0.127873 | 260.354 | 1.50499 | 4.94219 | 0.8072 | 0.000692281 | 1.7307e-05 | 0 | 80 | 800.38ms | 2889 |
| Glaze | 2(Loss) | true | 2582.02 | 1067.06 | 0.0540737 | 0.143529 | 1628.01 | 2.07763 | 8.23191 | 1.44548 | 0.000347485 | 4.44532e-05 | 1.19627e-05 | 4890 | 831.285ms | 2889 |
| Jsonifier (two-stage) | 3(Loss) | true | 2560.78 | 1075.91 | 0.0526463 | 0.0238954 | 410.674 | 2.11451 | 7.75389 | 1.05573 | 0.000346141 | 2.48789e-05 | 5.40845e-06 | 1280 | 830.873ms | 2889 |
| simdjson (reflection) | 4(Loss) | true | 2219.69 | 1241.24 | 0.144596 | 0.1191 | 8246.36 | 2.404 | 8.52094 | 1.15265 | 0.000414287 | 7.45013e-05 | 2.32563e-05 | 2560 | 852.609ms | 2889 |
| simdjson (ondemand) | 5(Loss) | true | 2060.3 | 1337.26 | 0.151642 | 0.00876402 | 2631.8 | 2.58061 | 8.63309 | 1.53375 | 0.000348304 | 4.11042e-05 | 5.94929e-06 | 640 | 858.838ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8826.29 | 320.15 | 0.127297 | 0.25444 | 6.64359 | 0.662243 | 1.47249 | 0.224435 | 0.000337496 | 5.06244e-05 | 0 | 40 | 751.01ms | 2963 |
| simdjson (reflection) | 2(Loss) | true | 7504.18 | 376.555 | 0.460949 | 0.0851132 | 14732.4 | 0.762205 | 1.62032 | 0.246035 | 0.000338117 | 3.59581e-05 | 1.5805e-05 | 4890 | 754.903ms | 2963 |
| Glaze | 3(Loss) | true | 6144.36 | 459.891 | 0.0840712 | 0.0551796 | 382.688 | 0.917779 | 2.88356 | 0.43942 | 0.000337628 | 3.11129e-05 | 1.02831e-05 | 2560 | 765.462ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10676.6 | 264.667 | 0.120621 | 0.341211 | 3.05747 | 0.563595 | 1.30577 | 0.18596 | 0.000337496 | 2.24997e-05 | 0 | 30 | 741.801ms | 2963 |
| simdjson (reflection) | 2(Loss) | true | 8399.62 | 336.413 | 0.0569801 | 0.314838 | 5.87909 | 0.691071 | 1.51131 | 0.219372 | 0.000337496 | 1.68748e-05 | 4.2187e-06 | 160 | 752.116ms | 2963 |
| Glaze | 3(Loss) | true | 6796.57 | 415.759 | 0.594693 | 0.47586 | 15649.8 | 0.836339 | 2.52818 | 0.366183 | 0.000338287 | 1.77976e-05 | 7.25089e-06 | 2560 | 760.356ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3267.54 | 1111.42 | 0.321644 | 0.572664 | 62490.1 | 1.64731 | 4.92516 | 0.852416 | 0.000267438 | 4.47342e-05 | 2.0568e-05 | 4890 | 829.226ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 2696.42 | 1346.82 | 0.130124 | 0.0935357 | 1965.69 | 1.98204 | 6.99632 | 0.965074 | 0.000793149 | 3.69288e-05 | 1.64128e-06 | 640 | 849.921ms | 3808 |
| simdjson (reflection) | 3(Loss) | true | 2548.54 | 1424.97 | 0.344207 | 0.0990268 | 7698.41 | 2.0771 | 7.19722 | 0.991597 | 0.000274094 | 0.000145253 | 5.58036e-05 | 320 | 868.991ms | 3808 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 2456.57 | 1478.32 | 0.0642749 | 0.199189 | 4414.95 | 2.16145 | 7.19695 | 1.25945 | 0.000310239 | 6.33689e-05 | 2.54013e-05 | 4890 | 869.646ms | 3808 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 2456.38 | 1478.44 | 0.159117 | 0.359568 | 7083.5 | 2.14896 | 8.32458 | 1.51681 | 0.000331744 | 2.5645e-05 | 5.74449e-06 | 1280 | 869.256ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3696.84 | 982.35 | 0.159235 | 0.289281 | 97.8744 | 1.45656 | 4.5239 | 0.746586 | 0.000262605 | 0 | 0 | 40 | 821.026ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 3007.93 | 1207.34 | 0.14492 | 0.0943044 | 244.91 | 1.8084 | 6.5927 | 0.857668 | 0.000262605 | 2.29779e-05 | 0 | 80 | 848.069ms | 3808 |
| simdjson (reflection) | 3(Loss) | true | 2736.21 | 1327.24 | 0.119903 | 0.219586 | 12384.1 | 1.94087 | 6.81014 | 0.889707 | 0.000306319 | 5.85894e-05 | 1.56274e-05 | 4890 | 866.051ms | 3808 |
| Glaze | 4(Loss) | true | 2616.19 | 1388.12 | 0.114536 | 0.0224049 | 6471.12 | 2.024 | 7.95431 | 1.41518 | 0.000263631 | 3.99037e-05 | 1.41561e-05 | 2560 | 865.797ms | 3808 |
| simdjson (ondemand) | 5(Loss) | true | 2565.76 | 1415.41 | 0.113779 | 0.129669 | 12682.2 | 2.05416 | 6.89601 | 1.1791 | 0.000264162 | 5.98245e-05 | 2.0944e-05 | 4890 | 871.635ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9956.87 | 411.856 | 0.0313344 | 0.141329 | 2.66474 | 0.57093 | 1.29674 | 0.217442 | 0.000232558 | 1.01744e-05 | 0 | 160 | 761.907ms | 4300 |
| Glaze | 2(Loss) | true | 3459.81 | 1185.27 | 0.307916 | 0.0784413 | 17049.3 | 1.52873 | 3.61091 | 0.606555 | 0.000240552 | 6.63154e-05 | 2.23474e-05 | 1280 | 840.167ms | 4300 |
| simdjson (reflection) | 3(Loss) | true | 555.659 | 7380.07 | 0.058946 | 0.0878321 | 92541.7 | 9.29743 | 32.6679 | 7.34721 | 0.0113432 | 0.000271223 | 0.000148238 | 4890 | 1466.81ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10882.7 | 376.817 | 0.0398784 | 0.230019 | 28.9032 | 0.53642 | 1.22163 | 0.19907 | 0.000462936 | 1.47166e-05 | 2.72529e-06 | 1280 | 757.156ms | 4300 |
| Glaze | 2(Loss) | true | 4340.82 | 944.707 | 0.271848 | 0.317293 | 16884.5 | 1.23632 | 3.05558 | 0.478605 | 0.000233285 | 2.63445e-05 | 8.53924e-06 | 2560 | 817.167ms | 4300 |
| simdjson (reflection) | 3(Loss) | true | 555.297 | 7384.87 | 0.0844122 | 0.119158 | 99480.1 | 9.34949 | 32.6681 | 7.34709 | 0.0112359 | 0.000289517 | 0.000167878 | 2560 | 1471.5ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7832.67 | 351.753 | 0.0784717 | 0.209212 | 48.7621 | 0.734903 | 2.51367 | 0.461405 | 0.000346141 | 8.11267e-06 | 5.40845e-07 | 640 | 747.97ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 6544.68 | 420.978 | 0.119848 | 0.289407 | 81.4572 | 0.86805 | 3.48598 | 0.345794 | 0.000346141 | 8.65351e-06 | 0 | 320 | 756.639ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 5765.55 | 477.867 | 0.200852 | 0.146699 | 27.6368 | 0.974259 | 3.83524 | 0.422638 | 0.000692281 | 0 | 0 | 30 | 763.554ms | 2889 |
| simdjson (reflection) | 4(Loss) | true | 5599.08 | 492.075 | 0.171053 | 0.132268 | 56.6778 | 1.00197 | 3.84043 | 0.429907 | 0.000354794 | 2.59605e-05 | 0 | 80 | 765.936ms | 2889 |
| Glaze | 5(Loss) | true | 3265.09 | 843.825 | 0.0775715 | 0.185141 | 274.213 | 1.64149 | 7.38872 | 1.31464 | 0.000348304 | 9.19436e-06 | 2.16338e-06 | 640 | 798.617ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8119.55 | 339.325 | 0.181873 | 0.0184223 | 60.9377 | 0.71886 | 2.45241 | 0.445483 | 0.000346141 | 3.02873e-05 | 2.16338e-06 | 160 | 750.535ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 6720.32 | 409.975 | 0.0655621 | 0.161092 | 92.4763 | 0.848061 | 3.42368 | 0.329872 | 0.000346411 | 1.00056e-05 | 1.08169e-06 | 1280 | 759.621ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 5974.23 | 461.175 | 0.115285 | 0.0569522 | 45.227 | 0.941972 | 3.76151 | 0.405331 | 0.000692281 | 3.02873e-05 | 4.32676e-06 | 160 | 763.116ms | 2889 |
| simdjson (reflection) | 4(Loss) | true | 5690.03 | 484.209 | 0.0835148 | 0.119538 | 52.3291 | 0.986311 | 3.77743 | 0.413638 | 0.000364529 | 2.48789e-05 | 0 | 320 | 766.494ms | 2889 |
| Glaze | 5(Loss) | true | 3355.57 | 821.072 | 0.102301 | 0.0171241 | 225.772 | 1.61351 | 7.32191 | 1.29837 | 0.000346141 | 1.08169e-05 | 2.16338e-06 | 320 | 793.721ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8092.87 | 448.74 | 0.0770523 | 0.118702 | 153.028 | 0.691977 | 2.32957 | 0.419118 | 0.000262605 | 1.06683e-05 | 4.1032e-06 | 1280 | 761.576ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 7431.05 | 488.705 | 0.27962 | 0.671141 | 9131.43 | 0.752373 | 3.09217 | 0.275736 | 0.00030213 | 1.26738e-05 | 5.20914e-06 | 4890 | 768.568ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 6643.01 | 546.679 | 0.384675 | 0.140252 | 21625.3 | 0.836518 | 3.25604 | 0.336135 | 0.000473656 | 1.76144e-05 | 4.4036e-06 | 4890 | 771.368ms | 3808 |
| simdjson (reflection) | 4(Loss) | true | 6586.94 | 551.332 | 0.100696 | 0.0692679 | 1507.17 | 0.846185 | 3.25998 | 0.341649 | 0.000276675 | 1.97088e-05 | 7.46464e-06 | 4890 | 772.2ms | 3808 |
| Glaze | 5(Loss) | true | 3553.69 | 1021.92 | 0.103502 | 0.0577259 | 5470.69 | 1.51486 | 6.802 | 1.29517 | 0.000470326 | 1.552e-05 | 6.39059e-06 | 4890 | 816.747ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8283.03 | 438.438 | 0.40481 | 0.0709698 | 8064.15 | 0.683947 | 2.28256 | 0.407038 | 0.000263631 | 2.20547e-05 | 1.45664e-05 | 2560 | 761.815ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 7752.77 | 468.425 | 0.22553 | 0.186448 | 89.2854 | 0.731637 | 3.04491 | 0.263655 | 0.000262605 | 6.56513e-06 | 3.28256e-06 | 80 | 766.495ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 6919.02 | 524.871 | 0.347491 | 0.264172 | 8515.91 | 0.805328 | 3.20011 | 0.323004 | 0.000478639 | 1.4669e-05 | 5.94965e-06 | 2560 | 769.286ms | 3808 |
| simdjson (reflection) | 4(Loss) | true | 6777.02 | 535.869 | 0.177794 | 0.264058 | 145.234 | 0.822403 | 3.21218 | 0.329307 | 0.000274094 | 2.13367e-05 | 1.64128e-06 | 160 | 770.162ms | 3808 |
| Glaze | 5(Loss) | true | 3543.97 | 1024.72 | 0.252598 | 0.0593303 | 267.999 | 1.51478 | 6.74947 | 1.2823 | 0.000571166 | 1.96954e-05 | 0 | 40 | 818.105ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3934.01 | 1104.7 | 0.093323 | 0.0591575 | 340.105 | 1.35996 | 5.10862 | 0.914198 | 0.00037511 | 4.93746e-05 | 1.50867e-05 | 320 | 826.631ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 2617.68 | 1660.21 | 0.274308 | 0.427889 | 6636.7 | 2.01486 | 6.97081 | 1.25894 | 0.00087297 | 2.46873e-05 | 2.74303e-06 | 320 | 884.211ms | 4557 |
| simdjson (reflection) | 3(Loss) | true | 2549.61 | 1704.54 | 0.0739233 | 0.00495027 | 4064.57 | 2.07515 | 7.66952 | 1.24314 | 0.000318706 | 6.47184e-05 | 2.45159e-05 | 2560 | 890.683ms | 4557 |
| Jsonifier (two-stage) | 4(Loss) | true | 2437.58 | 1782.87 | 0.113738 | 0.134225 | 5263.33 | 2.15646 | 8.46566 | 1.25455 | 0.000426884 | 3.66881e-05 | 8.2291e-06 | 1280 | 895.713ms | 4557 |
| Glaze | 5(Loss) | true | 2410.78 | 1802.69 | 0.0761246 | 0.048562 | 602.621 | 2.18729 | 9.42528 | 1.82028 | 0.00113767 | 3.42879e-05 | 8.91486e-06 | 320 | 897.78ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5518.81 | 787.469 | 0.0988586 | 0.0919825 | 193.93 | 0.985723 | 3.82159 | 0.609173 | 0.00042997 | 2.53731e-05 | 6.85758e-07 | 320 | 813.505ms | 4557 |
| simdjson (reflection) | 2(Loss) | true | 3098.66 | 1402.51 | 0.057124 | 0.266898 | 3138.74 | 1.70772 | 6.45578 | 0.956112 | 0.000337197 | 4.56387e-05 | 2.32008e-05 | 4890 | 876.359ms | 4557 |
| Glaze | 3(Loss) | true | 3037.55 | 1430.72 | 0.330811 | 0.0152918 | 7168.41 | 1.74617 | 7.86812 | 1.46017 | 0.00125082 | 1.85155e-05 | 3.42879e-06 | 320 | 871.143ms | 4557 |
| Jsonifier (two-stage) | 4(Loss) | true | 3012.23 | 1442.75 | 0.0704446 | 0.249386 | 1322.17 | 1.75783 | 7.17424 | 0.947992 | 0.0002215 | 2.22871e-05 | 1.88583e-06 | 1280 | 878.322ms | 4557 |
| simdjson (ondemand) | 5(Loss) | true | 2925.25 | 1485.65 | 0.207038 | 0.0361664 | 6055.01 | 1.81624 | 6.4168 | 1.10884 | 0.000620268 | 3.22306e-05 | 1.37152e-06 | 640 | 883.747ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16649.3 | 271.68 | 0.460463 | 1.00537 | 7652.71 | 0.360008 | 1.19418 | 0.182585 | 0.000211009 | 2.43605e-05 | 4.8721e-06 | 4890 | 743.366ms | 4743 |
| simdjson (reflection) | 2(Loss) | true | 14141.2 | 319.864 | 0.11459 | 0.517018 | 656.948 | 0.413157 | 1.33903 | 0.20894 | 0.000210966 | 3.71228e-05 | 1.25899e-05 | 4890 | 748.723ms | 4743 |
| Glaze | 3(Loss) | true | 6160.11 | 734.285 | 0.0805642 | 0.146081 | 447.944 | 0.891295 | 3.11701 | 0.506431 | 0.000421509 | 4.80972e-05 | 8.56525e-06 | 1280 | 794.071ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19439.2 | 232.688 | 0.245824 | 0.0649255 | 837.597 | 0.314061 | 1.06831 | 0.153489 | 0.000211331 | 2.759e-05 | 5.27093e-06 | 2560 | 739.634ms | 4743 |
| simdjson (reflection) | 2(Loss) | true | 16104.2 | 280.875 | 0.0739624 | 0.390106 | 3.45253 | 0.370243 | 1.21295 | 0.179633 | 0.000210837 | 5.27093e-06 | 0 | 80 | 744.944ms | 4743 |
| Glaze | 3(Loss) | true | 8698.98 | 519.978 | 0.345249 | 0.227087 | 1031.3 | 0.645186 | 2.61101 | 0.392157 | 0.000422992 | 8.63114e-05 | 4.4144e-05 | 320 | 768.911ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3751.37 | 1350.42 | 0.0801391 | 0.0300742 | 187.39 | 1.41612 | 5.08283 | 0.923569 | 0.000352974 | 4.00038e-05 | 9.41265e-06 | 160 | 855.825ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 3004.55 | 1686.08 | 0.0594791 | 0.154721 | 2574.69 | 1.75708 | 6.19296 | 1.08961 | 0.00059785 | 3.73565e-05 | 1.38984e-05 | 2560 | 884.766ms | 5312 |
| simdjson (reflection) | 3(Loss) | true | 2865.95 | 1767.62 | 0.102549 | 0.170806 | 4205.79 | 1.8375 | 6.79236 | 1.07605 | 0.000256642 | 5.13284e-05 | 2.61789e-05 | 1280 | 897.615ms | 5312 |
| Jsonifier (two-stage) | 4(Loss) | true | 2516.1 | 2013.4 | 0.117559 | 0.287551 | 3585.53 | 2.07399 | 7.95896 | 1.15776 | 0.000190606 | 3.32384e-05 | 5.58876e-06 | 640 | 920.416ms | 5312 |
| Glaze | 5(Loss) | true | 2469.87 | 2051.09 | 0.0599801 | 0.0164253 | 7401.01 | 2.12426 | 9.02033 | 1.71103 | 0.000955856 | 6.62928e-05 | 2.12891e-05 | 4890 | 922.939ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4990.66 | 1015.08 | 0.1384 | 0.182766 | 9651.21 | 1.07539 | 3.97779 | 0.66171 | 0.000364148 | 2.81032e-05 | 9.08542e-06 | 4890 | 834.123ms | 5312 |
| simdjson (reflection) | 2(Loss) | true | 3543.09 | 1429.8 | 0.117861 | 0.0221791 | 7270.02 | 1.49743 | 5.75339 | 0.830573 | 0.000263481 | 2.0149e-05 | 4.92693e-06 | 2560 | 878.498ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 3328.05 | 1522.19 | 0.130247 | 0.176755 | 2515.65 | 1.59267 | 5.71781 | 0.960844 | 0.000501518 | 1.85312e-05 | 2.35316e-06 | 640 | 884.894ms | 5312 |
| Jsonifier (two-stage) | 4(Loss) | true | 3102.01 | 1633.11 | 0.0884518 | 0.0120298 | 5341.77 | 1.70855 | 6.85015 | 0.893449 | 0.000191268 | 2.96351e-05 | 6.17705e-06 | 2560 | 897.021ms | 5312 |
| Glaze | 5(Loss) | true | 2898.39 | 1747.84 | 0.0656387 | 0.0950272 | 421.184 | 1.82215 | 7.89721 | 1.44409 | 0.00134954 | 1.94136e-05 | 5.88291e-07 | 320 | 904.669ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15190 | 368.221 | 0.548672 | 0.152211 | 10449.2 | 0.379138 | 1.19403 | 0.194544 | 0.000171369 | 4.54897e-05 | 2.4976e-05 | 2560 | 753.922ms | 5865 |
| Glaze | 2(Loss) | true | 4176.55 | 1339.21 | 0.112442 | 0.10303 | 11088.3 | 1.27218 | 3.51049 | 0.579881 | 0.000477443 | 6.23783e-05 | 1.51326e-05 | 4890 | 854.437ms | 5865 |
| simdjson (reflection) | 3(Loss) | true | 716.842 | 7802.69 | 0.115801 | 0.163997 | 52251.1 | 7.2345 | 27.4171 | 6.7422 | 0.00958014 | 7.64599e-05 | 2.47762e-05 | 640 | 1512.01ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17306.7 | 323.188 | 0.0880849 | 0.0503057 | 6.48339 | 0.336211 | 1.09957 | 0.172549 | 0.000170503 | 4.26257e-06 | 0 | 80 | 747.953ms | 5865 |
| Glaze | 2(Loss) | true | 6951.81 | 804.581 | 0.412586 | 0.00504896 | 28210.3 | 0.779911 | 3.02148 | 0.469906 | 0.000342871 | 3.84964e-05 | 1.61845e-05 | 2560 | 800.852ms | 5865 |
| simdjson (reflection) | 3(Loss) | true | 718.786 | 7781.6 | 0.140992 | 0.352433 | 38519.2 | 7.20435 | 27.4324 | 6.74561 | 0.00956895 | 6.92668e-05 | 3.83632e-05 | 320 | 1507.92ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8792.02 | 494.3 | 0.170549 | 0.263692 | 21.3207 | 0.648775 | 2.10533 | 0.337722 | 0.000453515 | 1.46295e-05 | 0 | 30 | 760.275ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 7821.19 | 555.656 | 0.197178 | 0.0831657 | 384.132 | 0.710038 | 2.87777 | 0.339258 | 0.000219443 | 3.90882e-05 | 2.53731e-05 | 320 | 772.037ms | 4557 |
| simdjson (reflection) | 3(Loss) | true | 7309.21 | 594.578 | 0.272194 | 0.216482 | 1676.32 | 0.753838 | 2.95085 | 0.329164 | 0.000232472 | 1.54296e-05 | 3.42879e-06 | 640 | 777.548ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 7004.24 | 620.466 | 0.358743 | 0.160808 | 24227.6 | 0.789303 | 2.9684 | 0.337942 | 0.000323779 | 1.85337e-05 | 9.19954e-06 | 4890 | 776.526ms | 4557 |
| Glaze | 5(Loss) | true | 5819.49 | 746.783 | 0.0460145 | 0.262855 | 302.287 | 0.940623 | 4.05311 | 0.613781 | 0.000495803 | 4.02883e-06 | 1.7144e-07 | 2560 | 783.808ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9659.02 | 449.931 | 0.0636775 | 0.0818899 | 13.1336 | 0.595776 | 2.01009 | 0.314681 | 0.000233158 | 2.74303e-06 | 0 | 160 | 762.836ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 8362.69 | 519.677 | 0.0389133 | 0.332183 | 104.689 | 0.669147 | 2.78253 | 0.316217 | 0.000219528 | 1.38866e-05 | 4.88603e-06 | 2560 | 789.127ms | 4557 |
| simdjson (reflection) | 3(Loss) | true | 7665.14 | 566.969 | 0.213828 | 0.239784 | 235.163 | 0.722856 | 2.85692 | 0.306342 | 0.000235901 | 1.50867e-05 | 0 | 160 | 777.416ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 7477.78 | 581.174 | 0.424311 | 0.630358 | 15567.6 | 0.744658 | 2.87272 | 0.3149 | 0.000324964 | 2.08299e-05 | 9.17202e-06 | 2560 | 776.189ms | 4557 |
| Glaze | 5(Loss) | true | 6051.08 | 718.202 | 0.0704914 | 0.192046 | 1253.36 | 0.905402 | 3.95765 | 0.59074 | 0.000471061 | 1.05907e-05 | 4.4427e-06 | 4890 | 783.95ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9092.73 | 557.139 | 0.364294 | 0.00718495 | 20143.7 | 0.609626 | 2.16905 | 0.361446 | 0.000205846 | 1.38976e-05 | 6.89106e-06 | 4890 | 774.184ms | 5312 |
| simdjson (reflection) | 2(Loss) | true | 7995.51 | 633.595 | 0.0919521 | 0.176998 | 217.233 | 0.689098 | 2.74435 | 0.29198 | 0.000201195 | 1.00009e-05 | 2.94145e-07 | 640 | 782.661ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 7876.01 | 643.209 | 0.157349 | 0.0135411 | 2622.25 | 0.699692 | 2.85429 | 0.310806 | 0.000216859 | 1.91194e-05 | 6.10352e-06 | 2560 | 782.849ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 7664.89 | 660.925 | 0.102708 | 0.0558242 | 147.455 | 0.715489 | 2.75941 | 0.299511 | 0.000285909 | 1.23541e-05 | 2.35316e-06 | 320 | 784.491ms | 5312 |
| Glaze | 5(Loss) | true | 5450.7 | 929.406 | 0.152986 | 0.0733533 | 646.938 | 0.989106 | 4.34921 | 0.713667 | 0.000285321 | 1.29424e-05 | 3.52974e-06 | 320 | 809.621ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9575.05 | 529.075 | 0.10795 | 0.08986 | 26.0956 | 0.581982 | 2.08735 | 0.341679 | 0.000197666 | 9.41265e-06 | 0 | 80 | 771.732ms | 5312 |
| simdjson (reflection) | 2(Loss) | true | 8374.63 | 604.913 | 0.247554 | 0.105498 | 179.397 | 0.662589 | 2.66378 | 0.272402 | 0.000209431 | 4.70633e-06 | 0 | 80 | 781.845ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 8253.37 | 613.8 | 0.219605 | 0.086815 | 72.6769 | 0.667649 | 2.77259 | 0.291039 | 0.000188253 | 9.41265e-06 | 0 | 40 | 781.243ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 8121.18 | 623.791 | 0.104886 | 0.11385 | 136.981 | 0.692331 | 2.67733 | 0.279744 | 0.00025473 | 1.11775e-05 | 3.52974e-06 | 320 | 781.371ms | 5312 |
| Glaze | 5(Loss) | true | 5613.4 | 902.469 | 0.0812117 | 0.108821 | 2626.7 | 0.959911 | 4.26732 | 0.693901 | 0.00029928 | 8.39247e-06 | 2.96431e-06 | 4890 | 806.995ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13002.2 | 34246.1 | 0.0429856 | 0.0659542 | 138691 | 0.389916 | 1.99439 | 0.0762189 | 5.50834e-06 | 6.61536e-05 | 3.17583e-06 | 640 | 4143.55ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 11155.4 | 39915.9 | 0.0277362 | 0.167367 | 599368 | 0.457902 | 2.07174 | 0.0436063 | 7.65379e-05 | 4.63588e-05 | 3.91736e-06 | 4890 | 4720.96ms | 466906 |
| Glaze | 3(Loss) | true | 2616.22 | 170199 | 0.0468139 | 0.346487 | 4.06295e+06 | 1.94566 | 8.65351 | 1.96225 | 0.00268582 | 0.000735704 | 3.03293e-05 | 640 | 9060.1ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13246.3 | 33615.2 | 0.0929584 | 0.013162 | 39057.8 | 0.389294 | 1.99308 | 0.0759083 | 9.26311e-06 | 4.31029e-05 | 1.09765e-05 | 40 | 4127.06ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 11056.8 | 40271.8 | 0.0682919 | 0.0733614 | 242041 | 0.461969 | 2.07046 | 0.0433022 | 7.89372e-05 | 8.68082e-06 | 6.9741e-06 | 320 | 4790.11ms | 466906 |
| Glaze | 3(Loss) | true | 2594.15 | 171646 | 0.061903 | 0.0621205 | 3.61278e+06 | 1.95507 | 8.65211 | 1.96193 | 0.00270914 | 0.000521498 | 3.2287e-05 | 320 | 9069.77ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3758.26 | 177477 | 0.102622 | 0.0890873 | 5.30741e+06 | 1.35235 | 5.43857 | 1.22331 | 0.00188629 | 0.00116898 | 2.68442e-05 | 160 | 9417.93ms | 699405 |
| Glaze | 2(Loss) | true | 3605.37 | 185003 | 0.0934888 | 0.0512417 | 4.78626e+06 | 1.41795 | 6.0099 | 1.36284 | 0.00218638 | 0.00149444 | 1.11166e-05 | 160 | 9896.1ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 2811.13 | 260305 | 0.135132 | 0.0619946 | 7.91884e+07 | 1.80547 | 7.12634 | 0.980015 | 0.00267266 | 0.0854854 | 0.000109365 | 640 | 6861.55ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3747.94 | 177966 | 0.0405662 | 0.025492 | 6.6713e+06 | 1.36355 | 5.4377 | 1.22311 | 0.00191191 | 0.00109009 | 1.71809e-05 | 1280 | 9471.86ms | 699405 |
| Glaze | 2(Loss) | true | 3590.57 | 185766 | 0.142153 | 0.0505799 | 5.57868e+06 | 1.41697 | 6.00903 | 1.36264 | 0.00221771 | 0.00153947 | 0.000106019 | 80 | 9849.9ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 2788.72 | 262397 | 0.106721 | 0.165799 | 1.00375e+08 | 1.8147 | 7.12642 | 0.980032 | 0.00265037 | 0.0887086 | 0.000136546 | 1280 | 6907.39ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5723.38 | 105228 | 0.0362122 | 0.141268 | 1.85858e+06 | 0.887446 | 4.47306 | 0.332115 | 0.000415269 | 2.17731e-06 | 1.44989e-06 | 1280 | 5765.71ms | 631514 |
| Glaze | 2(Loss) | true | 2169.34 | 277623 | 0.0852213 | 0.608135 | 7.165e+07 | 2.36097 | 9.9324 | 1.66066 | 0.0108127 | 1.62469e-05 | 1.03917e-05 | 1280 | 7289.59ms | 631514 |
