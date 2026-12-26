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
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2856.36 | 0.306705 | 8134.43ms | 905 | 320 | 274.83 | 302.159 | 0.170356 | 1.88801 | 6.45304 | 1.15691 | 0.00667127 | 0 | 0 | 1(Win) | true |
| Glaze | 1567.3 | 0.333696 | 8198.71ms | 905 | 1280 | 4322.19 | 550.677 | 0.120445 | 2.95553 | 9.17132 | 1.2862 | 0.00557666 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 436.956 | 0.382296 | 8257.37ms | 905 | 1280 | 72984.6 | 1975.2 | 0.15327 | 9.0359 | 39.8066 | 8.58895 | 0.0448886 | 0 | 0 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2164.89 | 0.18729 | 8159.89ms | 905 | 320 | 178.404 | 398.669 | 0.129951 | 2.29503 | 6.22099 | 0.769061 | 0.00994475 | 0 | 0 | 1(Win) | true |
| Glaze | 150.777 | 0.449236 | 8431.29ms | 905 | 640 | 423209 | 5724.18 | 0.214491 | 24.8832 | 106.485 | 22.895 | 0.0849171 | 0 | 0 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4903.84 | 0.264415 | 8176.95ms | 905 | 640 | 138.604 | 176 | 0.206391 | 1.34854 | 3.58011 | 0.274033 | 0.00662983 | 0 | 0 | 1(Win) | true |
| Glaze | 696.19 | 0.2572 | 8226.18ms | 905 | 160 | 1626.68 | 1239.71 | 0.00504175 | 5.9326 | 21.9448 | 3.47514 | 0.0104006 | 0 | 0 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 980.425 | 0.27495 | 8313.84ms | 1811 | 80 | 1876.75 | 1761.59 | 0.575935 | 4.04582 | 18.9575 | 3.95417 | 0.00276091 | 0 | 0 | 1(Win) | true |
| Glaze | 723.088 | 0.35654 | 8286.1ms | 1811 | 160 | 11603.6 | 2388.51 | 0.0340054 | 5.38631 | 27.5737 | 4.23192 | 0.00276781 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 345.432 | 0.305061 | 8422.03ms | 1811 | 2560 | 595560 | 4999.84 | 0.296029 | 10.8985 | 51.9238 | 10.3622 | 0.00586283 | 0 | 0 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 314.249 | 0.276536 | 8438.94ms | 1997 | 40 | 11235 | 6060.45 | 0.402906 | 11.9689 | 53.1637 | 10.5886 | 0.0117051 | 0 | 0 | 1(Win) | true |
| Glaze | 204.784 | 0.43581 | 8578.54ms | 1798 | 2560 | 3.40896e+06 | 8373.24 | 0.242709 | 18.0911 | 68.8721 | 12.0951 | 0.0262388 | 0 | 0 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1017.5 | 0.626539 | 8296.75ms | 1997 | 1280 | 176034 | 1871.74 | 0.416112 | 3.86196 | 13.8448 | 1.36605 | 0.00281555 | 0 | 0 | 1(Win) | true |
| Glaze | 512.438 | 0.339204 | 8341.69ms | 1798 | 2560 | 329807 | 3346.18 | 0.128328 | 7.46075 | 26.233 | 2.28365 | 0.00319887 | 0 | 0 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1257.36 | 0.158395 | 8179.97ms | 1313 | 640 | 1592.47 | 995.875 | 0.327779 | 3.34908 | 12.6717 | 2.4425 | 0.00697829 | 0 | 0 | 1(Win) | true |
| Glaze | 879.313 | 0.429642 | 8210.23ms | 1313 | 160 | 5989.29 | 1424.04 | 0.182913 | 4.60326 | 23.3907 | 3.00457 | 0.00400324 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 271.966 | 0.495653 | 8404.79ms | 1313 | 1280 | 666599 | 4604.15 | 0.0401463 | 13.8699 | 51.1829 | 10.3214 | 0.00718417 | 0 | 0 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 770.395 | 0.480559 | 8195.64ms | 1313 | 2560 | 156184 | 1625.37 | 0.263083 | 5.16671 | 19.0027 | 2.9644 | 0.0136516 | 0 | 0 | 1(Win) | true |
| Glaze | 206.941 | 0.265066 | 8485.73ms | 1313 | 1280 | 329273 | 6050.88 | 0.257857 | 18.0839 | 80.6771 | 16.5807 | 0.0410968 | 0 | 0 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1734.91 | 0.176334 | 8185.6ms | 1313 | 160 | 259.157 | 721.75 | 0.017322 | 2.54883 | 11.54 | 1.28637 | 0.00684977 | 0 | 0 | 1(Win) | true |
| Glaze | 751.468 | 0.286306 | 8249.53ms | 1313 | 2560 | 58265.3 | 1666.3 | 0.0858266 | 5.3343 | 21.4974 | 2.89566 | 0.004711 | 0 | 0 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1104.9 | 0.463419 | 8363.4ms | 4215 | 80 | 22739.9 | 3638.11 | 0.177949 | 3.45322 | 12.5762 | 2.40368 | 0.00522539 | 0 | 0 | 1(Win) | true |
| Glaze | 728.322 | 0.240465 | 8407.51ms | 4215 | 2560 | 450914 | 5519.18 | 0.461408 | 5.15286 | 21.5921 | 4.37004 | 0.00731901 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 694.745 | 0.700383 | 8466.09ms | 4215 | 640 | 1.05098e+06 | 5785.91 | 0.108039 | 5.40031 | 17.6827 | 3.54017 | 0.0124922 | 0 | 0 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2052.37 | 2.21166 | 8301.88ms | 4215 | 160 | 300222 | 1958.59 | 0.768208 | 1.92467 | 7.29276 | 1.20902 | 0.00198695 | 0 | 0 | 1(Win) | true |
| Glaze | 1056.71 | 0.333897 | 8363.78ms | 4215 | 640 | 103250 | 3804.01 | 0.190952 | 3.60445 | 16.3319 | 3.16157 | 0.00422709 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 813.185 | 0.501533 | 8390.89ms | 4215 | 80 | 49170.6 | 4943.2 | 0.369844 | 4.67406 | 15.5979 | 3.14852 | 0.00546263 | 0 | 0 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2140.97 | 0.473934 | 8234.08ms | 4215 | 2560 | 202698 | 1877.53 | 0.0122528 | 1.83404 | 6.14015 | 1.21932 | 0.00389022 | 0 | 0 | 1(Win) | true |
| Glaze | 600.748 | 0.136208 | 8496.88ms | 4215 | 2560 | 212646 | 6691.22 | 0.0300735 | 6.24771 | 28.6607 | 5.77216 | 0.0065322 | 0 | 0 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5657.14 | 0.2126 | 8171ms | 4215 | 640 | 1460.52 | 710.559 | 0.292922 | 0.783709 | 3.07805 | 0.447924 | 0.00125334 | 0 | 0 | 1(Win) | true |
| Glaze | 1614.07 | 0.35861 | 8285.88ms | 4215 | 2560 | 204190 | 2490.43 | 0.0330844 | 2.40798 | 10.1919 | 1.5108 | 0.00212124 | 0 | 0 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1211.92 | 0.12692 | 8190.12ms | 1213 | 640 | 939.311 | 954.52 | 0.226904 | 3.48026 | 12.4633 | 2.13685 | 0.00859053 | 0 | 0 | 1(Win) | true |
| Glaze | 899.954 | 0.327104 | 8190.39ms | 1213 | 2560 | 45257.7 | 1285.41 | 0.0727899 | 4.54661 | 23.0388 | 3.17643 | 0.00595341 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 273.304 | 0.239964 | 8324.13ms | 1213 | 80 | 8253.01 | 4232.68 | 0.0590294 | 13.959 | 53.4213 | 11.2885 | 0.0183223 | 0 | 0 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 722.519 | 0.512947 | 8213.29ms | 1213 | 40 | 2697.92 | 1601.08 | 0.12142 | 5.57164 | 18.8108 | 3.04355 | 0.0162407 | 0 | 0 | 1(Win) | true |
| Glaze | 191.59 | 0.207442 | 8390.02ms | 1213 | 2560 | 401617 | 6037.94 | 0.356572 | 19.6687 | 86.8137 | 18.1171 | 0.0423211 | 0 | 0 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1646.06 | 0.434936 | 8182.15ms | 1213 | 40 | 373.717 | 702.775 | 1.07334 | 2.7019 | 11.2481 | 1.39242 | 0.00727535 | 0 | 0 | 1(Win) | true |
| Glaze | 703.205 | 0.45964 | 8212.54ms | 1213 | 80 | 4573.87 | 1645.05 | 0.0804798 | 5.73269 | 22.0758 | 3.13438 | 0.00581204 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1487.61 | 0.15986 | 5610.14ms | 94653 | 640 | 6.02213e+06 | 60679.9 | 0.0654957 | 2.48141 | 11.7327 | 2.41867 | 0.0068259 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1200.52 | 0.103949 | 5956.79ms | 94653 | 1280 | 7.8196e+06 | 75191 | 0.0129092 | 3.07148 | 13.7233 | 2.76946 | 0.0122759 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1132.54 | 0.279729 | 6136.88ms | 94653 | 160 | 7.95342e+06 | 79703.8 | 0.229593 | 3.25032 | 13.541 | 2.7812 | 0.0102444 | 0 | 0 | 3(Loss) | true |
| Glaze | 1083.97 | 0.181071 | 6192.22ms | 94653 | 320 | 7.27581e+06 | 83275.4 | 0.211346 | 3.40425 | 15.8329 | 3.12829 | 0.016233 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2471.91 | 0.201852 | 5413.03ms | 94653 | 640 | 3.47737e+06 | 36517.6 | 0.20152 | 1.49719 | 7.63215 | 1.48477 | 0.00370003 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1844.84 | 0.262121 | 5754.03ms | 94653 | 320 | 5.26388e+06 | 48930.1 | 0.259269 | 2.00268 | 9.63946 | 1.84431 | 0.00639279 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1614.99 | 0.176202 | 5894.27ms | 94653 | 640 | 6.20774e+06 | 55894 | 0.00891555 | 2.28054 | 9.62479 | 1.88149 | 0.00640209 | 0 | 0 | 3(Loss) | true |
| Glaze | 1600.5 | 0.276067 | 5922.31ms | 94653 | 160 | 3.87885e+06 | 56399.9 | 0.0894038 | 2.31092 | 11.957 | 2.23878 | 0.00845661 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14669.3 | 0.229005 | 8457.35ms | 94653 | 2560 | 508367 | 6153.53 | 0.0142914 | 0.256314 | 1.35918 | 0.191859 | 0.000310191 | 0 | 0 | 1(Win) | true |
| Glaze | 4116.98 | 0.23084 | 9197.4ms | 94653 | 640 | 1.63951e+06 | 21925.8 | 0.0801493 | 0.900555 | 4.31786 | 0.667343 | 0.000240847 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15147.5 | 0.191019 | 8415.58ms | 94653 | 320 | 41465.6 | 5959.28 | 0.0617591 | 0.250324 | 1.35339 | 0.190538 | 0.000279178 | 0 | 0 | 1(Win) | true |
| Glaze | 4704.36 | 0.217233 | 9067.38ms | 94653 | 640 | 1.11198e+06 | 19188.2 | 0.063028 | 0.790735 | 4.26283 | 0.655341 | 0.00011009 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1693.72 | 0.103156 | 5834.98ms | 124597 | 1280 | 6.70403e+06 | 70156.3 | 0.240418 | 2.17669 | 10.3087 | 2.06955 | 0.0058073 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1431.21 | 0.152426 | 6208.82ms | 124597 | 640 | 1.02496e+07 | 83024 | 0.0508104 | 2.57038 | 10.4849 | 2.12709 | 0.00867893 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1379.68 | 0.234236 | 6279.56ms | 124597 | 640 | 2.60462e+07 | 86125 | 0.0495365 | 2.65646 | 11.2153 | 2.21449 | 0.00903133 | 0 | 0 | 3(Loss) | true |
| Glaze | 1234.61 | 0.0918141 | 6544.05ms | 124597 | 1280 | 9.99509e+06 | 96245.2 | 0.399098 | 2.97628 | 13.9248 | 2.7888 | 0.0126114 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2602.28 | 0.176285 | 5668.83ms | 124597 | 640 | 4.14684e+06 | 45661.9 | 0.234835 | 1.4165 | 7.1929 | 1.36131 | 0.00305269 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2041.49 | 0.27569 | 6010.6ms | 124597 | 320 | 8.23971e+06 | 58204.9 | 0.0156369 | 1.78695 | 7.51106 | 1.44606 | 0.00485014 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1969.1 | 0.174474 | 6070.7ms | 124597 | 640 | 7.09449e+06 | 60344.8 | 0.0723571 | 1.86112 | 8.10214 | 1.50777 | 0.00586842 | 0 | 0 | 3(Loss) | true |
| Glaze | 1648.95 | 0.17014 | 6335.96ms | 124597 | 640 | 9.62047e+06 | 72061.1 | 0.113939 | 2.22528 | 10.9676 | 2.11326 | 0.00919207 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15815.3 | 0.267226 | 8598.67ms | 136037 | 1280 | 615072 | 8203.12 | 0.324032 | 0.236366 | 1.27937 | 0.214743 | 0.000313294 | 0 | 0 | 1(Win) | true |
| Glaze | 4127.58 | 0.417087 | 9798.51ms | 136076 | 320 | 5.50271e+06 | 31440.3 | 0.1062 | 0.881943 | 4.0386 | 0.672522 | 0.00158925 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16359.4 | 0.154475 | 8575.09ms | 136037 | 160 | 24011.3 | 7930.31 | 0.0228501 | 0.229919 | 1.2755 | 0.213868 | 0.000289397 | 0 | 0 | 1(Win) | true |
| Glaze | 4632.39 | 0.152783 | 9623.97ms | 136076 | 2560 | 4.68966e+06 | 28014.1 | 0.562162 | 0.788026 | 4.00005 | 0.6641 | 0.0011297 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1990.28 | 0.139252 | 5215.98ms | 94653 | 1280 | 5.10567e+06 | 45354.6 | 0.154944 | 1.8495 | 8.24115 | 1.67216 | 0.00616105 | 0 | 0 | 1(Win) | true |
| Jsonifier | 1954.41 | 0.11851 | 5252.79ms | 94653 | 1280 | 3.8349e+06 | 46186.8 | 0.0173206 | 1.8833 | 7.67262 | 1.55109 | 0.00460707 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1763.76 | 0.131998 | 5352.53ms | 94653 | 1280 | 5.84165e+06 | 51179.3 | 0.0202363 | 2.09102 | 8.49479 | 1.69967 | 0.00658771 | 0 | 0 | 3(Loss) | true |
| Glaze | 1621.41 | 0.208629 | 5478.44ms | 94653 | 320 | 4.31702e+06 | 55672.7 | 0.0866819 | 2.27676 | 10.319 | 2.00496 | 0.0098877 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2649.39 | 0.155955 | 5127.71ms | 94653 | 1280 | 3.61398e+06 | 34071.3 | 0.185045 | 1.38961 | 6.39008 | 1.23313 | 0.00478838 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2575.05 | 0.134376 | 5151.21ms | 94653 | 1280 | 2.84019e+06 | 35054.8 | 0.270897 | 1.4367 | 5.8206 | 1.11176 | 0.00332003 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2348.15 | 0.214302 | 5225.59ms | 94653 | 640 | 4.34361e+06 | 38442.2 | 0.0341508 | 1.57313 | 6.56414 | 1.23981 | 0.00448277 | 0 | 0 | 3(Loss) | true |
| Glaze | 2109.87 | 0.433608 | 5352.28ms | 94653 | 160 | 5.50644e+06 | 42783.7 | 0.295183 | 1.73004 | 8.40819 | 1.55039 | 0.00689822 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2186.7 | 0.158296 | 5442.65ms | 124597 | 640 | 4.73539e+06 | 54339.8 | 0.0744152 | 1.68876 | 6.88596 | 1.35914 | 0.00563658 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2107.85 | 0.224039 | 5515.65ms | 124597 | 320 | 5.10427e+06 | 56372.7 | 0.216109 | 1.75282 | 6.64747 | 1.30669 | 0.00789132 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2037.12 | 0.139115 | 5539.34ms | 124597 | 1280 | 8.42827e+06 | 58329.8 | 0.208592 | 1.80924 | 7.24193 | 1.40834 | 0.00457078 | 0 | 0 | 3(Loss) | true |
| Glaze | 1759.59 | 0.13468 | 5797.74ms | 124597 | 1280 | 1.05878e+07 | 67529.8 | 0.295489 | 2.08948 | 9.77233 | 1.91861 | 0.00918116 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2981.79 | 0.130308 | 5260.83ms | 124597 | 1280 | 3.45153e+06 | 39850.3 | 0.006817 | 1.23809 | 5.19192 | 0.959791 | 0.00303614 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2732.84 | 0.214514 | 5329.65ms | 124597 | 640 | 5.56775e+06 | 43480.4 | 0.197536 | 1.35035 | 5.48117 | 1.02602 | 0.0046336 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2546.11 | 0.165948 | 5437.02ms | 124597 | 1280 | 7.67738e+06 | 46669.2 | 0.171601 | 1.44701 | 5.83622 | 1.07518 | 0.00313965 | 0 | 0 | 3(Loss) | true |
| Glaze | 2201.4 | 0.141478 | 5648.93ms | 124597 | 1280 | 7.46454e+06 | 53976.9 | 0.130655 | 1.66837 | 8.32664 | 1.57522 | 0.0067982 | 0 | 0 | 4(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 788.936 | 0.0715405 | 8999.73ms | 2251027 | 160 | 6.0632e+08 | 2.72106e+06 | 0.119469 | 4.62101 | 26.1648 | 4.86828 | 0.00701001 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 757.31 | 0.0782451 | 9325.54ms | 2251027 | 160 | 7.87133e+08 | 2.8347e+06 | 0.0950109 | 4.80644 | 27.0028 | 5.34195 | 0.00778344 | 0 | 0 | 2(Loss) | true |
| Glaze | 636.029 | 0.0624356 | 5358.05ms | 2251027 | 80 | 3.55273e+08 | 3.37523e+06 | 0.13703 | 5.73785 | 31.2338 | 5.87275 | 0.0103408 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 618.423 | 0.148768 | 5497.98ms | 2251027 | 30 | 8.0008e+08 | 3.47133e+06 | 0.0373925 | 5.89144 | 29.4114 | 5.37336 | 0.0127151 | 0 | 0 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 975.713 | 0.160847 | 9040.23ms | 2251027 | 30 | 3.75719e+08 | 2.20018e+06 | 0.0460931 | 3.73827 | 21.2549 | 3.67248 | 0.00647586 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 930.427 | 0.0989839 | 9396.61ms | 2251027 | 80 | 4.17269e+08 | 2.30727e+06 | 0.173437 | 3.91601 | 22.1342 | 4.15881 | 0.00719168 | 0 | 0 | 2(Loss) | true |
| Glaze | 755.529 | 0.179715 | 5353.23ms | 2251027 | 30 | 7.82253e+08 | 2.84138e+06 | 0.127495 | 4.8369 | 26.2841 | 4.67086 | 0.00950704 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 746.133 | 0.214744 | 5417.47ms | 2251027 | 40 | 1.52697e+09 | 2.87716e+06 | 0.135585 | 4.87096 | 24.4972 | 4.18112 | 0.00936599 | 0 | 0 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1340.12 | 0.121998 | 5178.35ms | 2090326 | 80 | 2.63473e+08 | 1.48755e+06 | 0.0753779 | 2.71747 | 9.31939 | 0.751123 | 0.00552106 | 0 | 0 | 1(Win) | true |
| Glaze | 673.779 | 0.054089 | 9712.69ms | 2090234 | 160 | 4.09725e+08 | 2.95854e+06 | 0.119504 | 5.39739 | 9.28913 | 0.534074 | 0.000256242 | 0 | 0 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1333.41 | 0.25318 | 5182.1ms | 2090326 | 160 | 2.29236e+09 | 1.49503e+06 | 0.183497 | 2.72499 | 9.31923 | 0.751088 | 0.00550445 | 0 | 0 | 1(Win) | true |
| Glaze | 702.973 | 0.0561429 | 9351.12ms | 2090234 | 80 | 2.02765e+08 | 2.83567e+06 | 0.0397736 | 5.19097 | 9.28493 | 0.533136 | 0.000240852 | 0 | 0 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1639.77 | 0.114936 | 10256.7ms | 5373214 | 40 | 5.16028e+08 | 3.125e+06 | 0.13521 | 2.22331 | 11.9266 | 2.21668 | 0.00334077 | 0 | 0 | 1(Win) | true |
| Jsonifier | 1635.2 | 0.0545139 | 10281.3ms | 5373214 | 160 | 4.66942e+08 | 3.13375e+06 | 0.0678296 | 2.22744 | 12.4718 | 2.28314 | 0.00304767 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1393.34 | 0.111897 | 5806.48ms | 5373214 | 40 | 6.7741e+08 | 3.6777e+06 | 0.130713 | 2.61302 | 12.807 | 2.29181 | 0.00530896 | 0 | 0 | 3(Loss) | true |
| Glaze | 1202.14 | 0.0861176 | 6673.77ms | 5373214 | 80 | 1.07802e+09 | 4.26263e+06 | 0.0633313 | 3.01702 | 15.8437 | 2.98509 | 0.0049538 | 0 | 0 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1967.39 | 0.0668611 | 5008.01ms | 5373214 | 80 | 2.42619e+08 | 2.60462e+06 | 0.130222 | 1.8553 | 10.4386 | 1.78885 | 0.00280418 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1956.17 | 0.197328 | 5007.88ms | 5373214 | 40 | 1.0688e+09 | 2.61956e+06 | 0.140428 | 1.85421 | 9.89426 | 1.72247 | 0.00310356 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1680.74 | 0.0842906 | 5728.34ms | 5373214 | 30 | 1.98127e+08 | 3.04883e+06 | 0.125863 | 2.16799 | 10.7491 | 1.79274 | 0.00389154 | 0 | 0 | 3(Loss) | true |
| Glaze | 1383.65 | 0.129024 | 6701.02ms | 5373214 | 40 | 9.13312e+08 | 3.70347e+06 | 0.777005 | 2.62339 | 13.8012 | 2.49039 | 0.00451149 | 0 | 0 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3401.86 | 0.0844215 | 6363.11ms | 6661989 | 160 | 3.97743e+08 | 1.86762e+06 | 0.0856183 | 1.07145 | 3.36034 | 0.363834 | 0.00181703 | 0 | 0 | 1(Win) | true |
| Glaze | 2080.74 | 0.0718075 | 10044.8ms | 6661897 | 80 | 3.84581e+08 | 3.05337e+06 | 0.136666 | 1.74876 | 4.25629 | 0.470209 | 0.000406767 | 0 | 0 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3466.69 | 0.0861947 | 6244.13ms | 6661989 | 160 | 3.99264e+08 | 1.83269e+06 | 0.210704 | 1.05259 | 3.33588 | 0.362513 | 0.0018116 | 0 | 0 | 1(Win) | true |
| Glaze | 2537.21 | 0.126526 | 8351.97ms | 6661897 | 30 | 3.01136e+08 | 2.50404e+06 | 0.0295422 | 1.43687 | 4.25481 | 0.46987 | 0.000406346 | 0 | 0 | 2(Loss) | true |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19748.4 | 0.206641 | 7134.1ms | 2251027 | 640 | 3.2293e+07 | 108705 | 0.105742 | 0.185416 | 0.537775 | 0.0494983 | 0.000158775 | 0 | 0 | 1(Win) | true |
| Glaze | 11880.9 | 0.156284 | 8973.64ms | 2251027 | 640 | 5.1035e+07 | 180689 | 0.0343939 | 0.308288 | 0.975214 | 0.0807623 | 0.000139034 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 8750.88 | 0.307963 | 5359.86ms | 2251027 | 320 | 1.82643e+08 | 245318 | 0.0604556 | 0.415793 | 1.48561 | 0.107598 | 6.6317e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 7888.2 | 0.456975 | 5710.62ms | 2251027 | 80 | 1.23732e+08 | 272147 | 0.0194205 | 0.461572 | 2.17339 | 0.367499 | 7.88529e-06 | 0 | 0 | 4(Loss) | true |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19744.4 | 0.319299 | 7154.83ms | 2251027 | 640 | 7.71343e+07 | 108727 | 0.416361 | 0.185135 | 0.537701 | 0.0494815 | 0.000164566 | 0 | 0 | 1(Win) | true |
| Glaze | 11906.3 | 0.111582 | 8981.25ms | 2251027 | 1280 | 5.18093e+07 | 180304 | 0.0617482 | 0.307844 | 0.975139 | 0.0807463 | 0.00013006 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 8809.87 | 0.219217 | 5356.36ms | 2251027 | 320 | 9.13107e+07 | 243675 | 0.0233754 | 0.413022 | 1.48553 | 0.107581 | 5.18652e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 7635.12 | 0.197249 | 5835.56ms | 2251027 | 320 | 9.84257e+07 | 281167 | 0.0170924 | 0.476172 | 2.17331 | 0.367482 | 5.72239e-06 | 0 | 0 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21441.4 | 0.369466 | 5270.1ms | 5373214 | 160 | 1.24747e+08 | 238990 | 0.00443552 | 0.170432 | 0.531659 | 0.0469567 | 2.79977e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 11692.8 | 0.191888 | 7836.62ms | 5373214 | 640 | 4.52596e+08 | 438244 | 0.4139 | 0.312565 | 0.969168 | 0.0782071 | 3.11586e-06 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 10069.9 | 0.121447 | 8699.79ms | 5373214 | 320 | 1.22221e+08 | 508875 | 0.0949895 | 0.36258 | 1.0259 | 0.064372 | 3.29761e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 9029.87 | 0.0854995 | 9449.52ms | 5373214 | 640 | 1.50665e+08 | 567483 | 0.0494279 | 0.403752 | 1.39624 | 0.194814 | 3.64016e-06 | 0 | 0 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21602.7 | 0.365949 | 5275.98ms | 5373214 | 160 | 1.20562e+08 | 237206 | 0.00269288 | 0.169087 | 0.531626 | 0.0469496 | 1.85992e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 12038.2 | 0.474302 | 7659.12ms | 5373214 | 160 | 6.52189e+08 | 425669 | 0.605394 | 0.303534 | 0.969137 | 0.0782004 | 2.23563e-06 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 10094.7 | 0.115683 | 8697.48ms | 5373214 | 320 | 1.1035e+08 | 507622 | 0.00740223 | 0.361066 | 1.02587 | 0.0643649 | 2.35543e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 9079.84 | 0.120225 | 9434.47ms | 5373214 | 320 | 1.47316e+08 | 564360 | 0.0267455 | 0.401787 | 1.39621 | 0.194807 | 2.70381e-06 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1621.54 | 0.213129 | 5847.2ms | 500299 | 160 | 6.29235e+07 | 294241 | 0.0752415 | 2.26421 | 9.93382 | 1.93912 | 0.0131965 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1356.33 | 0.172859 | 6680.35ms | 500299 | 320 | 1.1832e+08 | 351774 | 0.0528673 | 2.69416 | 11.2772 | 2.26703 | 0.0145903 | 0 | 0 | 2(Loss) | true |
| Glaze | 1326.61 | 0.126983 | 6660.45ms | 500299 | 320 | 6.6744e+07 | 359654 | 0.0372797 | 2.76934 | 12.57 | 2.36721 | 0.0136484 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1074.15 | 0.165266 | 7856.14ms | 500299 | 320 | 1.72443e+08 | 444186 | 0.0686972 | 3.39993 | 13.9839 | 2.42061 | 0.0157308 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2000.29 | 0.238259 | 5708.04ms | 500299 | 160 | 5.16762e+07 | 238527 | 0.169353 | 1.83683 | 8.79471 | 1.66206 | 0.00908196 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1635.09 | 0.204272 | 6588.82ms | 500299 | 640 | 2.27392e+08 | 291803 | 0.221351 | 2.23383 | 10.1405 | 1.99053 | 0.0102167 | 0 | 0 | 2(Loss) | true |
| Glaze | 1574.01 | 0.171513 | 6537.8ms | 500299 | 320 | 8.64943e+07 | 303125 | 0.000841243 | 2.33378 | 11.4386 | 2.09165 | 0.00930511 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1325.78 | 0.239195 | 7351.6ms | 500299 | 160 | 1.1856e+08 | 359880 | 0.114616 | 2.75539 | 12.7523 | 2.11871 | 0.00843373 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7823.94 | 0.135215 | 5632.95ms | 500299 | 1280 | 8.70294e+06 | 60982.3 | 0.0732883 | 0.469258 | 2.3601 | 0.246906 | 0.00184653 | 0 | 0 | 1(Win) | true |
| Glaze | 3189.85 | 0.211079 | 8092.56ms | 500299 | 1280 | 1.2759e+08 | 149575 | 0.0589422 | 1.1446 | 4.18993 | 0.585238 | 0.00114494 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7904.45 | 0.177758 | 5629.92ms | 500299 | 640 | 7.36805e+06 | 60361.2 | 0.000797277 | 0.465931 | 2.35899 | 0.246655 | 0.00183984 | 0 | 0 | 1(Win) | true |
| Glaze | 3758.64 | 0.215347 | 7400.85ms | 500299 | 1280 | 9.56498e+07 | 126940 | 0.0446585 | 0.978962 | 4.17549 | 0.582038 | 0.0011176 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2723.29 | 0.17039 | 7296.18ms | 1151920 | 640 | 3.0236e+08 | 403393 | 0.106132 | 1.34323 | 6.00315 | 1.14735 | 0.00566037 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2659.82 | 0.119566 | 7474.71ms | 1151920 | 640 | 1.56075e+08 | 413019 | 0.110445 | 1.36892 | 5.35522 | 1.01573 | 0.0060842 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2238.21 | 0.35355 | 8469.94ms | 1151920 | 80 | 2.40899e+08 | 490819 | 0.0968044 | 1.62494 | 6.51807 | 1.08619 | 0.0060267 | 0 | 0 | 3(Loss) | true |
| Glaze | 1894.52 | 0.117396 | 9529.46ms | 1151920 | 320 | 1.48285e+08 | 579859 | 0.149927 | 1.93043 | 8.57197 | 1.6758 | 0.00729627 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3231.74 | 0.114142 | 7133.97ms | 1151920 | 640 | 9.63487e+07 | 339927 | 0.156483 | 1.13062 | 5.50923 | 1.02721 | 0.00372335 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3200.04 | 0.12305 | 7381.25ms | 1151920 | 640 | 1.14202e+08 | 343295 | 0.0189961 | 1.14124 | 4.86252 | 0.89589 | 0.00415646 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2767.37 | 0.182915 | 7958.1ms | 1151920 | 320 | 1.68717e+08 | 396968 | 0.313221 | 1.32052 | 5.98342 | 0.955162 | 0.00290444 | 0 | 0 | 3(Loss) | true |
| Glaze | 2126.34 | 0.289936 | 9394.04ms | 1151920 | 80 | 1.79503e+08 | 516641 | 0.105166 | 1.72162 | 8.08039 | 1.55611 | 0.00539868 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10277.4 | 0.34633 | 7804ms | 1439562 | 160 | 3.42448e+07 | 133582 | 0.301534 | 0.357236 | 1.58254 | 0.240254 | 0.000569353 | 0 | 0 | 1(Win) | true |
| Glaze | 3482.69 | 0.216041 | 7273.43ms | 1439584 | 320 | 2.32095e+08 | 394205 | 0.0434935 | 1.04803 | 3.08838 | 0.520374 | 0.00117622 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11647.1 | 0.184922 | 7407.63ms | 1439562 | 640 | 3.04077e+07 | 117873 | 0.126748 | 0.315032 | 1.40459 | 0.219722 | 0.00049636 | 0 | 0 | 1(Win) | true |
| Glaze | 4828.86 | 0.178804 | 5805.63ms | 1439584 | 640 | 1.65394e+08 | 284310 | 0.065379 | 0.758101 | 3.0825 | 0.519036 | 0.00116238 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6405.5 | 0.228967 | 5970.02ms | 500299 | 320 | 9.30783e+06 | 74486.4 | 0.139069 | 0.57437 | 2.53295 | 0.392783 | 0.00105947 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 6062.85 | 0.1008 | 6047.75ms | 500299 | 1280 | 8.05445e+06 | 78696.1 | 0.128046 | 0.607825 | 2.67265 | 0.268036 | 0.000719657 | 0 | 0 | 2(Loss) | true |
| Glaze | 5607.67 | 0.125181 | 6233.05ms | 500299 | 640 | 7.26026e+06 | 85083.9 | 0.264245 | 0.654409 | 2.4396 | 0.423217 | 0.000889246 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 5047.36 | 0.142385 | 6507.03ms | 500299 | 640 | 1.15941e+07 | 94529.1 | 0.00282163 | 0.730225 | 3.6212 | 0.664963 | 0.00128454 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6505.76 | 0.10907 | 5939.57ms | 500299 | 1280 | 8.19004e+06 | 73338.4 | 0.0713759 | 0.56631 | 2.50597 | 0.386019 | 0.00105498 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 6113.07 | 0.125622 | 6065.04ms | 500299 | 1280 | 1.2305e+07 | 78049.6 | 0.188497 | 0.602115 | 2.64567 | 0.261272 | 0.000712026 | 0 | 0 | 2(Loss) | true |
| Glaze | 5734.37 | 0.0922845 | 6204.94ms | 500299 | 1280 | 7.54667e+06 | 83203.9 | 0.227124 | 0.640708 | 2.41021 | 0.415945 | 0.00085472 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 5163.27 | 0.18313 | 6466.82ms | 500299 | 320 | 9.16384e+06 | 92406.9 | 0.0124431 | 0.71414 | 3.5918 | 0.657673 | 0.00121296 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14301.5 | 0.223593 | 6044.58ms | 1151920 | 640 | 1.8879e+07 | 76814.1 | 0.16049 | 0.257543 | 0.939334 | 0.132554 | 0.000476392 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 8987.4 | 0.131466 | 7388.48ms | 1151920 | 1280 | 3.30533e+07 | 122233 | 0.183893 | 0.408194 | 1.54033 | 0.132242 | 0.000320502 | 0 | 0 | 2(Loss) | true |
| Glaze | 8471.31 | 0.122959 | 7422.56ms | 1151920 | 1280 | 3.25444e+07 | 129680 | 0.0140866 | 0.434275 | 1.68382 | 0.227873 | 0.000766596 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 7867.67 | 0.130302 | 7815.97ms | 1151920 | 1280 | 4.23706e+07 | 139629 | 0.0854543 | 0.466728 | 2.01917 | 0.324155 | 0.000423614 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14520.4 | 0.169287 | 6032.99ms | 1151920 | 640 | 1.04981e+07 | 75655.9 | 0.144631 | 0.253165 | 0.927607 | 0.129617 | 0.000463621 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 9119.81 | 0.121334 | 7354.47ms | 1151920 | 1280 | 2.73432e+07 | 120458 | 0.197937 | 0.402585 | 1.52861 | 0.129304 | 0.000314877 | 0 | 0 | 2(Loss) | true |
| Glaze | 8694.5 | 0.188706 | 7357.04ms | 1151920 | 320 | 1.81918e+07 | 126351 | 0.109771 | 0.423554 | 1.67105 | 0.224714 | 0.000673056 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 7982.77 | 0.164745 | 7792.22ms | 1151920 | 640 | 3.28958e+07 | 137616 | 0.0240162 | 0.460228 | 2.0064 | 0.320989 | 0.000403691 | 0 | 0 | 4(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1747.98 | 0.253016 | 9686.96ms | 56369 | 1280 | 7.75015e+06 | 30754.1 | 0.0390446 | 2.10891 | 9.05134 | 1.87249 | 0.00478316 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1511.36 | 0.114843 | 9961.13ms | 56369 | 2560 | 4.27164e+06 | 35569 | 0.301328 | 2.44782 | 10.7769 | 2.19429 | 0.00462814 | 0 | 0 | 2(Loss) | true |
| Glaze | 1472.66 | 0.456578 | 9985.05ms | 56369 | 160 | 4.44454e+06 | 36503.8 | 0.0671271 | 2.50788 | 11.6839 | 2.3353 | 0.0058076 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1171.98 | 0.126686 | 5211.48ms | 56369 | 1280 | 4.32227e+06 | 45869.2 | 0.0936773 | 3.15015 | 13.1778 | 2.3709 | 0.00730649 | 0 | 0 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2493.22 | 0.124367 | 9430.54ms | 56369 | 2560 | 1.84083e+06 | 21561.5 | 0.011347 | 1.48863 | 6.91215 | 1.37686 | 0.00225894 | 0 | 0 | 1(Win) | true |
| Glaze | 2130.57 | 0.271016 | 9691.42ms | 56369 | 320 | 1.49634e+06 | 25231.6 | 0.148596 | 1.74035 | 9.26059 | 1.77026 | 0.00242182 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 2023.78 | 0.174927 | 9737.1ms | 56369 | 1280 | 2.76359e+06 | 26563 | 0.0652944 | 1.82546 | 8.64264 | 1.70014 | 0.00238738 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1519.31 | 0.170238 | 5082.54ms | 56369 | 1280 | 4.64419e+06 | 35382.9 | 0.110449 | 2.4287 | 10.7868 | 1.82269 | 0.00534221 | 0 | 0 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11950 | 0.22186 | 8315.06ms | 56369 | 80 | 7968.78 | 4498.54 | 0.160073 | 0.320416 | 1.46708 | 0.218471 | 0.000368332 | 0 | 0 | 1(Win) | true |
| Glaze | 3581.28 | 0.519067 | 8881.09ms | 56369 | 320 | 1.94269e+06 | 15010.8 | 0.182929 | 1.03238 | 3.47246 | 0.485285 | 0.000314779 | 0 | 0 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12155.8 | 0.404642 | 8335.48ms | 56369 | 1280 | 409888 | 4422.39 | 0.0804617 | 0.31126 | 1.45754 | 0.216325 | 0.000286006 | 0 | 0 | 1(Win) | true |
| Glaze | 4071.23 | 0.241566 | 8785.38ms | 56369 | 1280 | 1.3023e+06 | 13204.3 | 0.0891722 | 0.914072 | 3.38757 | 0.467048 | 0.000210693 | 0 | 0 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2231.04 | 0.112455 | 9916.46ms | 83958 | 2560 | 4.16976e+06 | 35888.5 | 0.109348 | 1.6535 | 7.46967 | 1.51021 | 0.00225713 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2018.14 | 0.17431 | 5089.35ms | 83958 | 1280 | 6.12179e+06 | 39674.5 | 0.447119 | 1.81353 | 7.70141 | 1.52196 | 0.00297396 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1736.35 | 0.130265 | 5215.67ms | 83958 | 1280 | 4.61866e+06 | 46113.3 | 0.205341 | 2.12683 | 9.1058 | 1.61222 | 0.00368879 | 0 | 0 | 3(Loss) | true |
| Glaze | 1597.91 | 0.263439 | 5352.33ms | 83958 | 1280 | 2.23044e+07 | 50108.3 | 0.180463 | 2.30374 | 10.5659 | 2.17112 | 0.00673205 | 0 | 0 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2901.61 | 0.133979 | 9802.72ms | 83958 | 2560 | 3.49914e+06 | 27594.5 | 0.57463 | 1.26566 | 6.0424 | 1.18013 | 0.00134793 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2634.99 | 0.176454 | 9964.26ms | 83958 | 1280 | 3.67994e+06 | 30386.7 | 0.0917991 | 1.39629 | 6.26331 | 1.18937 | 0.00175404 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2111.42 | 0.138623 | 5169.12ms | 83958 | 1280 | 3.53715e+06 | 37921.6 | 0.0722289 | 1.75189 | 7.49637 | 1.24347 | 0.00484123 | 0 | 0 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2105.74 | 0.390361 | 5167.54ms | 83958 | 160 | 3.52506e+06 | 38023.9 | 0.326667 | 1.75827 | 8.9436 | 1.79284 | 0.00339776 | 0 | 0 | 3(Tie) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13569.9 | 0.259562 | 8461.23ms | 94370 | 1280 | 379319 | 6632.17 | 0.233961 | 0.277593 | 1.31958 | 0.22966 | 0.000412845 | 0 | 0 | 1(Win) | true |
| Glaze | 2991.8 | 0.123881 | 9667.17ms | 94370 | 2560 | 3.55508e+06 | 30081.6 | 0.0027582 | 1.23505 | 4.1408 | 0.647865 | 0.0015166 | 0 | 0 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14065.8 | 0.200845 | 8400.53ms | 94370 | 2560 | 422764 | 6398.35 | 0.107039 | 0.26781 | 1.31388 | 0.228367 | 0.000339343 | 0 | 0 | 1(Win) | true |
| Glaze | 3106.12 | 0.135784 | 9567.53ms | 94370 | 2560 | 3.9625e+06 | 28974.5 | 0.140597 | 1.18985 | 4.08201 | 0.635361 | 0.00136734 | 0 | 0 | 2(Loss) | true |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2174.12 | 0.169494 | 9359.68ms | 56369 | 1280 | 2.2482e+06 | 24726.2 | 0.0654497 | 1.70705 | 7.75849 | 1.41864 | 0.00279742 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1916.58 | 0.126292 | 9541.57ms | 56369 | 2560 | 3.2123e+06 | 28048.7 | 0.0800364 | 1.92716 | 8.06684 | 1.5507 | 0.00460099 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 1398.38 | 0.131412 | 5037.45ms | 56369 | 1280 | 3.26672e+06 | 38442.9 | 0.34757 | 2.64258 | 10.4694 | 2.61865 | 0.00500766 | 0 | 0 | 3(Loss) | true |
| Glaze | 1215.68 | 0.124098 | 5171.44ms | 56369 | 1280 | 3.85461e+06 | 44220.4 | 0.0509923 | 3.0387 | 13.9057 | 2.79061 | 0.00900162 | 0 | 0 | 4(Loss) | true |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2745.77 | 0.114128 | 9337.25ms | 56369 | 2560 | 1.27813e+06 | 19578.4 | 0.291709 | 1.35564 | 6.31924 | 1.10064 | 0.0020088 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2476.22 | 0.209144 | 9448.94ms | 56369 | 1280 | 2.63879e+06 | 21709.6 | 0.129329 | 1.49591 | 6.42261 | 1.20016 | 0.00358928 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 1636.79 | 0.190855 | 5001.35ms | 56369 | 640 | 2.51468e+06 | 32843.4 | 0.122904 | 2.26161 | 9.02241 | 2.29928 | 0.00354855 | 0 | 0 | 3(Loss) | true |
| Glaze | 1421.63 | 0.126864 | 5106.2ms | 56369 | 1280 | 2.94572e+06 | 37814 | 0.0817521 | 2.59817 | 12.3026 | 2.43914 | 0.00719716 | 0 | 0 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2808.01 | 0.209948 | 9572.71ms | 83958 | 640 | 2.29367e+06 | 28514.4 | 0.108605 | 1.31897 | 5.65448 | 0.999714 | 0.00236448 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2727.45 | 0.184323 | 9633.62ms | 83958 | 1280 | 3.74781e+06 | 29356.5 | 0.0466538 | 1.35045 | 5.67421 | 1.06226 | 0.00280287 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 1810.06 | 0.24075 | 5175.24ms | 83958 | 320 | 3.62928e+06 | 44235.3 | 0.2166 | 2.04164 | 8.4652 | 2.04055 | 0.00365346 | 0 | 0 | 3(Loss) | true |
| Glaze | 1516.44 | 0.172535 | 5399.87ms | 83958 | 640 | 5.31142e+06 | 52800.5 | 0.279829 | 2.43439 | 12.0487 | 2.51616 | 0.00747286 | 0 | 0 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 3474.16 | 0.17217 | 9510.94ms | 83958 | 2560 | 4.03071e+06 | 23046.9 | 0.0614682 | 1.06341 | 4.56497 | 0.825544 | 0.00225948 | 0 | 0 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3457.33 | 0.249926 | 9507.87ms | 83958 | 640 | 2.14411e+06 | 23159.1 | 0.0663041 | 1.06983 | 4.68227 | 0.784595 | 0.00158774 | 0 | 0 | 1(Tie) | true |
| Jsonifier | 2072.34 | 0.133874 | 5141.57ms | 83958 | 1280 | 3.42457e+06 | 38636.9 | 0.0370978 | 1.78315 | 7.49339 | 1.8255 | 0.00292068 | 0 | 0 | 3(Loss) | true |
| Glaze | 1722.01 | 0.15894 | 5340.51ms | 83958 | 640 | 3.49541e+06 | 46497.1 | 0.00404948 | 2.14373 | 10.9618 | 2.2777 | 0.00670955 | 0 | 0 | 4(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1603.28 | 0.113041 | 9731.55ms | 53331 | 2560 | 3.29195e+06 | 31722.8 | 0.261689 | 2.30018 | 8.43919 | 1.67276 | 0.00104717 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1252.44 | 0.466886 | 5110.22ms | 53331 | 80 | 2.87577e+06 | 40608.9 | 0.0627411 | 2.97044 | 9.37893 | 1.78735 | 0.0113042 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1168.35 | 0.339784 | 5179.48ms | 53331 | 320 | 7.00109e+06 | 43531.7 | 0.132644 | 3.13808 | 9.55684 | 1.76986 | 0.00975869 | 0 | 0 | 3(Loss) | true |
| Glaze | 1092.33 | 0.182112 | 5258.21ms | 53331 | 640 | 4.60155e+06 | 46561.3 | 0.00670532 | 3.38291 | 11.6857 | 2.25178 | 0.0207911 | 0 | 0 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2217.5 | 0.100918 | 9640.21ms | 53331 | 2560 | 1.37154e+06 | 22935.9 | 0.0429608 | 1.67668 | 6.19756 | 1.15963 | 0.000887895 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1680.97 | 0.180309 | 5045.9ms | 53331 | 1280 | 3.80964e+06 | 30256.6 | 0.459935 | 2.19638 | 7.13878 | 1.27497 | 0.00802604 | 0 | 0 | 2(Loss) | true |
| Glaze | 1407.1 | 0.418561 | 5202.4ms | 53331 | 160 | 3.66223e+06 | 36145.5 | 0.0102527 | 2.61939 | 9.41989 | 1.73309 | 0.0175571 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1372.43 | 0.177319 | 5245.38ms | 53331 | 1280 | 5.52713e+06 | 37058.7 | 0.251428 | 2.68284 | 7.36099 | 1.27089 | 0.0145364 | 0 | 0 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12556.2 | 0.221244 | 8435.27ms | 58581 | 640 | 62018.2 | 4449.37 | 0.173914 | 0.302782 | 1.03764 | 0.162834 | 0.000171397 | 0 | 0 | 1(Win) | true |
| Glaze | 3822.5 | 0.231932 | 8906.24ms | 58581 | 2560 | 2.94157e+06 | 14615.3 | 0.320161 | 0.971597 | 2.57515 | 0.383265 | 0.000235225 | 0 | 0 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12909 | 0.373137 | 8385.96ms | 58581 | 1280 | 333794 | 4327.79 | 0.099998 | 0.293221 | 1.02825 | 0.160684 | 8.75257e-05 | 0 | 0 | 1(Win) | true |
| Glaze | 4233.64 | 0.252404 | 8857.95ms | 58581 | 2560 | 2.84e+06 | 13196 | 0.24554 | 0.873279 | 2.49263 | 0.365887 | 0.000130782 | 0 | 0 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1630.45 | 0.37919 | 5065.84ms | 65103 | 320 | 6.67195e+06 | 38079.8 | 0.314676 | 2.23839 | 7.60551 | 1.47959 | 0.0058345 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1517.18 | 0.175795 | 5138.06ms | 65103 | 1280 | 6.62443e+06 | 40922.6 | 0.191794 | 2.41335 | 8.1324 | 1.51535 | 0.00547693 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1304.11 | 0.311703 | 5297.36ms | 65103 | 320 | 7.04707e+06 | 47608.9 | 0.074753 | 2.80852 | 7.87027 | 1.43591 | 0.0130598 | 0 | 0 | 3(Loss) | true |
| Glaze | 1161.15 | 0.184175 | 5477.89ms | 65103 | 640 | 6.20681e+06 | 53470.3 | 0.00995687 | 3.15408 | 10.8338 | 2.09534 | 0.0175364 | 0 | 0 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2237.22 | 0.149086 | 9978.25ms | 65103 | 2560 | 4.38228e+06 | 27751.9 | 0.124602 | 1.64341 | 5.77732 | 1.06174 | 0.00423746 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1987.65 | 0.183949 | 5062.22ms | 65103 | 1280 | 4.22597e+06 | 31236.4 | 0.145776 | 1.84779 | 6.30659 | 1.09841 | 0.00401276 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1653.79 | 0.245196 | 5252.42ms | 65103 | 640 | 5.42313e+06 | 37542.3 | 0.011684 | 2.22837 | 6.18237 | 1.05514 | 0.0117095 | 0 | 0 | 3(Loss) | true |
| Glaze | 1459.21 | 0.138443 | 5394.37ms | 65103 | 1280 | 4.44138e+06 | 42548.4 | 0.0621645 | 2.51916 | 8.99226 | 1.67481 | 0.0146472 | 0 | 0 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12512 | 0.313541 | 8469.16ms | 78778 | 1280 | 453687 | 6004.53 | 0.0125702 | 0.299875 | 1.09314 | 0.184836 | 0.000128575 | 0 | 0 | 1(Win) | true |
| Glaze | 2954.64 | 0.275229 | 9470.87ms | 78778 | 1280 | 6.26901e+06 | 25427.3 | 0.490492 | 1.2418 | 2.96643 | 0.473483 | 0.000414813 | 0 | 0 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12919.6 | 0.297464 | 8462.09ms | 78778 | 1280 | 382995 | 5815.1 | 0.0672059 | 0.29105 | 1.08643 | 0.183325 | 6.73372e-05 | 0 | 0 | 1(Win) | true |
| Glaze | 3277.16 | 0.290799 | 9327.79ms | 78778 | 1280 | 5.68868e+06 | 22924.9 | 0.448925 | 1.1261 | 2.89696 | 0.458491 | 0.000349697 | 0 | 0 | 2(Loss) | true |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7521.93 | 0.263023 | 8501.2ms | 53331 | 2560 | 809707 | 6761.61 | 0.228199 | 0.497764 | 1.80912 | 0.240967 | 0.000579979 | 0 | 0 | 1(Win) | true |
| Jsonifier | 6732.61 | 0.23882 | 8508.3ms | 53331 | 2560 | 833249 | 7554.34 | 0.401781 | 0.553148 | 1.58649 | 0.301157 | 0.000589926 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 6023.01 | 0.243444 | 8614.38ms | 53331 | 2560 | 1.08186e+06 | 8444.35 | 0.0502395 | 0.618655 | 2.2801 | 0.373816 | 0.00112909 | 0 | 0 | 3(Loss) | true |
| Glaze | 5594.88 | 0.360201 | 8610.52ms | 53331 | 640 | 686193 | 9090.52 | 0.010879 | 0.665338 | 2.82661 | 0.457426 | 0.000964144 | 0 | 0 | 4(Loss) | true |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7988.43 | 0.5616 | 8523.18ms | 53331 | 640 | 818222 | 6366.76 | 0.0442043 | 0.468714 | 1.73014 | 0.222722 | 0.000533607 | 0 | 0 | 1(Win) | true |
| Jsonifier | 7186.96 | 0.284943 | 8549.61ms | 53331 | 640 | 260235 | 7076.76 | 0.0397365 | 0.521806 | 1.51645 | 0.284637 | 0.000495725 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 6832.19 | 0.20871 | 8570.39ms | 53331 | 30 | 7241.84 | 7444.23 | 1.17662 | 0.554247 | 2.11819 | 0.33624 | 0.00109817 | 0 | 0 | 3(Loss) | true |
| Glaze | 6117 | 0.268206 | 8606.82ms | 53331 | 1280 | 636546 | 8314.6 | 0.0614223 | 0.607658 | 2.66018 | 0.41895 | 0.000962562 | 0 | 0 | 4(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7757.34 | 0.399054 | 8532.65ms | 65103 | 1280 | 1.30572e+06 | 8003.65 | 0.058523 | 0.481065 | 1.68942 | 0.211481 | 0.000551638 | 0 | 0 | 1(Win) | true |
| Jsonifier | 7005.34 | 0.292597 | 8570.4ms | 65103 | 1280 | 860786 | 8862.82 | 0.212077 | 0.533806 | 1.76227 | 0.314041 | 0.000456632 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 6637.04 | 0.286869 | 8600.97ms | 65103 | 1280 | 921789 | 9354.63 | 0.2053 | 0.562813 | 2.03258 | 0.321614 | 0.00112876 | 0 | 0 | 3(Loss) | true |
| Glaze | 5503.66 | 0.338049 | 8709.09ms | 65103 | 640 | 930760 | 11281 | 0.115754 | 0.67518 | 2.94467 | 0.495937 | 0.00130762 | 0 | 0 | 4(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8199.45 | 0.324395 | 8543.76ms | 65103 | 30 | 18101 | 7572.1 | 0.329481 | 0.45762 | 1.63209 | 0.197948 | 0.000549898 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 7383.85 | 0.341382 | 8601.65ms | 65103 | 640 | 527350 | 8408.5 | 0.29579 | 0.509004 | 1.88039 | 0.287007 | 0.00107803 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 7280.82 | 0.28718 | 8609.3ms | 65103 | 1280 | 767644 | 8527.48 | 0.303036 | 0.511277 | 1.70676 | 0.300862 | 0.000406087 | 0 | 0 | 3(Loss) | true |
| Glaze | 5990.23 | 0.255588 | 8715.84ms | 65103 | 40 | 28070.9 | 10364.7 | 0.0196943 | 0.621702 | 2.81386 | 0.465478 | 0.00125071 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1909.46 | 0.418233 | 8431.98ms | 11812 | 30 | 18263.4 | 5899.47 | 0.151656 | 1.98822 | 8.97308 | 1.67804 | 0.00373067 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1382.29 | 0.229672 | 8519.6ms | 11812 | 2560 | 896823 | 8149.38 | 0.29954 | 2.69927 | 11.8877 | 2.29694 | 0.00549755 | 0 | 0 | 2(Loss) | true |
| Glaze | 1291.88 | 0.192223 | 8587.79ms | 11812 | 2560 | 719209 | 8719.73 | 0.103325 | 2.87513 | 13.945 | 2.71512 | 0.002161 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1043.45 | 0.216481 | 8681.04ms | 11812 | 40 | 21847.9 | 10795.8 | 0.254837 | 3.60321 | 15.4901 | 2.88587 | 0.00572088 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2207.42 | 0.474139 | 8433.29ms | 11812 | 1280 | 749377 | 5103.16 | 0.0202958 | 1.70052 | 8.04546 | 1.46038 | 0.00233257 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1572.59 | 0.167266 | 8564.9ms | 11812 | 80 | 11484.7 | 7163.2 | 0.0817342 | 2.39861 | 10.9665 | 2.08 | 0.00483089 | 0 | 0 | 2(Loss) | true |
| Glaze | 1458.47 | 0.164152 | 8564.97ms | 11812 | 2560 | 411517 | 7723.73 | 0.385571 | 2.57091 | 12.834 | 2.46453 | 0.00209347 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1103.71 | 0.271974 | 8701.55ms | 11812 | 1280 | 986281 | 10206.3 | 0.24383 | 3.37329 | 14.6594 | 2.69887 | 0.00530585 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7593.73 | 0.496298 | 8287ms | 11812 | 1280 | 69379.4 | 1483.43 | 0.162525 | 0.52633 | 2.19429 | 0.297663 | 0.000849705 | 0 | 0 | 1(Win) | true |
| Glaze | 2631.56 | 0.31867 | 8352.15ms | 11812 | 2560 | 476369 | 4280.66 | 0.057083 | 1.44394 | 5.66399 | 0.827549 | 0.00135198 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7971.2 | 0.150826 | 8168.37ms | 11812 | 80 | 363.445 | 1413.19 | 0.167455 | 0.511678 | 2.14697 | 0.286912 | 0.000425415 | 0 | 0 | 1(Win) | true |
| Glaze | 3064.78 | 1.60047 | 8380.61ms | 11812 | 160 | 553686 | 3675.57 | 0.343828 | 1.24329 | 5.36243 | 0.765324 | 0.000890514 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2738.27 | 0.26034 | 8595.55ms | 25388 | 40 | 21195.6 | 8842.02 | 0.0758112 | 1.37756 | 5.88053 | 1.05735 | 0.00146034 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2301.97 | 0.275984 | 8655.47ms | 25388 | 1280 | 1.07854e+06 | 10517.9 | 0.0240974 | 1.61865 | 6.3649 | 1.18095 | 0.00382593 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2061.85 | 0.163067 | 8710.72ms | 25388 | 2560 | 938676 | 11742.8 | 0.0601072 | 1.80458 | 7.63241 | 1.37703 | 0.00270606 | 0 | 0 | 3(Loss) | true |
| Glaze | 1723.53 | 0.145563 | 8829.34ms | 25388 | 2560 | 1.07044e+06 | 14047.8 | 0.269556 | 2.15878 | 9.62727 | 1.90708 | 0.00539313 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2939.52 | 0.309608 | 8581.2ms | 25388 | 1280 | 832413 | 8236.67 | 0.142565 | 1.26983 | 5.49027 | 0.965653 | 0.00125505 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2498.58 | 0.184145 | 8684.68ms | 25388 | 30 | 9552.41 | 9690.27 | 0.0797415 | 1.50982 | 5.97511 | 1.08925 | 0.00392837 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2234.87 | 0.199577 | 8705.03ms | 25388 | 80 | 37399.4 | 10833.7 | 0.0490128 | 1.67721 | 7.23172 | 1.28695 | 0.00237612 | 0 | 0 | 3(Loss) | true |
| Glaze | 1860.31 | 0.393007 | 8906.31ms | 25388 | 160 | 418609 | 13015 | 0.0259249 | 2.00188 | 9.12801 | 1.79514 | 0.00546912 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12282.3 | 0.152932 | 8252.89ms | 31235 | 160 | 2201.1 | 2425.28 | 0.112226 | 0.320432 | 1.52268 | 0.24607 | 0.000368177 | 0 | 0 | 1(Win) | true |
| Glaze | 3571 | 0.224273 | 8510.34ms | 31235 | 2560 | 895974 | 8341.64 | 0.102795 | 1.04852 | 3.7068 | 0.635025 | 0.00205986 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13381.7 | 0.315535 | 8228.81ms | 31235 | 2560 | 126297 | 2226.02 | 0.180402 | 0.293218 | 1.50389 | 0.241684 | 0.000216591 | 0 | 0 | 1(Win) | true |
| Glaze | 4112.05 | 0.481134 | 8489.9ms | 31235 | 320 | 388730 | 7244.08 | 0.0538229 | 0.916654 | 3.5725 | 0.606243 | 0.00189091 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2563.23 | 0.137339 | 8336.11ms | 11812 | 40 | 1457.2 | 4394.77 | 0.0134611 | 1.49504 | 6.62851 | 1.22841 | 0.00356841 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2196.06 | 0.299771 | 8414.34ms | 11812 | 2560 | 605309 | 5129.55 | 0.049847 | 1.7181 | 6.34414 | 1.13588 | 0.00228515 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2059.65 | 0.30036 | 8403.07ms | 11812 | 40 | 10794.5 | 5469.27 | 0.0336843 | 1.8488 | 7.9299 | 1.53302 | 0.00249111 | 0 | 0 | 3(Loss) | true |
| Glaze | 1876.26 | 0.494794 | 8447.68ms | 11812 | 640 | 564797 | 6003.88 | 0.189977 | 2.00203 | 8.90586 | 1.63046 | 0.00445508 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2619.3 | 0.247675 | 8336.79ms | 11812 | 2560 | 290455 | 4300.69 | 0.14775 | 1.45425 | 6.49882 | 1.19353 | 0.00338619 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2258.24 | 0.275625 | 8377.99ms | 11812 | 2560 | 483931 | 4988.31 | 0.470477 | 1.6746 | 6.21428 | 1.101 | 0.00214338 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2089.77 | 0.323169 | 8370.61ms | 11812 | 160 | 48554.8 | 5390.46 | 0.463595 | 1.82331 | 7.78844 | 1.49627 | 0.00219639 | 0 | 0 | 3(Loss) | true |
| Glaze | 1892.61 | 0.217034 | 8424.56ms | 11812 | 1280 | 213596 | 5951.99 | 0.451503 | 1.99966 | 8.72096 | 1.585 | 0.00426546 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4326.04 | 0.357124 | 8421.64ms | 25388 | 1280 | 511358 | 5596.78 | 0.812125 | 0.871802 | 3.6457 | 0.628565 | 0.00182114 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3828.13 | 0.263457 | 8459.66ms | 25388 | 2560 | 710790 | 6324.72 | 0.293262 | 0.981603 | 4.10997 | 0.746455 | 0.00121037 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3141.11 | 0.214832 | 8458.6ms | 25388 | 2560 | 701985 | 7708.07 | 0.216012 | 1.19288 | 4.56948 | 0.775367 | 0.00172836 | 0 | 0 | 3(Loss) | true |
| Glaze | 2573.4 | 0.159432 | 8558.61ms | 25388 | 2560 | 576011 | 9408.51 | 0.100344 | 1.45386 | 6.60907 | 1.22239 | 0.00436587 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4448.96 | 0.610138 | 8387.63ms | 25388 | 2560 | 2.82251e+06 | 5442.14 | 0.400358 | 0.844081 | 3.58536 | 0.612337 | 0.00171989 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3876.16 | 0.256992 | 8436.19ms | 25388 | 2560 | 659678 | 6246.35 | 0.295304 | 0.969706 | 4.04415 | 0.729361 | 0.00108223 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3230.49 | 0.478963 | 8472.76ms | 25388 | 160 | 206178 | 7494.79 | 0.000750527 | 1.16646 | 4.50898 | 0.759138 | 0.00162158 | 0 | 0 | 3(Loss) | true |
| Glaze | 2607.51 | 0.178738 | 8591.86ms | 25388 | 2560 | 705145 | 9285.43 | 0.104469 | 1.43271 | 6.52269 | 1.20124 | 0.00415877 | 0 | 0 | 4(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2025.02 | 0.148724 | 5343.06ms | 108313 | 640 | 3.68339e+06 | 51009.6 | 0.0671219 | 1.82479 | 8.42915 | 1.69329 | 0.00301412 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1895.51 | 0.1638 | 5420.05ms | 108313 | 640 | 5.09936e+06 | 54494.6 | 0.040369 | 1.94739 | 9.2651 | 1.88458 | 0.00273677 | 0 | 0 | 2(Loss) | true |
| Glaze | 1743.22 | 0.116118 | 5552.06ms | 108313 | 1280 | 6.05989e+06 | 59255.5 | 0.0958642 | 2.11694 | 10.5647 | 1.88332 | 0.00281511 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1492.99 | 0.169306 | 5822.71ms | 108313 | 640 | 8.78157e+06 | 69186.8 | 0.0440375 | 2.46831 | 12.1515 | 1.86494 | 0.0021272 | 0 | 0 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2320.79 | 0.163344 | 5232.51ms | 108313 | 640 | 3.38278e+06 | 44508.6 | 0.142186 | 1.59269 | 7.67152 | 1.5111 | 0.00275328 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2154.47 | 0.189049 | 5361.48ms | 108313 | 640 | 5.25784e+06 | 47944.7 | 0.145743 | 1.71392 | 8.51115 | 1.70348 | 0.00229803 | 0 | 0 | 2(Loss) | true |
| Glaze | 1951.9 | 0.121608 | 5488ms | 108313 | 1280 | 5.30125e+06 | 52920.4 | 0.125123 | 1.8914 | 9.83851 | 1.70999 | 0.00250402 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1627.81 | 0.106806 | 5747.31ms | 108313 | 1280 | 5.87969e+06 | 63456.8 | 0.0491126 | 2.26757 | 11.5182 | 1.71427 | 0.00193747 | 0 | 0 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13929.5 | 0.21982 | 8511ms | 108313 | 30 | 7971.63 | 7415.6 | 0.0337241 | 0.271591 | 1.42709 | 0.210907 | 0.000271128 | 0 | 0 | 1(Win) | true |
| Glaze | 2735.9 | 0.305993 | 5005.55ms | 108313 | 1280 | 1.70843e+07 | 37755.6 | 0.420937 | 1.35081 | 3.26754 | 0.411511 | 0.000358661 | 0 | 0 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13900.4 | 0.296862 | 8515.46ms | 108313 | 1280 | 622912 | 7431.12 | 0.0776219 | 0.269116 | 1.42225 | 0.209809 | 0.000230098 | 0 | 0 | 1(Win) | true |
| Glaze | 2944.71 | 0.231503 | 9931.41ms | 108313 | 2560 | 1.68823e+07 | 35078.3 | 0.0605676 | 1.25498 | 3.21801 | 0.400866 | 0.000310843 | 0 | 0 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2951.09 | 0.109884 | 5580.63ms | 183677 | 1280 | 5.44532e+06 | 59357.1 | 0.11709 | 1.24939 | 6.18436 | 1.20754 | 0.00158803 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2885.73 | 0.150458 | 5618.19ms | 183677 | 640 | 5.33839e+06 | 60701.4 | 0.0690096 | 1.2793 | 5.98035 | 1.17082 | 0.00159705 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2405.56 | 0.107073 | 5912.88ms | 183677 | 1280 | 7.78115e+06 | 72817.9 | 0.20541 | 1.53269 | 7.48154 | 1.12384 | 0.00114368 | 0 | 0 | 3(Loss) | true |
| Glaze | 1967.96 | 0.0973697 | 6350.38ms | 183677 | 1280 | 9.61465e+06 | 89009.8 | 0.254867 | 1.87123 | 9.18306 | 1.72248 | 0.00275646 | 0 | 0 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3296.99 | 0.115411 | 5474.23ms | 183677 | 1280 | 4.81257e+06 | 53129.6 | 0.148532 | 1.1157 | 5.74266 | 1.10141 | 0.0013898 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3209.71 | 0.225222 | 5530.12ms | 183677 | 320 | 4.83446e+06 | 54574.4 | 0.423246 | 1.14897 | 5.53661 | 1.06429 | 0.00142191 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2598.76 | 0.213551 | 5871.54ms | 183677 | 320 | 6.63028e+06 | 67404.5 | 0.165758 | 1.42043 | 7.12139 | 1.03778 | 0.00106372 | 0 | 0 | 3(Loss) | true |
| Glaze | 2128.05 | 0.0972172 | 6244.79ms | 183677 | 1280 | 8.19675e+06 | 82313.8 | 0.1712 | 1.72664 | 8.76442 | 1.62287 | 0.00251771 | 0 | 0 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15930.4 | 0.293816 | 8817.17ms | 213963 | 80 | 113310 | 12808.9 | 0.010636 | 0.235749 | 1.27353 | 0.220996 | 0.000283343 | 0 | 0 | 1(Win) | true |
| Glaze | 3288.7 | 0.351057 | 5664.8ms | 213963 | 320 | 1.51822e+07 | 62046.1 | 0.0713576 | 1.12094 | 3.61879 | 0.568412 | 0.000793683 | 0 | 0 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16156.3 | 0.148483 | 8751.25ms | 213963 | 40 | 14067.2 | 12629.8 | 0.332328 | 0.232736 | 1.27094 | 0.220403 | 0.000261611 | 0 | 0 | 1(Win) | true |
| Glaze | 3762.28 | 0.525181 | 5482.44ms | 213963 | 320 | 2.59623e+07 | 54236 | 0.131606 | 0.972034 | 3.5878 | 0.561696 | 0.000802125 | 0 | 0 | 2(Loss) | true |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4862.84 | 0.374677 | 9172.22ms | 108313 | 2560 | 1.62157e+07 | 21241.8 | 0.106687 | 0.757148 | 3.43363 | 0.52015 | 0.00112808 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4730.49 | 0.193587 | 9252.64ms | 108313 | 1280 | 2.28723e+06 | 21836.1 | 0.127805 | 0.78249 | 3.72894 | 0.63864 | 0.000986688 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3390.99 | 0.104503 | 9649.75ms | 108313 | 2560 | 2.59422e+06 | 30461.7 | 0.0651074 | 1.08717 | 4.00424 | 0.982929 | 0.00153247 | 0 | 0 | 3(Loss) | true |
| Glaze | 3206.77 | 0.27231 | 9814.37ms | 108313 | 320 | 2.46209e+06 | 32211.7 | 0.0683838 | 1.14388 | 5.85363 | 1.14842 | 0.00126803 | 0 | 0 | 4(Loss) | true |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5150.89 | 0.175099 | 9159.82ms | 108313 | 1280 | 1.57825e+06 | 20053.9 | 0.152376 | 0.7204 | 3.27529 | 0.473877 | 0.00102537 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 5063.03 | 0.204191 | 9232.8ms | 108313 | 1280 | 2.22139e+06 | 20401.9 | 0.0122668 | 0.728182 | 3.54759 | 0.588046 | 0.000816521 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3512.93 | 0.104976 | 9617.09ms | 108313 | 2560 | 2.43915e+06 | 29404.3 | 0.13442 | 1.05144 | 3.84596 | 0.936656 | 0.0014267 | 0 | 0 | 3(Loss) | true |
| Glaze | 3460.35 | 0.10598 | 9650.01ms | 108313 | 2560 | 2.56217e+06 | 29851.1 | 0.0889995 | 1.06531 | 5.67242 | 1.09798 | 0.00107128 | 0 | 0 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 6806.78 | 0.123268 | 9406.83ms | 183677 | 2560 | 2.57612e+06 | 25734.4 | 0.120582 | 0.542711 | 2.51808 | 0.401504 | 0.000538345 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 6700.62 | 0.119071 | 9462.14ms | 183677 | 2560 | 2.48045e+06 | 26142.1 | 0.0803211 | 0.551762 | 2.35772 | 0.326024 | 0.000857786 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 4882.19 | 0.295923 | 9986.95ms | 183677 | 320 | 3.60734e+06 | 35879 | 0.0187139 | 0.752858 | 3.16163 | 0.720874 | 0.000904373 | 0 | 0 | 3(Loss) | true |
| Glaze | 3972.76 | 0.15608 | 5155.41ms | 183677 | 1280 | 6.06217e+06 | 44092.2 | 0.0693116 | 0.927616 | 4.97364 | 1.01831 | 0.000791454 | 0 | 0 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 7217.62 | 0.245678 | 9331.04ms | 183677 | 640 | 2.27528e+06 | 24269.5 | 0.03923 | 0.512065 | 2.41136 | 0.371712 | 0.000436568 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 6987.38 | 0.158066 | 9398.67ms | 183677 | 1280 | 2.00987e+06 | 25069.2 | 0.118805 | 0.529707 | 2.26434 | 0.298736 | 0.000801249 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 5067.64 | 0.202351 | 9920.11ms | 183677 | 640 | 3.13105e+06 | 34566 | 0.0237759 | 0.728182 | 3.06818 | 0.693587 | 0.000821755 | 0 | 0 | 3(Loss) | true |
| Glaze | 4192.46 | 0.221907 | 5160.63ms | 183677 | 320 | 2.75084e+06 | 41781.7 | 0.133209 | 0.880038 | 4.86692 | 0.988605 | 0.00070266 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 615.475 | 0.176334 | 9382.84ms | 1834197 | 80 | 2.00924e+09 | 2.84207e+06 | 0.0289612 | 5.92593 | 25.0089 | 5.53563 | 0.0307489 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 581.137 | 0.199727 | 9880.88ms | 1834197 | 40 | 1.44566e+09 | 3.01001e+06 | 0.00962078 | 6.25343 | 27.5498 | 6.1526 | 0.0339646 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 512.969 | 0.115361 | 5424.42ms | 1834197 | 40 | 6.18992e+08 | 3.41e+06 | 0.127453 | 7.10439 | 33.2529 | 5.97124 | 0.0224887 | 0 | 0 | 3(Loss) | true |
| Glaze | 497.364 | 0.130248 | 5557.13ms | 1834197 | 80 | 1.67871e+09 | 3.51699e+06 | 0.166125 | 7.33082 | 31.8726 | 6.51954 | 0.0354309 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 705.729 | 0.145497 | 9460.17ms | 1834197 | 40 | 5.20216e+08 | 2.47861e+06 | 0.121156 | 5.1536 | 22.0444 | 4.8407 | 0.0296377 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 660.481 | 0.0827148 | 9885.1ms | 1834197 | 160 | 7.67818e+08 | 2.64841e+06 | 0.325285 | 5.51716 | 24.5831 | 5.45705 | 0.0329354 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 581.366 | 0.0951186 | 5303.01ms | 1834197 | 80 | 6.55261e+08 | 3.00882e+06 | 0.310484 | 6.26879 | 30.2834 | 5.27679 | 0.0178571 | 0 | 0 | 3(Loss) | true |
| Glaze | 556.493 | 0.152418 | 5556.2ms | 1834197 | 30 | 6.88602e+08 | 3.14331e+06 | 0.33215 | 6.57078 | 28.9045 | 5.82269 | 0.0341284 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1544.95 | 0.0667187 | 8611.99ms | 1922245 | 320 | 2.00555e+08 | 1.18657e+06 | 0.0638454 | 2.35484 | 7.89086 | 1.13195 | 0.0032503 | 0 | 0 | 1(Win) | true |
| Glaze | 445.702 | 0.144456 | 6154.38ms | 1833577 | 40 | 1.28481e+09 | 3.92333e+06 | 0.00630186 | 8.18252 | 15.9331 | 0.996621 | 0.00224842 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1540.83 | 0.0951006 | 8587.37ms | 1922245 | 320 | 4.09663e+08 | 1.18975e+06 | 0.0778103 | 2.35232 | 7.89068 | 1.13191 | 0.00325769 | 0 | 0 | 1(Win) | true |
| Glaze | 463.344 | 0.158046 | 5966.47ms | 1833577 | 80 | 2.84607e+09 | 3.77395e+06 | 0.136455 | 7.92032 | 15.9321 | 0.996385 | 0.00148184 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2090.2 | 0.274607 | 5321.53ms | 7351818 | 40 | 3.39389e+09 | 3.35434e+06 | 0.211937 | 1.74187 | 7.38227 | 1.56366 | 0.00817141 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1837.84 | 0.303341 | 5974.25ms | 7351818 | 30 | 4.01753e+09 | 3.81494e+06 | 0.0789355 | 1.98213 | 8.90571 | 1.53951 | 0.00546053 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 1808.26 | 0.157723 | 6070.65ms | 7351818 | 40 | 1.49595e+09 | 3.87734e+06 | 0.365834 | 2.01522 | 8.84473 | 2.00204 | 0.00736473 | 0 | 0 | 3(Loss) | true |
| Glaze | 1515.05 | 0.118711 | 7231.13ms | 7351818 | 40 | 1.20721e+09 | 4.62773e+06 | 0.0996014 | 2.39993 | 11.002 | 2.24935 | 0.010126 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2348.64 | 0.124071 | 5307.5ms | 7351818 | 80 | 1.09746e+09 | 2.98524e+06 | 0.133081 | 1.55209 | 6.64184 | 1.3901 | 0.00788412 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2083.17 | 0.0893717 | 5844.79ms | 7351818 | 80 | 7.23821e+08 | 3.36566e+06 | 0.110981 | 1.74976 | 8.16386 | 1.36596 | 0.00431205 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2007.73 | 0.0564979 | 6073.99ms | 7351818 | 80 | 3.11409e+08 | 3.49212e+06 | 0.0483684 | 1.81218 | 8.1044 | 1.82843 | 0.00709109 | 0 | 0 | 3(Loss) | true |
| Glaze | 1641.4 | 0.118001 | 7201.76ms | 7351818 | 40 | 1.01622e+09 | 4.2715e+06 | 0.202625 | 2.22376 | 10.2617 | 2.07552 | 0.00972295 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5215.81 | 0.0932288 | 6247.18ms | 10018896 | 160 | 4.66677e+08 | 1.83188e+06 | 0.192869 | 0.698683 | 2.30583 | 0.413083 | 0.000699068 | 0 | 0 | 1(Win) | true |
| Glaze | 2074.94 | 0.0809405 | 7166.06ms | 9930228 | 40 | 5.4588e+08 | 4.56407e+06 | 0.00859429 | 1.75702 | 4.20003 | 0.472535 | 0.00120258 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5277.94 | 0.0669624 | 6185.55ms | 10018896 | 160 | 2.35121e+08 | 1.81032e+06 | 0.104414 | 0.68982 | 2.29283 | 0.411975 | 0.000683724 | 0 | 0 | 1(Win) | true |
| Glaze | 2726 | 0.339733 | 5471.27ms | 9930228 | 30 | 4.17892e+09 | 3.47402e+06 | 0.0433605 | 1.33675 | 4.19967 | 0.472452 | 0.00119776 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20768.6 | 0.328869 | 6393.76ms | 1834197 | 320 | 2.45512e+07 | 84224.6 | 0.677568 | 0.17581 | 0.534079 | 0.0475386 | 6.44867e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 13005.2 | 0.178135 | 7702.71ms | 1834197 | 640 | 3.67397e+07 | 134502 | 0.0258526 | 0.282263 | 0.973276 | 0.0791432 | 1.18035e-05 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 3953.36 | 0.248377 | 7867.02ms | 1834197 | 640 | 7.72968e+08 | 442466 | 0.149495 | 0.922807 | 4.0642 | 0.783637 | 0.000183495 | 0 | 0 | 3(Loss) | true |
| Jsonifier (two-stage) | 3876.69 | 0.14247 | 7978.97ms | 1834197 | 640 | 2.64481e+08 | 451217 | 0.112751 | 0.941521 | 2.82139 | 0.220862 | 9.27168e-05 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21027.6 | 0.389053 | 6388.24ms | 1834197 | 320 | 3.35182e+07 | 83187.2 | 0.379126 | 0.174498 | 0.533864 | 0.0474884 | 4.6444e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 12999.8 | 0.143988 | 7716.35ms | 1834197 | 1280 | 4.80492e+07 | 134558 | 0.125035 | 0.282028 | 0.973061 | 0.0790952 | 1.01594e-05 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 4098.46 | 0.441303 | 7715.43ms | 1834197 | 320 | 1.13521e+09 | 426801 | 0.188235 | 0.890294 | 4.06399 | 0.783588 | 0.000182474 | 0 | 0 | 3(Loss) | true |
| Jsonifier (two-stage) | 3883.07 | 0.171988 | 7996.29ms | 1834197 | 320 | 1.92083e+08 | 450475 | 0.0224463 | 0.940954 | 2.82117 | 0.220812 | 9.04977e-05 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21246.6 | 0.186914 | 6439.63ms | 7351818 | 320 | 1.21744e+08 | 329993 | 0.1604 | 0.172362 | 0.547804 | 0.0470859 | 1.70409e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 11123.1 | 0.198909 | 5094.44ms | 7351818 | 160 | 2.51515e+08 | 630329 | 0.204713 | 0.328066 | 0.970066 | 0.0784045 | 2.49088e-06 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 9666.06 | 0.114646 | 5698.47ms | 7351818 | 320 | 2.21288e+08 | 725346 | 0.0447927 | 0.377127 | 1.18377 | 0.0770249 | 2.4658e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 8594.17 | 0.0766125 | 6270.97ms | 7351818 | 320 | 1.25006e+08 | 815814 | 0.0225093 | 0.423263 | 1.62336 | 0.24528 | 2.95463e-06 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21205.7 | 0.132733 | 6460.46ms | 7351818 | 640 | 1.2326e+08 | 330630 | 0.113676 | 0.172685 | 0.547748 | 0.0470734 | 1.29496e-06 | 0 | 0 | 1(Win) | true |
| Glaze | 11338.6 | 0.287194 | 5024.19ms | 7351818 | 80 | 2.52299e+08 | 618354 | 0.469103 | 0.321485 | 0.970012 | 0.0783925 | 2.29195e-06 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 9660.76 | 0.168324 | 5691.56ms | 7351818 | 80 | 1.19385e+08 | 725744 | 0.119893 | 0.377033 | 1.18371 | 0.0770123 | 2.03521e-06 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 8573.98 | 0.084871 | 6280.97ms | 7351818 | 320 | 1.54132e+08 | 817735 | 0.0801586 | 0.423857 | 1.6233 | 0.245267 | 2.8084e-06 | 0 | 0 | 4(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1171.53 | 0.159031 | 8860.2ms | 650573 | 160 | 1.13494e+08 | 529595 | 0.0747712 | 3.12585 | 16.9179 | 3.2305 | 0.0076 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1066.16 | 0.140082 | 9631.06ms | 650573 | 320 | 2.1265e+08 | 581937 | 0.00146925 | 3.42705 | 18.005 | 3.65822 | 0.00963252 | 0 | 0 | 2(Loss) | true |
| Glaze | 992.753 | 0.158264 | 5028.23ms | 650573 | 320 | 3.13057e+08 | 624964 | 0.141507 | 3.68877 | 18.756 | 3.62701 | 0.0104294 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 921.991 | 0.144314 | 5361.34ms | 650573 | 160 | 1.50895e+08 | 672930 | 0.0267382 | 3.96305 | 20.1858 | 3.22227 | 0.00736525 | 0 | 0 | 4(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1280.13 | 0.120345 | 8801.29ms | 650573 | 320 | 1.08865e+08 | 484664 | 0.114861 | 2.86416 | 15.8213 | 2.97753 | 0.00635077 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1156.05 | 0.154979 | 9626.53ms | 650573 | 160 | 1.1069e+08 | 536685 | 0.139512 | 3.16247 | 16.9083 | 3.40528 | 0.00888766 | 0 | 0 | 2(Loss) | true |
| Glaze | 1125.42 | 0.0810542 | 9585.88ms | 650573 | 320 | 6.38941e+07 | 551290 | 0.0762663 | 3.26609 | 17.5472 | 3.35663 | 0.00992791 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1034.26 | 0.130071 | 5117.23ms | 650573 | 320 | 1.94824e+08 | 599883 | 0.147894 | 3.53827 | 18.9411 | 2.94357 | 0.00615598 | 0 | 0 | 4(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1463.94 | 0.108002 | 7520.29ms | 657773 | 320 | 6.8537e+07 | 428503 | 0.0047022 | 2.51074 | 10.9374 | 1.01067 | 0.000194453 | 0 | 0 | 1(Win) | true |
| Glaze | 660.31 | 0.0909332 | 6950.94ms | 642692 | 160 | 1.13992e+08 | 928229 | 0.00863061 | 5.54699 | 11.0316 | 0.719743 | 0.000330884 | 0 | 0 | 2(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1464.75 | 0.0849931 | 7524.4ms | 657773 | 640 | 8.47951e+07 | 428264 | 0.0283678 | 2.50767 | 10.9366 | 1.01048 | 0.000185622 | 0 | 0 | 1(Win) | true |
| Glaze | 689.178 | 0.0495293 | 6644.16ms | 642692 | 320 | 6.20894e+07 | 889348 | 0.0106078 | 5.3356 | 11.0295 | 0.719257 | 0.000304301 | 0 | 0 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1656.67 | 0.0883975 | 10058.7ms | 1066167 | 640 | 1.88382e+08 | 613748 | 0.10467 | 2.20212 | 11.2992 | 2.25209 | 0.00590987 | 0 | 0 | 1(Win) | true |
| Jsonifier | 1596.53 | 0.158098 | 5114.69ms | 1066167 | 160 | 1.62205e+08 | 636865 | 0.0309389 | 2.28952 | 12.4732 | 2.34122 | 0.00478723 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1461.54 | 0.102934 | 5527.22ms | 1066167 | 320 | 1.64097e+08 | 695688 | 0.0884666 | 2.48999 | 12.6245 | 1.99033 | 0.00431951 | 0 | 0 | 3(Loss) | true |
| Glaze | 1355.88 | 0.249868 | 5854.22ms | 1066167 | 40 | 1.4044e+08 | 749902 | 0.00303604 | 2.70077 | 14.6353 | 3.01625 | 0.00659439 | 0 | 0 | 4(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1788.52 | 0.0953805 | 10047.1ms | 1066167 | 640 | 1.88175e+08 | 568502 | 0.00312159 | 2.03962 | 10.6298 | 2.09795 | 0.00532244 | 0 | 0 | 1(Win) | true |
| Jsonifier | 1699.22 | 0.213114 | 5127.21ms | 1066167 | 320 | 5.20385e+08 | 598377 | 0.130166 | 2.1507 | 11.8039 | 2.18706 | 0.00458256 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1645.81 | 0.22851 | 5252.29ms | 1066167 | 160 | 3.18875e+08 | 617796 | 0.404666 | 2.21934 | 11.8647 | 1.82044 | 0.00356188 | 0 | 0 | 3(Loss) | true |
| Glaze | 1500.54 | 0.169944 | 5612.11ms | 1066167 | 80 | 1.06085e+08 | 677608 | 0.0923686 | 2.44228 | 13.898 | 2.85152 | 0.00596124 | 0 | 0 | 4(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2530.29 | 0.0826962 | 8142.02ms | 1241040 | 640 | 9.57592e+07 | 467751 | 0.112932 | 1.44449 | 6.34303 | 0.69789 | 0.000123607 | 0 | 0 | 1(Win) | true |
| Glaze | 1147.09 | 0.0846153 | 7523.53ms | 1225970 | 320 | 2.3802e+08 | 1.01925e+06 | 0.0559318 | 3.1649 | 6.84771 | 0.612279 | 0.000214126 | 0 | 0 | 2(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2526.09 | 0.157944 | 8159.2ms | 1241040 | 640 | 3.50478e+08 | 468529 | 0.00417113 | 1.44526 | 6.33669 | 0.697719 | 0.000120647 | 0 | 0 | 1(Win) | true |
| Glaze | 1210.62 | 0.0541221 | 7174.13ms | 1225970 | 320 | 8.74258e+07 | 965763 | 0.0204161 | 3.0222 | 6.84611 | 0.611907 | 0.000205095 | 0 | 0 | 2(Loss) | true |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2914.87 | 0.0972323 | 9555.51ms | 650573 | 640 | 2.74129e+07 | 212852 | 0.103007 | 1.26269 | 7.19953 | 1.27332 | 0.00147961 | 0 | 0 | 1(Win) | true |
| Glaze | 2349.74 | 0.115088 | 5436.9ms | 650573 | 640 | 5.91003e+07 | 264044 | 0.0720369 | 1.55023 | 7.7319 | 1.46657 | 0.00260216 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 2251.04 | 0.128416 | 5694.87ms | 650573 | 640 | 8.01755e+07 | 275622 | 0.212442 | 1.62496 | 8.70809 | 1.54324 | 0.00193023 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1863.53 | 0.172395 | 6415.35ms | 650573 | 320 | 1.05419e+08 | 332936 | 0.188435 | 1.96795 | 10.344 | 1.53483 | 0.00145462 | 0 | 0 | 4(Loss) | true |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2922.73 | 0.163718 | 9534.13ms | 650573 | 320 | 3.86508e+07 | 212279 | 0.0943957 | 1.25843 | 7.1978 | 1.27292 | 0.00146346 | 0 | 0 | 1(Win) | true |
| Glaze | 2509.7 | 0.118677 | 5174.07ms | 650573 | 320 | 2.75442e+07 | 247214 | 0.426345 | 1.45682 | 7.70972 | 1.46212 | 0.0025751 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 2255.21 | 0.177282 | 5715.76ms | 650573 | 320 | 7.61204e+07 | 275112 | 0.368105 | 1.62021 | 8.70636 | 1.54284 | 0.00194635 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2036.15 | 0.113862 | 5996.29ms | 650573 | 640 | 7.70385e+07 | 304709 | 0.121658 | 1.80219 | 10.3215 | 1.53018 | 0.00143961 | 0 | 0 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3406.42 | 0.189162 | 5902.8ms | 1066167 | 640 | 2.04032e+08 | 298488 | 0.33079 | 1.07619 | 5.66279 | 0.98703 | 0.000943633 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3316.6 | 0.174295 | 6137.3ms | 1066167 | 320 | 9.13659e+07 | 306572 | 0.0346862 | 1.10171 | 5.59151 | 0.951414 | 0.00114769 | 0 | 0 | 2(Loss) | true |
| Glaze | 3044.98 | 0.201607 | 6366.03ms | 1066167 | 320 | 1.45024e+08 | 333919 | 0.174372 | 1.19486 | 6.61305 | 1.34543 | 0.00164823 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2804.16 | 0.145961 | 6868.86ms | 1066167 | 640 | 1.79267e+08 | 362595 | 0.266897 | 1.29587 | 6.61858 | 0.960764 | 0.000869178 | 0 | 0 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3410.91 | 0.260752 | 5900.21ms | 1066167 | 320 | 1.93337e+08 | 298095 | 0.134473 | 1.07566 | 5.66173 | 0.986784 | 0.000938678 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3330.59 | 0.249197 | 6112.53ms | 1066167 | 160 | 9.26008e+07 | 305284 | 0.0953223 | 1.09842 | 5.59045 | 0.951167 | 0.00113859 | 0 | 0 | 2(Loss) | true |
| Glaze | 3177.16 | 0.113928 | 6114.11ms | 1066167 | 640 | 8.5077e+07 | 320027 | 0.200484 | 1.15739 | 6.59952 | 1.34271 | 0.00161901 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 3004.41 | 0.169626 | 6511.9ms | 1066167 | 320 | 1.05455e+08 | 338428 | 0.24415 | 1.20859 | 6.60482 | 0.957929 | 0.000894372 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1298.23 | 0.0800622 | 9771.04ms | 8588350 | 80 | 2.04108e+09 | 6.30895e+06 | 0.176914 | 2.80248 | 9.45443 | 1.93905 | 0.0187985 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1188.34 | 0.0749319 | 10660.5ms | 8588350 | 80 | 2.13383e+09 | 6.89237e+06 | 0.327682 | 3.05266 | 10.3187 | 2.03888 | 0.0215874 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1059.84 | 0.086999 | 5571.13ms | 8588350 | 40 | 1.80812e+09 | 7.72803e+06 | 0.480385 | 3.43404 | 10.862 | 2.11617 | 0.0253133 | 0 | 0 | 3(Loss) | true |
| Glaze | 1007.04 | 0.174191 | 5831.02ms | 8588350 | 30 | 6.02143e+09 | 8.13325e+06 | 0.122436 | 3.58601 | 13.5341 | 2.65192 | 0.0273048 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1977.41 | 0.120363 | 9344.9ms | 8588350 | 30 | 7.45651e+08 | 4.14203e+06 | 0.100341 | 1.8318 | 6.66128 | 1.28149 | 0.0116241 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1756.68 | 0.0896515 | 10087.8ms | 8588350 | 30 | 5.24167e+08 | 4.66247e+06 | 0.00439519 | 2.07163 | 7.52579 | 1.38138 | 0.0143972 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1549.95 | 0.0844569 | 5202.99ms | 8588350 | 30 | 5.97553e+08 | 5.28436e+06 | 0.330639 | 2.34876 | 7.94397 | 1.43034 | 0.0159372 | 0 | 0 | 3(Loss) | true |
| Glaze | 1424.85 | 0.143068 | 5517.17ms | 8588350 | 40 | 2.70534e+09 | 5.7483e+06 | 0.693472 | 2.54714 | 10.6149 | 1.96485 | 0.0185828 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8334.65 | 0.158073 | 7336.99ms | 8588566 | 40 | 9.65255e+07 | 982728 | 0.0459097 | 0.437519 | 0.904556 | 0.140072 | 0.00624882 | 0 | 0 | 1(Win) | true |
| Glaze | 2784.54 | 0.106002 | 9705.75ms | 8588562 | 160 | 1.55553e+09 | 2.94148e+06 | 0.0379883 | 1.30812 | 2.50045 | 0.365737 | 0.0123426 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8355.95 | 0.0504109 | 7329.84ms | 8588566 | 320 | 7.81357e+07 | 980223 | 0.076666 | 0.436018 | 0.904516 | 0.140063 | 0.00624089 | 0 | 0 | 1(Win) | true |
| Glaze | 3962.2 | 0.167472 | 6980.57ms | 8588562 | 160 | 1.91766e+09 | 2.06721e+06 | 0.147106 | 0.918425 | 2.49922 | 0.365457 | 0.0123263 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1460.49 | 0.142629 | 10472.1ms | 10377903 | 80 | 7.47364e+09 | 6.77661e+06 | 0.353796 | 2.49536 | 8.6612 | 1.73532 | 0.015648 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1344.33 | 0.0851565 | 5302.47ms | 10377903 | 40 | 1.57217e+09 | 7.36211e+06 | 0.400977 | 2.70783 | 9.07441 | 1.76534 | 0.0168727 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1266.72 | 0.279774 | 5630.29ms | 10377903 | 40 | 1.91131e+10 | 7.8132e+06 | 1.10341 | 2.87459 | 9.12779 | 1.76235 | 0.0200499 | 0 | 0 | 3(Loss) | true |
| Glaze | 1088.25 | 0.13317 | 6617.23ms | 10377903 | 30 | 4.40041e+09 | 9.09452e+06 | 1.91226 | 3.34613 | 12.6026 | 2.48873 | 0.0241884 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2190.31 | 0.0416258 | 9913.53ms | 10377903 | 80 | 2.83025e+08 | 4.5186e+06 | 0.0977813 | 1.6644 | 6.3497 | 1.19119 | 0.00970125 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1923.52 | 0.0481756 | 5068.3ms | 10377903 | 30 | 1.84333e+08 | 5.14533e+06 | 0.578637 | 1.89611 | 6.76287 | 1.22116 | 0.0109273 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1852.44 | 0.071805 | 5248.94ms | 10377903 | 40 | 5.88708e+08 | 5.34275e+06 | 0.201588 | 1.96773 | 6.71308 | 1.19489 | 0.012232 | 0 | 0 | 3(Loss) | true |
| Glaze | 1446.8 | 0.222025 | 6259.78ms | 10377903 | 40 | 9.22707e+09 | 6.84069e+06 | 0.815947 | 2.51729 | 10.1859 | 1.9202 | 0.0168234 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3356.29 | 0.0615826 | 5026.71ms | 11078530 | 30 | 1.12741e+08 | 3.14791e+06 | 0.0151146 | 1.08817 | 2.75479 | 0.34626 | 0.0155434 | 0 | 0 | 1(Win) | true |
| Glaze | 2727.36 | 0.166037 | 6055.59ms | 11078526 | 80 | 3.30963e+09 | 3.87382e+06 | 0.247621 | 1.33851 | 2.86221 | 0.444028 | 0.00970952 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7289.53 | 0.135544 | 5081.24ms | 11078530 | 40 | 1.54379e+08 | 1.44938e+06 | 0.00456997 | 0.500726 | 1.06015 | 0.174775 | 0.00642265 | 0 | 0 | 1(Win) | true |
| Glaze | 3762.97 | 0.343612 | 9312.06ms | 11078526 | 30 | 2.79229e+09 | 2.80771e+06 | 0.326954 | 0.970218 | 2.86124 | 0.443812 | 0.00970683 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5171.77 | 0.213514 | 5483.68ms | 8588350 | 40 | 4.57355e+08 | 1.58369e+06 | 0.0914128 | 0.705037 | 2.17956 | 0.340548 | 0.00494162 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4460.72 | 0.0601604 | 6270.89ms | 8588350 | 160 | 1.95232e+08 | 1.83614e+06 | 0.0219163 | 0.818875 | 2.3633 | 0.381459 | 0.00659259 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3470.92 | 0.0495282 | 7893.33ms | 8588350 | 160 | 2.18552e+08 | 2.35975e+06 | 0.00657496 | 1.05239 | 2.40489 | 0.476036 | 0.00597675 | 0 | 0 | 3(Loss) | true |
| Glaze | 3069.18 | 0.11873 | 8860.07ms | 8588350 | 160 | 1.60625e+09 | 2.66862e+06 | 0.0274596 | 1.19042 | 4.34734 | 0.734877 | 0.00709977 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5759.77 | 0.119496 | 5366.84ms | 8588350 | 80 | 2.30997e+08 | 1.42202e+06 | 0.0418876 | 0.633641 | 1.93122 | 0.285929 | 0.00472891 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 5107.94 | 0.0679766 | 5907.89ms | 8588350 | 160 | 1.90094e+08 | 1.60348e+06 | 0.131587 | 0.714677 | 2.10042 | 0.323705 | 0.00599877 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3725.37 | 0.126279 | 7783.1ms | 8588350 | 40 | 3.08323e+08 | 2.19857e+06 | 0.0210812 | 0.9791 | 2.15657 | 0.421437 | 0.00574427 | 0 | 0 | 3(Loss) | true |
| Glaze | 3257.94 | 0.217055 | 8741.46ms | 8588350 | 160 | 4.76422e+09 | 2.51401e+06 | 0.218972 | 1.12121 | 4.09182 | 0.679289 | 0.00689152 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5750.27 | 0.104142 | 5899.1ms | 10377903 | 40 | 1.28515e+08 | 1.72116e+06 | 0.225603 | 0.635126 | 2.01063 | 0.291061 | 0.00317226 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 5259.31 | 0.0874144 | 6403.39ms | 10377903 | 30 | 8.11799e+07 | 1.88183e+06 | 0.0721011 | 0.693983 | 2.09381 | 0.326683 | 0.00454829 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3883.56 | 0.039417 | 8476.58ms | 10377903 | 160 | 1.61453e+08 | 2.54847e+06 | 0.0760866 | 0.941052 | 2.42315 | 0.463958 | 0.00510748 | 0 | 0 | 3(Loss) | true |
| Glaze | 3346.04 | 0.152733 | 9738.6ms | 10377903 | 160 | 3.26547e+09 | 2.95787e+06 | 0.00172826 | 1.09136 | 4.34322 | 0.76416 | 0.00625717 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6363.92 | 0.108691 | 5799.88ms | 10377903 | 40 | 1.14292e+08 | 1.5552e+06 | 0.0185162 | 0.573758 | 1.80515 | 0.245892 | 0.0029957 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 5991.51 | 0.06925 | 6050.81ms | 10377903 | 160 | 2.09366e+08 | 1.65186e+06 | 0.0344515 | 0.609423 | 1.87727 | 0.279093 | 0.0040841 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 4146.95 | 0.0803488 | 8374.82ms | 10377903 | 40 | 1.47089e+08 | 2.38661e+06 | 0.0599076 | 0.88135 | 2.21756 | 0.418743 | 0.00492389 | 0 | 0 | 3(Loss) | true |
| Glaze | 3563.96 | 0.111504 | 9566.7ms | 10377903 | 160 | 1.5341e+09 | 2.77701e+06 | 0.0499955 | 1.02484 | 4.13203 | 0.718287 | 0.00605974 | 0 | 0 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1616.32 | 0.311328 | 5627.99ms | 466906 | 160 | 1.17695e+08 | 275487 | 0.218137 | 2.27143 | 6.93458 | 1.36034 | 0.00937333 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1526.04 | 0.131086 | 5891.32ms | 466906 | 640 | 9.36316e+07 | 291786 | 0.0559632 | 2.40378 | 7.51522 | 1.44213 | 0.010541 | 0 | 0 | 2(Loss) | true |
| Glaze | 1410.01 | 0.147905 | 6131.23ms | 466906 | 320 | 6.98128e+07 | 315797 | 0.0583081 | 2.60841 | 9.92717 | 1.80778 | 0.0124613 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1354.64 | 0.126152 | 6376.4ms | 466906 | 640 | 1.10047e+08 | 328705 | 0.246301 | 2.69428 | 8.76353 | 1.55665 | 0.0101247 | 0 | 0 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2159.08 | 0.30312 | 5154.69ms | 466906 | 80 | 3.12637e+07 | 206234 | 0.0126115 | 1.70739 | 5.44859 | 1.01435 | 0.00703752 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2064.19 | 0.226738 | 5384.74ms | 466906 | 160 | 3.82761e+07 | 215714 | 0.0399095 | 1.78275 | 6.02826 | 1.09603 | 0.00781118 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1838.54 | 0.145966 | 5730.79ms | 466906 | 640 | 7.99819e+07 | 242190 | 0.0183281 | 1.98502 | 7.23922 | 1.19988 | 0.0066441 | 0 | 0 | 3(Loss) | true |
| Glaze | 1805.54 | 0.106759 | 5694.17ms | 466906 | 640 | 4.43648e+07 | 246617 | 0.234849 | 2.04207 | 8.43859 | 1.46051 | 0.00978428 | 0 | 0 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15279.7 | 0.169685 | 9728.74ms | 475954 | 1280 | 3.25235e+06 | 29706.4 | 0.0414909 | 0.241653 | 0.962721 | 0.134059 | 0.000295198 | 0 | 0 | 1(Win) | true |
| Glaze | 4319.68 | 0.331898 | 6918.17ms | 475954 | 640 | 7.78425e+07 | 105078 | 0.155791 | 0.843099 | 2.32827 | 0.337608 | 0.000383742 | 0 | 0 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15300.4 | 0.366406 | 9709.33ms | 475954 | 320 | 3.78093e+06 | 29666.2 | 0.193989 | 0.239684 | 0.961429 | 0.133757 | 0.000282623 | 0 | 0 | 1(Win) | true |
| Glaze | 5240.87 | 0.406584 | 6286.6ms | 475954 | 640 | 7.93603e+07 | 86608.7 | 0.0788668 | 0.703231 | 2.31271 | 0.334375 | 0.000351902 | 0 | 0 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2060.76 | 0.271651 | 5878.71ms | 631514 | 160 | 1.00845e+08 | 292250 | 0.12402 | 1.7761 | 5.67589 | 1.09335 | 0.0071301 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1878.8 | 0.263717 | 6262.33ms | 631514 | 320 | 2.28682e+08 | 320555 | 0.0045275 | 1.94265 | 5.95034 | 1.10662 | 0.00783784 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1737.7 | 0.247325 | 6612.8ms | 631514 | 160 | 1.17563e+08 | 346583 | 0.10069 | 2.10522 | 6.69166 | 1.16818 | 0.00764417 | 0 | 0 | 3(Loss) | true |
| Glaze | 1557.48 | 0.211561 | 7070.93ms | 631514 | 160 | 1.07081e+08 | 386688 | 0.0307707 | 2.34398 | 8.94795 | 1.6795 | 0.0104921 | 0 | 0 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2743.06 | 0.131415 | 5431.07ms | 631514 | 640 | 5.32805e+07 | 219558 | 0.0200486 | 1.33567 | 4.57662 | 0.837354 | 0.00530942 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2502.2 | 0.20133 | 5787.66ms | 631514 | 320 | 7.51431e+07 | 240691 | 0.187955 | 1.46113 | 4.84769 | 0.849871 | 0.00592331 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2331.43 | 0.178517 | 6020.02ms | 631514 | 640 | 1.36102e+08 | 258322 | 0.395817 | 1.56988 | 5.56694 | 0.904996 | 0.00516998 | 0 | 0 | 3(Loss) | true |
| Glaze | 1931.05 | 0.184837 | 6559.27ms | 631514 | 320 | 1.06343e+08 | 311882 | 0.136635 | 1.90263 | 7.84897 | 1.42344 | 0.00842458 | 0 | 0 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7482.89 | 0.249408 | 6538.02ms | 716365 | 320 | 1.65921e+07 | 91298.8 | 0.114325 | 0.488806 | 2.08718 | 0.268397 | 0.000408154 | 0 | 0 | 1(Win) | true |
| Glaze | 3035.25 | 0.229386 | 5084.82ms | 716365 | 640 | 1.70605e+08 | 225082 | 0.0277782 | 1.20577 | 2.7791 | 0.445797 | 0.00067321 | 0 | 0 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7516.69 | 0.130855 | 6506.95ms | 716365 | 1280 | 1.81053e+07 | 90888.3 | 0.186533 | 0.487846 | 2.08633 | 0.268203 | 0.000399551 | 0 | 0 | 1(Win) | true |
| Glaze | 4033.77 | 0.445425 | 8544.98ms | 716365 | 160 | 9.10574e+07 | 169365 | 0.145201 | 0.915244 | 2.76728 | 0.443087 | 0.000680746 | 0 | 0 | 2(Loss) | true |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8523.69 | 0.119072 | 5419.05ms | 466906 | 1280 | 4.95256e+06 | 52239.8 | 0.107314 | 0.430082 | 1.67466 | 0.182272 | 0.000663601 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 6934.39 | 0.177027 | 5727.36ms | 466906 | 640 | 8.26989e+06 | 64212.8 | 0.101762 | 0.528461 | 2.18883 | 0.346395 | 0.0010732 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 4845.18 | 0.0925682 | 6434.71ms | 466906 | 1280 | 9.26346e+06 | 91900.9 | 0.334737 | 0.755967 | 2.19669 | 0.544934 | 0.00124936 | 0 | 0 | 3(Loss) | true |
| Glaze | 2642.47 | 0.0658736 | 8387.1ms | 466906 | 1280 | 1.57714e+07 | 168508 | 0.215976 | 1.39379 | 5.48912 | 0.982207 | 0.00231412 | 0 | 0 | 4(Loss) | true |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8736.06 | 0.227604 | 5422.51ms | 466906 | 640 | 8.61323e+06 | 50969.9 | 0.224679 | 0.421042 | 1.64056 | 0.174164 | 0.000647869 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 7117.94 | 0.467088 | 5675.3ms | 466906 | 80 | 6.83028e+06 | 62556.9 | 0.0520597 | 0.515152 | 2.14943 | 0.337402 | 0.00109853 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 4904.97 | 0.173809 | 6392.88ms | 466906 | 320 | 7.96674e+06 | 90780.6 | 0.290098 | 0.748322 | 2.16264 | 0.536841 | 0.00130957 | 0 | 0 | 3(Loss) | true |
| Glaze | 2683.16 | 0.208255 | 8364.17ms | 466906 | 160 | 1.91107e+07 | 165952 | 0.100369 | 1.36637 | 5.44208 | 0.971393 | 0.00229034 | 0 | 0 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9156.81 | 0.149211 | 5752.53ms | 631514 | 1280 | 1.23279e+07 | 65771.7 | 0.00594659 | 0.402576 | 1.46519 | 0.144154 | 0.000528703 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 8051.92 | 0.146208 | 5972.23ms | 631514 | 640 | 7.65401e+06 | 74796.9 | 0.0959788 | 0.457799 | 1.83049 | 0.27343 | 0.00100919 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 5817.87 | 0.167028 | 6714.69ms | 631514 | 320 | 9.56674e+06 | 103519 | 0.0359467 | 0.632109 | 2.07383 | 0.476694 | 0.000944739 | 0 | 0 | 3(Loss) | true |
| Glaze | 3194.82 | 0.232598 | 8902.06ms | 631514 | 320 | 6.15227e+07 | 188511 | 0.010794 | 1.15172 | 5.11887 | 0.938887 | 0.00177774 | 0 | 0 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9346.56 | 0.140767 | 5709.94ms | 631514 | 640 | 5.26555e+06 | 64436.4 | 0.0983937 | 0.39487 | 1.43998 | 0.138159 | 0.000516457 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 8253.28 | 0.0966284 | 5951.35ms | 631514 | 1280 | 6.36404e+06 | 72972 | 0.0812754 | 0.44689 | 1.80135 | 0.266781 | 0.000997457 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 5929.28 | 0.0867353 | 6687.37ms | 631514 | 1280 | 9.93492e+06 | 101574 | 0.139836 | 0.621896 | 2.0486 | 0.470699 | 0.000906616 | 0 | 0 | 3(Loss) | true |
| Glaze | 3232.31 | 0.0674822 | 8856.92ms | 631514 | 1280 | 2.02362e+07 | 186325 | 0.128626 | 1.13878 | 5.08406 | 0.930885 | 0.00170591 | 0 | 0 | 4(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 919.186 | 0.182185 | 9194.09ms | 532959 | 320 | 3.24756e+08 | 552956 | 0.143364 | 3.98456 | 11.1552 | 2.28926 | 0.0363327 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 782.29 | 0.316686 | 5202.15ms | 532959 | 80 | 3.38689e+08 | 649719 | 0.0865336 | 4.65929 | 13.2727 | 2.62645 | 0.0424453 | 0 | 0 | 2(Loss) | true |
| Glaze | 725.118 | 0.172543 | 5510.47ms | 532959 | 80 | 1.17019e+08 | 700947 | 0.392318 | 5.05258 | 15.7489 | 3.04306 | 0.0528594 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 685.066 | 0.146415 | 5796.57ms | 532959 | 160 | 1.88806e+08 | 741928 | 0.217938 | 5.32731 | 13.9464 | 2.7778 | 0.0431734 | 0 | 0 | 4(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1387.13 | 0.197277 | 9008.77ms | 532959 | 320 | 1.67206e+08 | 366417 | 0.0432628 | 2.63801 | 8.15322 | 1.58381 | 0.0242361 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1136.13 | 0.158877 | 5103.47ms | 532959 | 320 | 1.6166e+08 | 447370 | 0.0775534 | 3.21137 | 10.2707 | 1.92109 | 0.029818 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1030.06 | 0.188185 | 5294.98ms | 532959 | 160 | 1.37961e+08 | 493438 | 0.235105 | 3.54689 | 10.7833 | 2.02833 | 0.0246283 | 0 | 0 | 3(Loss) | true |
| Glaze | 985.733 | 0.173964 | 5389.21ms | 532959 | 160 | 1.28738e+08 | 515626 | 0.209287 | 3.71626 | 12.7451 | 2.33882 | 0.0397578 | 0 | 0 | 4(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9302.91 | 0.278564 | 5742.76ms | 565748 | 1280 | 3.34094e+07 | 57996.8 | 0.0811118 | 0.394198 | 1.264 | 0.198299 | 0.000110462 | 0 | 0 | 1(Win) | true |
| Glaze | 2007.97 | 0.451798 | 5628.9ms | 565748 | 80 | 1.17899e+08 | 268699 | 0.13887 | 1.8229 | 3.76295 | 0.587518 | 0.0173001 | 0 | 0 | 2(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9389.71 | 0.284798 | 5762.34ms | 565748 | 640 | 1.71395e+07 | 57460.7 | 0.0567919 | 0.389828 | 1.26292 | 0.198058 | 0.000123539 | 0 | 0 | 1(Win) | true |
| Glaze | 2629.42 | 0.174002 | 9546.12ms | 565748 | 640 | 8.15862e+07 | 205193 | 0.163071 | 1.39361 | 3.74819 | 0.58417 | 0.0168647 | 0 | 0 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1094.9 | 0.0916759 | 9995.2ms | 704785 | 640 | 2.02699e+08 | 613877 | 0.088362 | 3.33999 | 9.65347 | 1.92632 | 0.0275127 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 940.571 | 0.130655 | 5616.21ms | 704785 | 320 | 2.78954e+08 | 714604 | 0.147393 | 3.87518 | 10.6649 | 2.06603 | 0.0319584 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 879.193 | 0.122087 | 5940.08ms | 704785 | 320 | 2.7876e+08 | 764491 | 0.168285 | 4.14667 | 10.7532 | 2.11894 | 0.0326838 | 0 | 0 | 3(Loss) | true |
| Glaze | 819.285 | 0.144881 | 6252.12ms | 704785 | 80 | 1.1302e+08 | 820393 | 0.0372807 | 4.45122 | 13.798 | 2.67564 | 0.0421406 | 0 | 0 | 4(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1596.79 | 0.149063 | 9826.62ms | 704785 | 320 | 1.25981e+08 | 420929 | 0.0206617 | 2.28835 | 7.37764 | 1.39162 | 0.0183361 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1330.9 | 0.266954 | 5489.4ms | 704785 | 80 | 1.45408e+08 | 505025 | 0.195844 | 2.74715 | 8.39638 | 1.53299 | 0.0227674 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1320.67 | 0.210252 | 5414.64ms | 704785 | 320 | 3.66399e+08 | 508934 | 0.316143 | 2.76827 | 8.35558 | 1.55046 | 0.0184459 | 0 | 0 | 3(Loss) | true |
| Glaze | 1080.77 | 0.333357 | 6113.41ms | 704785 | 30 | 1.28941e+08 | 621906 | 0.130409 | 3.39159 | 11.5177 | 2.14064 | 0.0321719 | 0 | 0 | 4(Loss) | true |
