# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26100 using the MSVC 19.52.37032.0 compiler).  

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
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 831.766 | 547741 | 0.283006 | 0.138275 | 7.68941e+08 | 2.63313 | 320 | 6955.28ms | 477723 |
| Glaze | 2(Loss) | true | 460.464 | 989419 | 0.19714 | 0.106893 | 3.04368e+08 | 4.75962 | 80 | 6233.11ms | 477723 |
| simdjson (ondemand) | 3(Loss) | true | 219.954 | 2.0713e+06 | 0.367158 | 0.641204 | 1.73506e+09 | 9.96297 | 30 | 6425.1ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 257.944 | 1.76624e+06 | 0.313517 | 0.488054 | 2.4531e+09 | 8.49796 | 80 | 5462.7ms | 477723 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 41.7382 | 1.09155e+07 | 6.43193 | 70.2167 | 1.47873e+13 | 52.5482 | 30 | 7807.61ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1221.15 | 373083 | 0.450387 | 0.175032 | 4.51756e+08 | 1.79489 | 160 | 6378.42ms | 477723 |
| Glaze | 2(Loss) | true | 151.115 | 3.01488e+06 | 0.302213 | 0.058854 | 2.49051e+09 | 14.5091 | 30 | 6316.2ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 376.596 | 3.6139e+06 | 0.238805 | 0.0308627 | 2.97918e+09 | 5.82204 | 40 | 5444.96ms | 1427089 |
| Glaze | 2(Loss) | true | 337.403 | 4.03369e+06 | 0.196946 | 1.38187 | 5.04883e+09 | 6.49889 | 80 | 6095.65ms | 1427089 |
| simdjson (ondemand) | 3(Loss) | true | 223.503 | 6.08931e+06 | 0.294672 | 0.127383 | 9.65905e+09 | 9.81212 | 30 | 9226.54ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 172.006 | 7.48974e+06 | 0.1979 | 0.15881 | 6.59094e+09 | 12.7501 | 30 | 5284.18ms | 1350860 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 93.7948 | 1.37343e+07 | 1.06756 | 7.57689 | 8.59927e+11 | 23.3839 | 40 | 9699.57ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 483.621 | 2.66382e+06 | 0.31811 | 0.571577 | 2.15421e+09 | 4.53351 | 30 | 10206.7ms | 1350860 |
| Glaze | 2(Loss) | true | 267.007 | 4.82463e+06 | 0.246476 | 0.0199278 | 1.13127e+10 | 8.21278 | 80 | 9098.77ms | 1350784 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 362.963 | 1.31807e+06 | 0.366826 | 1.83251 | 7.48073e+09 | 6.03725 | 320 | 8270.41ms | 501648 |
| Glaze | 2(Loss) | true | 174.803 | 2.73684e+06 | 0.301407 | 0.364516 | 2.04139e+09 | 12.5421 | 30 | 8557.3ms | 501648 |
| simdjson (ondemand) | 3(Loss) | true | 139.42 | 3.43141e+06 | 0.297681 | 0.171847 | 3.13017e+09 | 15.7272 | 30 | 5165.4ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 170.82 | 2.80065e+06 | 0.273595 | 0.0469158 | 1.76139e+09 | 12.8347 | 30 | 8749.97ms | 501648 |
| Glaze | 2(Loss) | true | 48.2555 | 9.91407e+06 | 0.35065 | 2.0005 | 3.62554e+10 | 45.4499 | 30 | 7082.77ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 365.689 | 1.30824e+06 | 0.259616 | 0.453887 | 9.22841e+08 | 5.99569 | 80 | 9174.15ms | 501648 |
| Glaze | 2(Loss) | true | 115.873 | 4.12872e+06 | 0.16318 | 0.0243156 | 1.81561e+09 | 18.9242 | 40 | 8011.23ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 542.602 | 1.0769e+07 | 0.880984 | 0.384253 | 3.60034e+11 | 4.04181 | 40 | 7774.98ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 472.113 | 1.23768e+07 | 1.19792 | 2.68621 | 8.79299e+11 | 4.64546 | 40 | 8849.43ms | 6127099 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 416.873 | 1.40169e+07 | 0.287083 | 3.96126 | 4.85778e+10 | 5.26092 | 30 | 9895.66ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1737.37 | 3.36329e+06 | 0.578218 | 0.577957 | 1.13457e+10 | 1.26203 | 30 | 5077.41ms | 6127099 |
| Glaze | 2(Loss) | true | 962.348 | 6.07188e+06 | 0.412546 | 1.15747 | 1.8824e+10 | 2.2788 | 30 | 9311.05ms | 6127099 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 510.044 | 1.14564e+07 | 0.489692 | 4.97533 | 9.44198e+10 | 4.29989 | 30 | 7714.46ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 392.673 | 1.48807e+07 | 0.543719 | 1.96509 | 2.61852e+11 | 5.58517 | 40 | 10268.8ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 272.611 | 2.14344e+07 | 3.12871 | 21.1984 | 1.34919e+13 | 8.04534 | 30 | 5951.15ms | 6127095 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 2393.68 | 2.44112e+06 | 0.297145 | 3.45399 | 4.20926e+09 | 0.915881 | 80 | 9755.83ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1018.27 | 5.7384e+06 | 1.99423 | 6.30639 | 5.23831e+11 | 2.1536 | 40 | 5043.75ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 385.639 | 1.24136e+06 | 0.263237 | 0.172897 | 8.54248e+08 | 5.68272 | 80 | 7888.04ms | 501973 |
| Glaze | 2(Loss) | true | 178.62 | 2.6801e+06 | 0.143628 | 0.106855 | 2.37083e+09 | 12.2744 | 160 | 8328.81ms | 501973 |
| simdjson (ondemand) | 3(Loss) | true | 142.366 | 3.3626e+06 | 0.411395 | 0.0399333 | 5.74105e+09 | 15.4019 | 30 | 5078.31ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 178.222 | 2.68608e+06 | 0.264094 | 0.317421 | 1.50964e+09 | 12.3014 | 30 | 8401.71ms | 501973 |
| Glaze | 2(Loss) | true | 40.7082 | 1.17598e+07 | 0.349802 | 1.65782 | 6.76863e+10 | 53.8741 | 40 | 8603.22ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 395.07 | 1.21173e+06 | 0.162483 | 0.251797 | 1.24045e+09 | 5.54959 | 320 | 8516.67ms | 501973 |
| Glaze | 2(Loss) | true | 126.139 | 3.79518e+06 | 0.394388 | 1.53232 | 8.96132e+09 | 17.3837 | 40 | 7510.47ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 545.21 | 165566 | 0.210252 | 0.168361 | 7.75531e+07 | 4.0215 | 640 | 8572.17ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 485.572 | 185901 | 0.163532 | 0.239682 | 1.18298e+08 | 4.51567 | 1280 | 9591.92ms | 94653 |
| Glaze | 3(Loss) | true | 468.375 | 192726 | 0.135423 | 0.00299981 | 1.74382e+08 | 4.68142 | 2560 | 9951.62ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 401.196 | 224998 | 0.246955 | 0.545746 | 1.97593e+08 | 5.46573 | 640 | 5768.44ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 948.042 | 95215.4 | 0.17174 | 0.405947 | 6.84539e+07 | 2.31209 | 2560 | 6453.7ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 788.044 | 114547 | 0.278961 | 0.244252 | 6.53484e+07 | 2.78183 | 640 | 7477.18ms | 94653 |
| Glaze | 3(Loss) | true | 770.426 | 117167 | 0.242099 | 0.101249 | 5.14962e+07 | 2.84552 | 640 | 7670.57ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 606.587 | 148813 | 0.373934 | 0.238404 | 9.90884e+07 | 3.61429 | 320 | 9111.28ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6897.28 | 13087.5 | 0.0873232 | 0.0954198 | 5224.36 | 0.31721 | 40 | 1339.49ms | 94653 |
| Glaze | 2(Loss) | true | 2245.1 | 40206.7 | 0.14751 | 0.171303 | 1.72007e+07 | 0.975771 | 4890 | 4051.24ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7263.58 | 12427.5 | 0.268718 | 1.36905 | 44609 | 0.300303 | 40 | 1326.37ms | 94653 |
| Glaze | 2(Loss) | true | 2476.22 | 36454 | 0.212858 | 0.56304 | 1.54139e+07 | 0.884122 | 2560 | 3663.23ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 672.536 | 176682 | 0.569816 | 0.291981 | 1.62171e+08 | 3.26019 | 160 | 9084.56ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 587.542 | 202241 | 0.370011 | 0.0582875 | 1.79192e+08 | 3.73207 | 320 | 5224.18ms | 124597 |
| Glaze | 3(Loss) | true | 560.482 | 212005 | 0.151122 | 0.25151 | 1.31389e+08 | 3.9122 | 1280 | 5476.05ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 509.112 | 233397 | 0.308032 | 0.599798 | 1.65398e+08 | 4.30714 | 320 | 6002.59ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1133.53 | 104828 | 0.281351 | 0.0429092 | 5.56707e+07 | 1.93395 | 640 | 6982.94ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 909.024 | 130717 | 0.257482 | 0.242401 | 7.24998e+07 | 2.41174 | 640 | 8285.44ms | 124597 |
| Glaze | 3(Loss) | true | 855.255 | 138935 | 0.224907 | 0.280253 | 1.2498e+08 | 2.56336 | 1280 | 8719.93ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 760.299 | 156287 | 0.15697 | 0.244463 | 1.54071e+08 | 2.88372 | 2560 | 9539.95ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6355.12 | 20414.2 | 0.247743 | 0.419925 | 1.25077e+07 | 0.344227 | 4890 | 2064.29ms | 136037 |
| Glaze | 2(Loss) | true | 2461.19 | 52727.3 | 0.375831 | 0.243289 | 2.51326e+07 | 0.890339 | 640 | 5334.06ms | 136076 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6704.58 | 19350.2 | 0.214984 | 1.11558 | 8.46239e+06 | 0.325841 | 4890 | 1958.79ms | 136037 |
| Glaze | 2(Loss) | true | 2686.97 | 48296.9 | 0.452899 | 0.156984 | 3.06211e+07 | 0.814981 | 640 | 4883.09ms | 136076 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 835.993 | 107977 | 0.20148 | 0.413903 | 6.05812e+07 | 2.62228 | 1280 | 5555.64ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 757.881 | 119106 | 0.160412 | 0.464785 | 9.34503e+07 | 2.89279 | 2560 | 6146.18ms | 94653 |
| Glaze | 3(Loss) | true | 739.611 | 122048 | 0.296515 | 0.125556 | 1.67635e+08 | 2.9643 | 1280 | 6270.52ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 618.33 | 145987 | 0.199669 | 0.0326335 | 1.08757e+08 | 3.54581 | 1280 | 7498.11ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1343.08 | 67209.9 | 0.30409 | 0.399714 | 5.34665e+07 | 1.63173 | 1280 | 8250.08ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1179.92 | 76503.6 | 0.26999 | 0.382703 | 5.46097e+07 | 1.85731 | 1280 | 9227.26ms | 94653 |
| Glaze | 3(Loss) | true | 1124.28 | 80290 | 0.599955 | 0.0684548 | 3.71262e+07 | 1.94947 | 160 | 9554.04ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 902.854 | 99980.9 | 0.260478 | 0.279349 | 8.68131e+07 | 2.428 | 1280 | 5860.07ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 977.825 | 121520 | 0.262712 | 0.0300968 | 1.30456e+08 | 2.24209 | 1280 | 6241.3ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 868.163 | 136869 | 0.223002 | 0.0224946 | 1.19245e+08 | 2.5254 | 1280 | 7038.83ms | 124597 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 864.512 | 137447 | 0.15328 | 0.134237 | 1.13628e+08 | 2.53615 | 2560 | 7077.86ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 793.105 | 149822 | 0.511028 | 1.12295 | 9.37913e+07 | 2.76437 | 160 | 7690.28ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1518.09 | 78272.4 | 0.271262 | 0.131678 | 5.7704e+07 | 1.44376 | 1280 | 9365.02ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1267.46 | 93750.2 | 0.169903 | 0.0292585 | 6.49513e+07 | 1.72939 | 2560 | 5580.26ms | 124597 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1264.15 | 93995.9 | 0.170772 | 0.351336 | 6.59617e+07 | 1.73402 | 2560 | 5594.46ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 1144.77 | 103798 | 0.226914 | 1.69678 | 1.42017e+08 | 1.91485 | 2560 | 6045.56ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 365.939 | 5.8664e+06 | 0.252196 | 0.185516 | 6.56661e+09 | 5.9929 | 30 | 8947.53ms | 2251027 |
| Jsonifier | 2(Loss) | true | 359.789 | 5.96668e+06 | 0.165476 | 0.83951 | 3.89937e+09 | 6.09535 | 40 | 9103.44ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 244.977 | 8.76304e+06 | 1.53029 | 0.947242 | 7.19311e+11 | 8.95255 | 40 | 6072.78ms | 2251027 |
| Glaze | 4(Loss) | true | 222.417 | 9.65191e+06 | 0.190175 | 0.6335 | 1.01077e+10 | 9.86095 | 30 | 6814.23ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 435.618 | 4.92804e+06 | 0.299012 | 0.0708355 | 8.68532e+09 | 5.03413 | 40 | 8929.53ms | 2251027 |
| Jsonifier | 2(Loss) | true | 417.562 | 5.14114e+06 | 1.59301 | 0.641168 | 2.68297e+11 | 5.25192 | 40 | 9051.03ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 280.462 | 7.65433e+06 | 0.262793 | 0.303054 | 1.21384e+10 | 7.81975 | 30 | 6054.08ms | 2251027 |
| Glaze | 4(Loss) | true | 252.431 | 8.50428e+06 | 0.17439 | 0.384751 | 6.59843e+09 | 8.68816 | 30 | 6710.07ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 661.758 | 3.01242e+06 | 0.376965 | 0.714109 | 3.86859e+09 | 3.31349 | 30 | 9434.25ms | 2090326 |
| Glaze | 2(Loss) | true | 455.573 | 4.37559e+06 | 0.181264 | 0.377291 | 2.51626e+09 | 4.81368 | 40 | 6605.76ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 862.424 | 2.3115e+06 | 0.233617 | 0.0853156 | 2.33283e+09 | 2.54247 | 80 | 7209.78ms | 2090326 |
| Glaze | 2(Loss) | true | 632.006 | 3.15409e+06 | 0.247326 | 0.118744 | 2.43415e+09 | 3.46976 | 40 | 9824.76ms | 2090234 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 802.724 | 6.38363e+06 | 0.971863 | 2.27054 | 3.07918e+11 | 2.73197 | 80 | 9488.4ms | 5373214 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 794.582 | 6.44904e+06 | 0.281966 | 0.542464 | 1.32264e+10 | 2.75998 | 40 | 9752.75ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 569.999 | 8.99002e+06 | 0.202595 | 0.914779 | 9.95175e+09 | 3.84763 | 30 | 6342.93ms | 5373214 |
| Glaze | 4(Loss) | true | 496.539 | 1.032e+07 | 0.257057 | 0.213593 | 2.11125e+10 | 4.41688 | 30 | 7296.26ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 958.851 | 5.34421e+06 | 0.951478 | 1.71163 | 2.06849e+11 | 2.28708 | 80 | 9541.62ms | 5373214 |
| Jsonifier | 2(Loss) | true | 934.972 | 5.4807e+06 | 0.527944 | 0.179267 | 6.69787e+10 | 2.34552 | 80 | 9721.28ms | 5373214 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 639.85 | 8.00859e+06 | 0.198906 | 3.64863 | 1.015e+10 | 3.42756 | 40 | 6296.76ms | 5373214 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 547.14 | 9.3656e+06 | 0.170576 | 3.18236 | 7.65646e+09 | 4.00847 | 30 | 7291.18ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1356.37 | 4.68408e+06 | 0.207155 | 0.364869 | 2.82464e+09 | 1.61678 | 30 | 7135.68ms | 6661989 |
| Glaze | 2(Loss) | true | 742.546 | 8.55608e+06 | 0.197883 | 0.474183 | 8.59979e+09 | 2.95358 | 30 | 6021.87ms | 6661897 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2339.1 | 2.71616e+06 | 0.47558 | 0.0193939 | 5.00587e+09 | 0.937271 | 30 | 8489.76ms | 6661989 |
| Glaze | 2(Loss) | true | 1762.29 | 3.60513e+06 | 0.182034 | 0.333592 | 1.72269e+09 | 1.24423 | 40 | 5479.82ms | 6661897 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15466 | 138804 | 0.217911 | 0.367532 | 1.17104e+08 | 0.141685 | 1280 | 7224.78ms | 2251027 |
| Glaze | 2(Loss) | true | 11136.1 | 192774 | 0.68259 | 0.0590418 | 1.38518e+08 | 0.196825 | 80 | 9919.31ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 6772.27 | 316991 | 0.347359 | 0.162828 | 3.87972e+08 | 0.323669 | 320 | 8148.84ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 4951.24 | 433578 | 0.228619 | 0.0678483 | 6.2884e+08 | 0.442773 | 640 | 5577.85ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15654.1 | 137137 | 0.304248 | 0.249695 | 1.11415e+08 | 0.139869 | 640 | 7173.61ms | 2251027 |
| Glaze | 2(Loss) | true | 11336.3 | 189369 | 0.250861 | 0.056488 | 1.44432e+08 | 0.193269 | 640 | 9870.63ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 6815.71 | 314970 | 0.212905 | 0.113383 | 2.87799e+08 | 0.321496 | 640 | 8137.41ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 4992.49 | 429995 | 0.284735 | 0.238821 | 4.79689e+08 | 0.43902 | 320 | 5510.72ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15438.6 | 331915 | 0.2165 | 0.287788 | 3.30483e+08 | 0.141987 | 640 | 8588.2ms | 5373214 |
| Glaze | 2(Loss) | true | 11856.6 | 432189 | 0.386637 | 0.47653 | 4.4676e+08 | 0.184893 | 160 | 5554.98ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 7315.09 | 700510 | 0.212615 | 0.120548 | 7.0985e+08 | 0.299589 | 320 | 8982.72ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 6169.11 | 830638 | 0.448476 | 0.34373 | 1.11017e+09 | 0.355322 | 80 | 5262.15ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15408.7 | 332558 | 0.314498 | 0.276939 | 3.50042e+08 | 0.142186 | 320 | 8540.15ms | 5373214 |
| Glaze | 2(Loss) | true | 11869.1 | 431735 | 0.204797 | 0.113331 | 5.00334e+08 | 0.184615 | 640 | 5558.34ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 7317.76 | 700255 | 0.172022 | 0.0659347 | 9.28669e+08 | 0.299375 | 640 | 8950.43ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 6160.87 | 831749 | 0.332585 | 0.386596 | 1.22437e+09 | 0.355701 | 160 | 5303.47ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 918.115 | 519676 | 0.260461 | 0.247097 | 5.86274e+08 | 2.38847 | 320 | 6674.59ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 725.281 | 657844 | 0.369847 | 0.849777 | 9.47135e+08 | 3.02319 | 160 | 8537.65ms | 500299 |
| Glaze | 3(Loss) | true | 489.966 | 973787 | 0.264766 | 0.576518 | 1.06358e+09 | 4.47588 | 160 | 6189.42ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 377.793 | 1.26292e+06 | 0.586599 | 0.0319468 | 2.1953e+09 | 5.80423 | 40 | 8079.95ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1108.97 | 430238 | 0.529957 | 0.850899 | 8.31798e+08 | 1.97739 | 160 | 6313.36ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 849.468 | 561672 | 0.25894 | 1.02731 | 6.76883e+08 | 2.58122 | 320 | 8111.1ms | 500299 |
| Glaze | 3(Loss) | true | 539.687 | 884072 | 0.473745 | 0.122577 | 1.40331e+09 | 4.06363 | 80 | 6059.75ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 405.519 | 1.17657e+06 | 0.272017 | 0.513428 | 3.27778e+09 | 5.40785 | 320 | 7850.43ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5469.39 | 87235 | 0.467053 | 0.0716969 | 5.31207e+07 | 0.400781 | 320 | 8774.98ms | 500299 |
| Glaze | 2(Loss) | true | 2311.91 | 206376 | 0.288026 | 0.428461 | 2.26132e+08 | 0.948279 | 640 | 5318.94ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5646.79 | 84494.4 | 0.157139 | 0.38881 | 4.51297e+07 | 0.388015 | 2560 | 8565.75ms | 500299 |
| Glaze | 2(Loss) | true | 2610.25 | 182788 | 0.546476 | 1.09543 | 1.59646e+08 | 0.839904 | 160 | 9522.81ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1521.57 | 721988 | 0.266691 | 0.385375 | 1.18638e+09 | 1.44102 | 320 | 9298.34ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 1478.82 | 742862 | 0.454254 | 0.43459 | 9.1097e+08 | 1.48274 | 80 | 9613.33ms | 1151920 |
| Glaze | 3(Loss) | true | 905.077 | 1.21377e+06 | 0.243086 | 0.839227 | 1.39288e+09 | 2.42291 | 160 | 7765.22ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 762.917 | 1.43994e+06 | 0.550621 | 0.241612 | 2.51452e+09 | 2.87414 | 40 | 9197.32ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1762.92 | 623147 | 0.255321 | 0.152595 | 1.62008e+09 | 1.24381 | 640 | 8904.49ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 1713.7 | 641044 | 0.483121 | 0.260806 | 7.67321e+08 | 1.27941 | 80 | 9241.93ms | 1151920 |
| Glaze | 3(Loss) | true | 989.929 | 1.10973e+06 | 0.198621 | 0.135631 | 1.55466e+09 | 2.21524 | 320 | 7548.25ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 833.002 | 1.31879e+06 | 0.384533 | 0.110963 | 2.05736e+09 | 2.63238 | 80 | 8877.81ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1938.6 | 708176 | 0.237757 | 0.484499 | 1.81438e+09 | 1.13007 | 640 | 9030.25ms | 1439562 |
| Glaze | 2(Loss) | true | 964.89 | 1.42285e+06 | 0.268721 | 0.142347 | 1.16953e+09 | 2.27186 | 80 | 8998.66ms | 1439584 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6718.71 | 204336 | 0.179524 | 0.0255466 | 1.72245e+08 | 0.32614 | 1280 | 5292.79ms | 1439562 |
| Glaze | 2(Loss) | true | 3985.26 | 344493 | 0.346667 | 0.00117926 | 9.12777e+08 | 0.550029 | 640 | 8901.22ms | 1439584 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4840.66 | 98565.5 | 0.187642 | 0.168425 | 8.75686e+07 | 0.452874 | 2560 | 5083.34ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 4168.97 | 114446 | 0.132178 | 0.00317415 | 5.85812e+07 | 0.525868 | 2560 | 5947.11ms | 500299 |
| Glaze | 3(Loss) | true | 3707.46 | 128692 | 0.184176 | 0.0464191 | 7.19089e+07 | 0.591352 | 1280 | 6661.89ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 2953.93 | 161521 | 0.345848 | 0.624667 | 1.99714e+08 | 0.742197 | 640 | 8278.03ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5018.62 | 95070.5 | 0.26831 | 0.0356771 | 4.16433e+07 | 0.436649 | 640 | 9700.53ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 4292.73 | 111147 | 0.142042 | 0.0627998 | 6.38066e+07 | 0.510651 | 2560 | 5773.82ms | 500299 |
| Glaze | 3(Loss) | true | 3871.94 | 123226 | 1.02483 | 0.0370119 | 2.55168e+08 | 0.566173 | 160 | 6380.91ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 3089.16 | 154451 | 0.287517 | 0.133763 | 6.31041e+07 | 0.709751 | 320 | 8001.21ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10202.8 | 107672 | 0.554981 | 0.112156 | 5.71322e+07 | 0.214883 | 160 | 5584.47ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 6367.79 | 172518 | 0.27312 | 0.316455 | 1.42086e+08 | 0.344292 | 640 | 8997.33ms | 1151920 |
| Glaze | 3(Loss) | true | 6097.93 | 180152 | 0.327789 | 0.314261 | 1.11588e+08 | 0.359577 | 320 | 9293.06ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 4853.77 | 226331 | 0.413024 | 0.0782101 | 2.79633e+08 | 0.451679 | 320 | 5823.43ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10612.4 | 103516 | 0.257265 | 0.0389583 | 4.539e+07 | 0.206499 | 640 | 5418.7ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 6552.68 | 167650 | 0.388156 | 0.0581907 | 1.35509e+08 | 0.334557 | 320 | 8809.84ms | 1151920 |
| Glaze | 3(Loss) | true | 6305.81 | 174213 | 0.800972 | 0.120687 | 5.84143e+07 | 0.34771 | 30 | 8986.82ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 5031.27 | 218346 | 0.291946 | 0.0283461 | 2.6006e+08 | 0.435764 | 640 | 5610.84ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 746.085 | 72053 | 0.267604 | 0.0620588 | 4.7588e+07 | 2.93765 | 1280 | 7269.89ms | 56369 |
| Glaze | 2(Loss) | true | 650.855 | 82595.5 | 0.31904 | 0.0876648 | 4.44408e+07 | 3.36746 | 640 | 8406.75ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 621.207 | 86537.5 | 0.338229 | 0.175448 | 5.4829e+07 | 3.52863 | 640 | 8802.94ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 429.335 | 125212 | 0.455728 | 0.0147229 | 1.04196e+08 | 5.10676 | 320 | 6481.95ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1179.77 | 45566.2 | 0.258095 | 0.244665 | 3.54067e+07 | 1.85686 | 2560 | 5458.77ms | 56369 |
| Glaze | 2(Loss) | true | 1088.48 | 49387.9 | 0.325284 | 0.670144 | 3.30352e+07 | 2.01296 | 1280 | 5846.72ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 898.284 | 59844.8 | 0.446625 | 0.398658 | 4.57213e+07 | 2.43961 | 640 | 6880.73ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 570.309 | 94260.6 | 0.433802 | 0.039105 | 5.3505e+07 | 3.84351 | 320 | 5239.13ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6130.6 | 8768.75 | 0.0775001 | 0.270117 | 3694.62 | 0.356092 | 80 | 916.244ms | 56369 |
| Glaze | 2(Loss) | true | 2385.22 | 22537.9 | 0.199966 | 0.214514 | 9.9322e+06 | 0.917523 | 4890 | 2275.23ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6415.95 | 8378.75 | 0.0573665 | 0.267817 | 3696.54 | 0.339424 | 160 | 871.555ms | 56369 |
| Glaze | 2(Loss) | true | 2629.18 | 20446.6 | 0.357787 | 0.0519377 | 6.85014e+06 | 0.831167 | 1280 | 2075.7ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 882.872 | 90691.1 | 0.353671 | 0.161861 | 6.58428e+07 | 2.48285 | 640 | 9215.71ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 856.843 | 93446 | 0.120156 | 0.524945 | 6.16487e+07 | 2.55829 | 4890 | 9464.83ms | 83958 |
| Glaze | 3(Loss) | true | 815.292 | 98208.4 | 0.332556 | 0.967371 | 6.82666e+07 | 2.68878 | 640 | 5091.16ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 621.705 | 128789 | 0.353805 | 0.364809 | 6.64407e+07 | 3.52644 | 320 | 6632.59ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1257.44 | 63675.6 | 0.388988 | 0.288718 | 3.92644e+07 | 1.74292 | 640 | 7292.75ms | 83958 |
| Glaze | 2(Loss) | true | 1242.62 | 64435.2 | 0.441908 | 0.126984 | 5.18906e+07 | 1.76359 | 640 | 7293.7ms | 83958 |
| Jsonifier (two-stage) | 3(Loss) | true | 1202.54 | 66583.1 | 0.379231 | 0.361021 | 4.08052e+07 | 1.8226 | 640 | 7599.91ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 832.762 | 96148.2 | 0.215324 | 0.368216 | 5.48628e+07 | 2.63224 | 1280 | 5385.7ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6090.05 | 14777.9 | 0.250277 | 0.232176 | 6.68926e+06 | 0.358938 | 4890 | 1487.43ms | 94370 |
| Glaze | 2(Loss) | true | 2308.18 | 38991 | 0.314691 | 0.266377 | 1.92712e+07 | 0.949101 | 1280 | 3953.79ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6317.7 | 14245.4 | 0.249246 | 0.0957177 | 6.16476e+06 | 0.345168 | 4890 | 1434.24ms | 94370 |
| Glaze | 2(Loss) | true | 2728.67 | 32982.5 | 0.157276 | 0.088509 | 107635 | 0.801578 | 40 | 3458.11ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1085.91 | 49504.9 | 0.292191 | 0.677632 | 2.67819e+07 | 2.01774 | 1280 | 5016.4ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1031.6 | 52110.9 | 0.280698 | 0.561135 | 5.47743e+07 | 2.12413 | 2560 | 5254.23ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 849.419 | 63287.5 | 0.171491 | 0.509134 | 3.01549e+07 | 2.58002 | 2560 | 6402.68ms | 56369 |
| Glaze | 4(Loss) | true | 682.136 | 78807.8 | 0.435007 | 0.128245 | 3.76081e+07 | 3.21322 | 320 | 8044.44ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1434.31 | 37479.8 | 0.242672 | 0.292426 | 2.11774e+07 | 1.52675 | 2560 | 4529.59ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1365.6 | 39365.7 | 0.161264 | 0.159056 | 1.9707e+07 | 1.60389 | 4890 | 4694.77ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 1156.82 | 46470.1 | 0.172171 | 0.0586752 | 3.13022e+07 | 1.89397 | 4890 | 5394.33ms | 56369 |
| Glaze | 4(Loss) | true | 875.026 | 61435.5 | 0.13782 | 0.194424 | 3.5057e+07 | 2.50443 | 4890 | 6941.54ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1469.08 | 54502.6 | 0.197701 | 0.511963 | 2.97231e+07 | 1.49168 | 2560 | 5538.69ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 1387.55 | 57704.8 | 0.172548 | 0.126956 | 4.84791e+07 | 1.5793 | 4890 | 5842.43ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 1180.53 | 67824.3 | 0.26484 | 0.355228 | 4.12997e+07 | 1.8563 | 1280 | 6844.44ms | 83958 |
| Glaze | 4(Loss) | true | 846.886 | 94544.7 | 0.411475 | 0.702043 | 4.84296e+07 | 2.58847 | 320 | 9496.99ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1893.52 | 42285.6 | 0.247816 | 0.119394 | 2.81115e+07 | 1.15672 | 2560 | 5054.1ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 1772.88 | 45162.9 | 0.208216 | 0.00475686 | 2.26377e+07 | 1.23567 | 2560 | 5321.18ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 1600.3 | 50033.4 | 0.298896 | 0.164066 | 2.86265e+07 | 1.36924 | 1280 | 5729.95ms | 83958 |
| Glaze | 4(Loss) | true | 1067.13 | 75032 | 0.396577 | 0.0206119 | 5.66668e+07 | 2.05401 | 640 | 8330.94ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 633.391 | 80298.6 | 0.34083 | 0.165319 | 9.58743e+07 | 3.46038 | 1280 | 8100.94ms | 53331 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 579.082 | 87829.4 | 0.624835 | 0.120117 | 4.8187e+07 | 3.78554 | 160 | 8839.4ms | 53331 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 575.789 | 88331.7 | 0.263782 | 0.501608 | 6.94918e+07 | 3.80705 | 1280 | 8931.35ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 410.537 | 123888 | 0.794588 | 0.384888 | 7.75226e+07 | 5.33958 | 80 | 6418.16ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1031.43 | 49310.6 | 0.26607 | 0.270862 | 4.4067e+07 | 2.12404 | 2560 | 6186.63ms | 53331 |
| Glaze | 2(Loss) | true | 897.39 | 56675.9 | 0.658593 | 0.344524 | 4.45842e+07 | 2.44186 | 320 | 6914.43ms | 53331 |
| Jsonifier (two-stage) | 3(Loss) | true | 876.02 | 58058.5 | 0.334556 | 0.37496 | 4.82925e+07 | 2.50067 | 1280 | 7067.84ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 530.823 | 95814.2 | 0.157732 | 0.0541527 | 5.84706e+07 | 4.12957 | 2560 | 5520.48ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6125.79 | 9120 | 0.112425 | 0.400437 | 4205.13 | 0.356775 | 40 | 961.711ms | 58581 |
| Glaze | 2(Loss) | true | 2889.67 | 19333.4 | 0.228771 | 0.307428 | 9.56589e+06 | 0.757005 | 4890 | 1965.69ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6530.36 | 8555 | 0.0931184 | 0.253906 | 2538.46 | 0.333534 | 40 | 917.041ms | 58581 |
| Glaze | 2(Loss) | true | 3420.65 | 16332.3 | 0.701852 | 0.0200945 | 8.40945e+06 | 0.638279 | 640 | 1653.18ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 729.674 | 85088.8 | 0.146557 | 0.126314 | 7.60437e+07 | 3.00398 | 4890 | 8606.6ms | 65103 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 657.364 | 94448.6 | 0.188862 | 0.029575 | 1.55593e+08 | 3.33469 | 4890 | 9399.25ms | 65103 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 654.589 | 94848.9 | 0.308683 | 0.512162 | 5.48617e+07 | 3.34902 | 640 | 9599.2ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 493.483 | 125814 | 0.300361 | 0.16255 | 9.13954e+07 | 4.4423 | 640 | 6522.79ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1126.36 | 55121.6 | 0.296078 | 0.46319 | 6.81863e+07 | 1.94502 | 2560 | 6693.61ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 990.126 | 62706.2 | 0.323884 | 0.0798005 | 5.27971e+07 | 2.21313 | 1280 | 7524.49ms | 65103 |
| Glaze | 3(Loss) | true | 966.404 | 64245.5 | 0.162472 | 0.0935266 | 5.32785e+07 | 2.26751 | 4890 | 7671.49ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 638.378 | 97257.6 | 0.296873 | 0.0596481 | 1.06708e+08 | 3.43382 | 1280 | 5568ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5081.44 | 14784.9 | 0.303843 | 0.128866 | 9.8683e+06 | 0.429894 | 4890 | 1499.04ms | 78778 |
| Glaze | 2(Loss) | true | 1813.22 | 41433.8 | 0.241623 | 1.44403 | 4.90112e+07 | 1.20801 | 4890 | 4077.91ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5254.46 | 14298 | 0.566701 | 0.142815 | 8.40371e+06 | 0.415481 | 1280 | 1440.07ms | 78778 |
| Glaze | 2(Loss) | true | 2141.07 | 35089.2 | 0.709286 | 0.0574099 | 3.96433e+07 | 1.02201 | 640 | 3554.3ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5309.78 | 9578.63 | 0.311467 | 0.114901 | 4.3525e+06 | 0.411568 | 4890 | 970.439ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 4977.17 | 10218.8 | 0.065354 | 0.474799 | 3568.04 | 0.438791 | 80 | 1061.85ms | 53331 |
| Glaze | 3(Loss) | true | 3259.3 | 15604.7 | 0.220116 | 0.40614 | 5.76926e+06 | 0.671252 | 4890 | 1575.72ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 2939.97 | 17299.6 | 0.332032 | 0.0609288 | 8.44639e+06 | 0.744105 | 2560 | 1744.46ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5974.21 | 8513.33 | 0.134853 | 0.0391696 | 3954.02 | 0.365365 | 30 | 961.045ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 5162.76 | 9851.41 | 0.862044 | 0.627234 | 4.61568e+06 | 0.422693 | 640 | 1060.88ms | 53331 |
| Glaze | 3(Loss) | true | 4081.59 | 12460.9 | 0.29818 | 0.960256 | 6.751e+06 | 0.535434 | 4890 | 1325.08ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 3496.06 | 14547.9 | 0.264993 | 0.0447874 | 7.26744e+06 | 0.625269 | 4890 | 1554.44ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5354.12 | 11596.1 | 0.397795 | 0.13221 | 5.44735e+06 | 0.408475 | 2560 | 1177.08ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 4939.57 | 12569.3 | 0.24722 | 0.0530851 | 4.72171e+06 | 0.442676 | 4890 | 1280.65ms | 65103 |
| Glaze | 3(Loss) | true | 3449.54 | 17998.7 | 0.420277 | 0.12125 | 7.32423e+06 | 0.634417 | 1280 | 1836.35ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 3293.89 | 18849.2 | 0.351574 | 0.0283996 | 1.12424e+07 | 0.664284 | 2560 | 1877.73ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5769.07 | 10762.1 | 0.280436 | 0.00648851 | 4.45418e+06 | 0.378618 | 4890 | 1173.13ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 5234.64 | 11860.8 | 0.25225 | 0.0145084 | 4.37725e+06 | 0.417231 | 4890 | 1263.28ms | 65103 |
| Glaze | 3(Loss) | true | 4163.25 | 14913.1 | 0.360988 | 0.151169 | 7.4193e+06 | 0.525298 | 2560 | 1569.3ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 3980.56 | 15597.6 | 0.235223 | 0.49188 | 6.5824e+06 | 0.549282 | 4890 | 1670.15ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 896.415 | 12566.5 | 0.280953 | 0.0505314 | 6.09543e+06 | 2.43981 | 4890 | 1275.88ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 777.553 | 14487.5 | 0.235031 | 0.051742 | 92753.2 | 2.81378 | 80 | 1572.31ms | 11812 |
| Glaze | 3(Loss) | true | 523.975 | 21498.8 | 0.904383 | 0.0581767 | 6.04855e+06 | 4.1773 | 160 | 2198.52ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 345.582 | 32596.6 | 0.370093 | 0.237429 | 1.86284e+07 | 6.33759 | 1280 | 3281.93ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1067.51 | 10552.4 | 0.480827 | 0.427568 | 6.59055e+06 | 2.04517 | 2560 | 1234.91ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 830.585 | 13562.5 | 0.262161 | 0.931939 | 6.18194e+06 | 2.63259 | 4890 | 1558.23ms | 11812 |
| Glaze | 3(Loss) | true | 622.232 | 18103.9 | 0.298543 | 0.197039 | 7.47817e+06 | 3.51586 | 2560 | 2010.46ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 388.252 | 29014.2 | 0.188047 | 0.20003 | 1.45567e+07 | 5.63957 | 4890 | 3135.21ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5354.63 | 2103.75 | 0.15692 | 0.766509 | 871.835 | 0.403369 | 80 | 218.791ms | 11812 |
| Glaze | 2(Loss) | true | 1914.01 | 5885.46 | 0.342198 | 0.493423 | 1.98347e+06 | 1.13771 | 4890 | 602.461ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6223.65 | 1810 | 0.307782 | 0.555556 | 931.034 | 0.343775 | 30 | 199.289ms | 11812 |
| Glaze | 2(Loss) | true | 2233.97 | 5042.5 | 0.315097 | 0.248509 | 20196.2 | 0.97151 | 80 | 523.007ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1479.18 | 16368.4 | 0.257016 | 0.0277493 | 8.65452e+06 | 1.47928 | 4890 | 1652.92ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 1316.97 | 18384.5 | 0.208934 | 0.547251 | 7.21496e+06 | 1.66153 | 4890 | 1857.86ms | 25388 |
| Glaze | 3(Loss) | true | 885.488 | 27343 | 0.250985 | 0.0913477 | 1.20566e+07 | 2.47285 | 2560 | 2774.73ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 711.833 | 34013.4 | 0.436953 | 0.221911 | 1.41368e+07 | 3.07737 | 640 | 3419.84ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1694.4 | 14289.3 | 0.345394 | 0.060924 | 6.23583e+06 | 1.29066 | 2560 | 1622.43ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 1481.06 | 16347.6 | 0.327192 | 0.0441861 | 7.32412e+06 | 1.47668 | 2560 | 1864.12ms | 25388 |
| Glaze | 3(Loss) | true | 1012.74 | 23907.2 | 0.865762 | 0.578313 | 1.37089e+07 | 2.16122 | 320 | 2616.77ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 792.897 | 30536 | 0.261278 | 0.633402 | 1.62956e+07 | 2.76154 | 2560 | 3291.09ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7579.65 | 3930 | 0.248535 | 0.511509 | 2862.07 | 0.286102 | 30 | 424.418ms | 31235 |
| Glaze | 2(Loss) | true | 2688.16 | 11081.2 | 0.289021 | 0.42406 | 5.0158e+06 | 0.812063 | 4890 | 1122.51ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7838.95 | 3800 | 0.178438 | 0.0877963 | 1379.31 | 0.275729 | 30 | 391.564ms | 31235 |
| Glaze | 2(Loss) | true | 3448.69 | 8637.5 | 0.309345 | 0.0674894 | 28557.7 | 0.632382 | 40 | 904.251ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1558.87 | 7226.25 | 0.0878804 | 0.260146 | 3226.27 | 1.40117 | 80 | 773.265ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1404.29 | 8021.72 | 0.32887 | 0.524622 | 3.40323e+06 | 1.55519 | 4890 | 823.131ms | 11812 |
| Glaze | 3(Loss) | true | 923.427 | 12198.9 | 0.551018 | 0.133386 | 5.78341e+06 | 2.36835 | 1280 | 1222.59ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 741.418 | 15193.6 | 0.605907 | 0.0401235 | 5.42392e+06 | 2.95122 | 640 | 1539.37ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1582.88 | 7116.67 | 0.118301 | 0.140318 | 2126.44 | 1.38019 | 30 | 760.83ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1470.38 | 7661.15 | 0.375041 | 0.062005 | 4.03696e+06 | 1.48495 | 4890 | 833.907ms | 11812 |
| Glaze | 3(Loss) | true | 1005.32 | 11205.2 | 0.293886 | 0.302219 | 5.30277e+06 | 2.17242 | 4890 | 1164.83ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 766.69 | 14692.8 | 0.366463 | 0.470742 | 7.42178e+06 | 2.85225 | 2560 | 1540.77ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2583.69 | 9371.06 | 0.263289 | 0.278483 | 2.97681e+06 | 0.845173 | 4890 | 952.365ms | 25388 |
| Jsonifier | 2(Loss) | true | 2280.48 | 10617 | 0.275811 | 0.026706 | 4.19312e+06 | 0.958781 | 4890 | 1072.77ms | 25388 |
| Glaze | 3(Loss) | true | 1512.95 | 16003.1 | 0.334091 | 0.0410244 | 7.31776e+06 | 1.44621 | 2560 | 1619.71ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 1445.39 | 16751.1 | 0.220714 | 0.346732 | 6.68425e+06 | 1.51351 | 4890 | 1707.35ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2772.62 | 8732.5 | 0.198292 | 0.682168 | 11993.6 | 0.78879 | 40 | 940.364ms | 25388 |
| Jsonifier | 2(Loss) | true | 2353.49 | 10287.7 | 0.657977 | 0 | 5.86495e+06 | 0.927885 | 1280 | 1067.8ms | 25388 |
| Glaze | 3(Loss) | true | 1596.41 | 15166.5 | 0.319399 | 0.888403 | 1.14748e+07 | 1.3698 | 4890 | 1553.14ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 1491.06 | 16238 | 0.219083 | 0.104837 | 6.18862e+06 | 1.46652 | 4890 | 1680.12ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1225.72 | 84273.3 | 0.154482 | 0.187335 | 4.33888e+07 | 1.78836 | 2560 | 8556.99ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 886.381 | 116536 | 0.22146 | 0.0189087 | 8.52552e+07 | 2.47332 | 1280 | 5987.49ms | 108313 |
| Glaze | 3(Loss) | true | 780.212 | 132394 | 0.202648 | 0.0516066 | 9.21361e+07 | 2.8101 | 1280 | 6838.17ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 530.265 | 194799 | 0.34687 | 0.00160424 | 7.30515e+07 | 4.135 | 160 | 5062.59ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1646.47 | 62737.4 | 0.146555 | 0.00532464 | 4.13395e+07 | 1.33095 | 4890 | 6865.5ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 1092.98 | 94508.1 | 0.547063 | 1.51385 | 8.55386e+07 | 2.00554 | 320 | 5168.22ms | 108313 |
| Glaze | 3(Loss) | true | 971.026 | 106378 | 0.684038 | 0.135708 | 2.11797e+07 | 2.25779 | 40 | 5786.82ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 603.13 | 171265 | 0.312604 | 0.0841874 | 9.17226e+07 | 3.63543 | 320 | 9127.12ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7544.6 | 13691.3 | 0.298475 | 0.656157 | 4.27507e+06 | 0.289813 | 2560 | 1398.27ms | 108313 |
| Glaze | 2(Loss) | true | 2372.02 | 43547.5 | 0.497298 | 0.0229582 | 3.00151e+07 | 0.923704 | 640 | 4407.1ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7618 | 13559.4 | 0.288779 | 0.616243 | 3.92509e+06 | 0.286463 | 2560 | 1367.76ms | 108313 |
| Glaze | 2(Loss) | true | 2524.83 | 40911.8 | 0.298975 | 0.55942 | 3.83007e+07 | 0.866965 | 2560 | 4129.91ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1607.56 | 108965 | 0.275002 | 0.0684458 | 5.74682e+07 | 1.36369 | 640 | 5665.97ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 1410.75 | 124166 | 0.194251 | 0.0409774 | 7.4464e+07 | 1.55405 | 1280 | 6420.5ms | 183677 |
| Glaze | 3(Loss) | true | 1031.49 | 169821 | 0.477547 | 0.694673 | 2.10458e+08 | 2.12561 | 320 | 8736.58ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 836.16 | 209491 | 0.188697 | 0.186138 | 2.00018e+08 | 2.62215 | 1280 | 5373ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2018.39 | 86786.2 | 0.230624 | 0.0591782 | 5.12765e+07 | 1.08595 | 1280 | 9353.96ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 1712.86 | 102267 | 0.164549 | 0.210364 | 7.2493e+07 | 1.27976 | 2560 | 5556.89ms | 183677 |
| Glaze | 3(Loss) | true | 1227.32 | 142724 | 0.12916 | 0.217931 | 8.69935e+07 | 1.78637 | 2560 | 7642.96ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 955.549 | 183317 | 0.127216 | 0.221673 | 1.39229e+08 | 2.29446 | 2560 | 9730.38ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7543.66 | 27049.3 | 0.245337 | 0.0307503 | 1.1274e+07 | 0.290045 | 2560 | 2730.22ms | 213963 |
| Glaze | 2(Loss) | true | 2217.98 | 91998.8 | 0.295335 | 0.425792 | 1.88988e+08 | 0.988347 | 2560 | 9343.42ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7779.11 | 26230.7 | 0.17454 | 0.504991 | 1.02499e+07 | 0.281125 | 4890 | 2667.44ms | 213963 |
| Glaze | 2(Loss) | true | 2482.65 | 82190.9 | 0.268529 | 1.42461 | 2.38199e+08 | 0.882652 | 4890 | 8128.8ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3471.51 | 29755.2 | 0.319686 | 0.180968 | 1.15819e+07 | 0.630872 | 1280 | 3046.95ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 2848.21 | 36266.7 | 0.481434 | 0.0323022 | 1.95106e+07 | 0.769148 | 640 | 3702.13ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 2143.97 | 48179.4 | 0.63372 | 0.28329 | 1.49155e+07 | 1.02206 | 160 | 4877.7ms | 108313 |
| Glaze | 4(Loss) | true | 1909.18 | 54104.5 | 0.193657 | 0.530142 | 2.81043e+07 | 1.14797 | 2560 | 5487.41ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3957.56 | 26100.8 | 0.197294 | 0.154294 | 1.29671e+07 | 0.552724 | 4890 | 2755.75ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 3189.87 | 32382.3 | 0.257676 | 0.406964 | 1.78238e+07 | 0.686091 | 2560 | 3332.03ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 2490.82 | 41470.4 | 0.14911 | 0.286882 | 1.86981e+07 | 0.879429 | 4890 | 4240.87ms | 108313 |
| Glaze | 4(Loss) | true | 2206.47 | 46814.7 | 0.422155 | 0.0166854 | 2.49971e+07 | 0.992815 | 640 | 4827.28ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4494.91 | 38970.3 | 0.435516 | 0.0689152 | 1.84355e+07 | 0.487461 | 640 | 4006.17ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 4018.78 | 43587.4 | 0.148936 | 0.119678 | 2.06078e+07 | 0.545117 | 4890 | 4447.69ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 3131.54 | 55936.7 | 0.135657 | 0.463063 | 2.81572e+07 | 0.699769 | 4890 | 5649.66ms | 183677 |
| Glaze | 4(Loss) | true | 2436.05 | 71906.7 | 0.379582 | 0.108548 | 4.76794e+07 | 0.899764 | 640 | 7269.46ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4873.24 | 35944.9 | 0.166141 | 0.215945 | 1.74395e+07 | 0.449126 | 4890 | 3699.61ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 4412.97 | 39693.9 | 0.294188 | 0.0882526 | 1.74546e+07 | 0.496121 | 1280 | 4095.81ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 3597.42 | 48692.7 | 0.265657 | 0.112277 | 2.14182e+07 | 0.609004 | 1280 | 4997.09ms | 183677 |
| Glaze | 4(Loss) | true | 2713.34 | 64558 | 0.262208 | 0.13378 | 3.66777e+07 | 0.807713 | 1280 | 6574.14ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 388.354 | 4.5042e+06 | 0.143116 | 0.217965 | 3.32431e+09 | 5.6468 | 80 | 6807.17ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 349.333 | 5.00734e+06 | 0.394502 | 0.533477 | 3.12178e+10 | 6.27748 | 80 | 7576.51ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 221.067 | 7.91265e+06 | 0.133004 | 0.0487221 | 3.32272e+09 | 9.92061 | 30 | 5592.95ms | 1834197 |
| Glaze | 4(Loss) | true | 175.336 | 9.97644e+06 | 1.02208 | 0.677461 | 4.15889e+11 | 12.5085 | 40 | 7003.74ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 442.143 | 3.95624e+06 | 0.205605 | 0.0704446 | 2.64664e+09 | 4.95984 | 40 | 6845.19ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 395.362 | 4.42436e+06 | 0.266031 | 0.461774 | 4.15611e+09 | 5.54665 | 30 | 7539.26ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 229.734 | 7.61414e+06 | 0.152444 | 0.167564 | 4.04188e+09 | 9.54589 | 30 | 5786.72ms | 1834197 |
| Glaze | 4(Loss) | true | 187.777 | 9.31546e+06 | 0.18084 | 1.50544 | 1.13516e+10 | 11.6797 | 40 | 6957.82ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 801.958 | 2.2859e+06 | 0.296328 | 0.103641 | 1.37651e+09 | 2.73387 | 30 | 7160.36ms | 1922245 |
| Glaze | 2(Loss) | true | 319.858 | 5.46691e+06 | 0.201547 | 0.529596 | 4.85618e+09 | 6.85622 | 40 | 8295.57ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1071.25 | 1.71128e+06 | 0.190669 | 0.028788 | 8.51707e+08 | 2.04653 | 80 | 5351.79ms | 1922245 |
| Glaze | 2(Loss) | true | 415.04 | 4.21318e+06 | 0.301141 | 0.163149 | 6.439e+09 | 5.28393 | 40 | 6397.42ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1282.44 | 5.46712e+06 | 0.226434 | 0.19922 | 4.59751e+09 | 1.71004 | 30 | 8327.76ms | 7351818 |
| Jsonifier | 2(Loss) | true | 1050.7 | 6.67293e+06 | 0.116994 | 0.360734 | 4.87589e+09 | 2.08724 | 80 | 10090.4ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 825.313 | 8.49525e+06 | 0.149858 | 0.502666 | 6.48291e+09 | 2.65735 | 40 | 6037.64ms | 7351818 |
| Glaze | 4(Loss) | true | 608.226 | 1.15274e+07 | 1.10616 | 1.32377 | 6.50364e+11 | 3.60592 | 40 | 7943.76ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1418.41 | 4.94304e+06 | 0.411413 | 2.27185 | 3.30852e+10 | 1.54607 | 80 | 8310.55ms | 7351818 |
| Jsonifier | 2(Loss) | true | 1137.84 | 6.16186e+06 | 0.14729 | 0.294395 | 6.5896e+09 | 1.92738 | 80 | 10154ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 843.096 | 8.31606e+06 | 0.500226 | 2.00983 | 5.19147e+10 | 2.60126 | 30 | 6236.39ms | 7351818 |
| Glaze | 4(Loss) | true | 653.934 | 1.07216e+07 | 0.441296 | 0.636528 | 8.95449e+10 | 3.35388 | 40 | 7930.78ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1599.9 | 5.97209e+06 | 0.186739 | 0.11507 | 3.73117e+09 | 1.37074 | 30 | 9055.95ms | 10018896 |
| Glaze | 2(Loss) | true | 653.041 | 1.45017e+07 | 0.292279 | 0.0622298 | 5.38959e+10 | 3.35852 | 30 | 10240.9ms | 9930228 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3547.17 | 2.69363e+06 | 0.369728 | 2.30347 | 2.97552e+09 | 0.618061 | 30 | 8407.08ms | 10018896 |
| Glaze | 2(Loss) | true | 1823.55 | 5.19327e+06 | 0.397265 | 1.38895 | 3.40512e+10 | 1.20254 | 80 | 7815.7ms | 9930228 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11293 | 154894 | 2.04822 | 1.48313 | 1.61043e+09 | 0.193916 | 160 | 7889.38ms | 1834197 |
| Glaze | 2(Loss) | true | 10422.6 | 167829 | 0.354165 | 0.0729376 | 1.13057e+08 | 0.210354 | 320 | 9621.47ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 3008.44 | 581440 | 0.275582 | 0.117573 | 8.21605e+08 | 0.728702 | 320 | 7479.17ms | 1834197 |
| Jsonifier (two-stage) | 4(Loss) | true | 2723.71 | 642222 | 1.83061 | 1.11388 | 5.52869e+09 | 0.804341 | 40 | 6487.38ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11982.9 | 145977 | 1.78223 | 1.48028 | 2.03056e+08 | 0.18271 | 30 | 6601.56ms | 1834197 |
| Glaze | 2(Loss) | true | 10180 | 171830 | 1.7324 | 0.591266 | 2.65838e+08 | 0.215333 | 30 | 5749.65ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 4004.59 | 436805 | 0.608492 | 0.27663 | 5.65165e+08 | 0.547324 | 80 | 5594.29ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 3025.61 | 578140 | 0.300039 | 0.0902412 | 4.81439e+08 | 0.724562 | 160 | 7457.57ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15471.8 | 453163 | 0.185796 | 0.146098 | 4.53693e+08 | 0.141639 | 640 | 5827.57ms | 7351818 |
| Glaze | 2(Loss) | true | 11014.2 | 636562 | 0.330251 | 0.059562 | 7.07114e+08 | 0.199006 | 160 | 8232.47ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 6961.52 | 1.00714e+06 | 0.20294 | 0.109402 | 6.68401e+08 | 0.314858 | 160 | 6427.82ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 5659.04 | 1.23894e+06 | 0.281929 | 1.36907 | 9.76056e+08 | 0.387357 | 80 | 7925.13ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15496.6 | 452439 | 0.273129 | 0.238138 | 4.8866e+08 | 0.141389 | 320 | 5870.94ms | 7351818 |
| Glaze | 2(Loss) | true | 10820.7 | 647945 | 0.60478 | 0.0213541 | 6.1423e+08 | 0.202568 | 40 | 8298.21ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 7012.55 | 999813 | 0.433161 | 0.243783 | 5.62674e+08 | 0.312564 | 30 | 6488.67ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 5628.15 | 1.24574e+06 | 0.287917 | 0.126471 | 1.02916e+09 | 0.389486 | 80 | 7937.44ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 700.024 | 886305 | 0.198021 | 0.469656 | 9.85682e+08 | 3.13264 | 320 | 5643.5ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 644.085 | 963282 | 0.171944 | 0.0337827 | 8.77867e+08 | 3.40456 | 320 | 6138.63ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 515.538 | 1.20347e+06 | 0.592387 | 0.0132967 | 1.52476e+09 | 4.25304 | 30 | 7845.55ms | 650573 |
| Glaze | 4(Loss) | true | 374.059 | 1.65866e+06 | 0.253166 | 0.715978 | 1.41063e+09 | 5.86246 | 80 | 5234.07ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 747.74 | 829746 | 0.187119 | 0.874488 | 7.71394e+08 | 2.93255 | 320 | 5623.37ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 685.165 | 905527 | 0.557123 | 0.0570896 | 7.63531e+08 | 3.19986 | 30 | 6140.28ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 616.091 | 1.00705e+06 | 0.450849 | 0.0235065 | 8.24563e+08 | 3.5592 | 40 | 6777.8ms | 650573 |
| Glaze | 4(Loss) | true | 424.301 | 1.46225e+06 | 0.101865 | 0.0196148 | 7.09974e+08 | 5.16886 | 320 | 9671.8ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 727.192 | 862635 | 0.398022 | 0.0883139 | 9.43099e+08 | 3.01526 | 80 | 5492.78ms | 657773 |
| Glaze | 2(Loss) | true | 453.16 | 1.35254e+06 | 0.216137 | 0.0197584 | 2.73471e+09 | 4.8375 | 320 | 8585.72ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1025.51 | 611695 | 0.301087 | 0.262106 | 2.71359e+08 | 2.1385 | 80 | 7923.3ms | 657773 |
| Glaze | 2(Loss) | true | 639.066 | 959086 | 0.228358 | 0.51435 | 1.53496e+09 | 3.43156 | 320 | 6065.81ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1011.14 | 1.00558e+06 | 0.162186 | 0.189921 | 8.51146e+08 | 2.16859 | 320 | 6416ms | 1066167 |
| Jsonifier | 2(Loss) | true | 824.625 | 1.23302e+06 | 0.258734 | 0.337608 | 8.14204e+08 | 2.65919 | 80 | 7834.03ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 812.233 | 1.25183e+06 | 0.405159 | 0.276627 | 1.02896e+09 | 2.69942 | 40 | 8027.13ms | 1066167 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 544.713 | 1.86663e+06 | 0.76273 | 2.68624 | 3.24322e+10 | 4.02553 | 160 | 5722.8ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1077.24 | 943869 | 0.324791 | 0.0950452 | 7.51835e+08 | 2.03524 | 80 | 6417.27ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 967.29 | 1.05116e+06 | 0.429703 | 0.085863 | 8.16084e+08 | 2.26682 | 40 | 7123.45ms | 1066167 |
| Jsonifier | 3(Loss) | true | 874.347 | 1.1629e+06 | 0.291364 | 0.246974 | 4.59214e+08 | 2.50779 | 40 | 7826.27ms | 1066167 |
| Glaze | 4(Loss) | true | 630.735 | 1.61205e+06 | 0.144089 | 0.112989 | 8.63259e+08 | 3.47681 | 160 | 5203.55ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1053.44 | 1.12351e+06 | 0.385709 | 0.152636 | 1.50233e+09 | 2.08034 | 80 | 7122.81ms | 1241040 |
| Glaze | 2(Loss) | true | 753.608 | 1.55144e+06 | 0.329892 | 0.00145025 | 1.04778e+09 | 2.90873 | 40 | 9817.32ms | 1225970 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1644.87 | 719540 | 0.391711 | 0.608128 | 6.35523e+08 | 1.33296 | 80 | 9251.45ms | 1241040 |
| Glaze | 2(Loss) | true | 1110.89 | 1.05247e+06 | 0.20847 | 0.190202 | 7.7024e+08 | 1.97392 | 160 | 6709.23ms | 1225970 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1753.2 | 353886 | 0.159411 | 0.27381 | 4.07355e+08 | 1.25078 | 1280 | 9065.47ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1589.84 | 390251 | 0.290709 | 0.463218 | 4.11863e+08 | 1.37903 | 320 | 5008.65ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 1227.81 | 505318 | 0.220984 | 0.161452 | 7.98053e+08 | 1.78552 | 640 | 6476.48ms | 650573 |
| Glaze | 4(Loss) | true | 1133.33 | 547445 | 0.556247 | 0.0661081 | 3.70916e+08 | 1.93487 | 40 | 7064.98ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1773.13 | 349910 | 0.180661 | 0.171268 | 5.11508e+08 | 1.23644 | 1280 | 9055.19ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1608.65 | 385688 | 0.597278 | 0.0900177 | 4.24536e+08 | 1.36257 | 80 | 5031.21ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 1365.49 | 454367 | 0.210464 | 0.00804626 | 2.9263e+08 | 1.60582 | 320 | 5833.71ms | 650573 |
| Glaze | 4(Loss) | true | 1208.74 | 513290 | 0.148939 | 0.106108 | 3.74046e+08 | 1.81428 | 640 | 6561.73ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2323.15 | 437671 | 0.301691 | 0.00214206 | 5.57917e+08 | 0.943717 | 320 | 5619.89ms | 1066167 |
| Jsonifier | 2(Loss) | true | 2145.34 | 473947 | 0.270032 | 0.151882 | 5.24131e+08 | 1.02212 | 320 | 6048.71ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 1838.53 | 553037 | 0.251917 | 0.0754353 | 6.21118e+08 | 1.1925 | 320 | 7087.45ms | 1066167 |
| Glaze | 4(Loss) | true | 1563.16 | 650461 | 0.356633 | 0.0291055 | 8.61002e+08 | 1.4026 | 160 | 8331.06ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2320.81 | 438113 | 0.20414 | 0.079219 | 5.11926e+08 | 0.944276 | 640 | 5608.15ms | 1066167 |
| Jsonifier | 2(Loss) | true | 2205.67 | 460984 | 0.163621 | 0.0313626 | 3.64105e+08 | 0.994033 | 640 | 5915.05ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 2029.6 | 500974 | 0.17905 | 0.307885 | 5.14943e+08 | 1.08018 | 640 | 6433.31ms | 1066167 |
| Glaze | 4(Loss) | true | 1646.8 | 617427 | 0.159338 | 0.303866 | 6.19424e+08 | 1.33167 | 640 | 7912.24ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 467.896 | 1.75049e+07 | 0.292486 | 1.30001 | 7.86417e+10 | 4.68749 | 30 | 5300.35ms | 8588350 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 420.055 | 1.94986e+07 | 0.330598 | 2.50919 | 1.24661e+11 | 5.22146 | 30 | 6023.87ms | 8588350 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 406.949 | 2.01266e+07 | 0.725819 | 6.92994 | 6.40202e+11 | 5.38947 | 30 | 6055.9ms | 8588350 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 374.74 | 2.18565e+07 | 0.765829 | 3.85789 | 8.40514e+11 | 5.85275 | 30 | 6762.18ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 839.679 | 9.75431e+06 | 1.47627 | 0.680437 | 8.29439e+11 | 2.61193 | 40 | 9461.96ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 681.442 | 1.20194e+07 | 0.748591 | 0.346836 | 2.42869e+11 | 3.21842 | 30 | 10952.8ms | 8588350 |
| Glaze | 3(Loss) | true | 646.994 | 1.26593e+07 | 1.72297 | 1.4151 | 1.90298e+12 | 3.38987 | 40 | 11033.3ms | 8588350 |
| simdjson (ondemand) | 4(Loss) | true | 575.561 | 1.42304e+07 | 0.507872 | 0.598509 | 1.56699e+11 | 3.81053 | 30 | 5309.76ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1964.17 | 4.17005e+06 | 0.180216 | 0.379689 | 1.69429e+09 | 1.11646 | 30 | 6293.68ms | 8588566 |
| Glaze | 2(Loss) | true | 803.89 | 1.01888e+07 | 0.845362 | 0.807875 | 2.22564e+11 | 2.72828 | 30 | 7213.14ms | 8588562 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4702.06 | 1.74194e+06 | 0.207736 | 0.38474 | 1.04756e+09 | 0.466112 | 80 | 5519.98ms | 8588566 |
| Glaze | 2(Loss) | true | 2554.18 | 3.20678e+06 | 0.486519 | 1.23237 | 9.73635e+09 | 0.858416 | 40 | 9998.8ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 514.786 | 1.92257e+07 | 1.36423 | 6.6657 | 2.06377e+12 | 4.26056 | 30 | 5987.76ms | 10377903 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 474.851 | 2.08426e+07 | 0.996295 | 2.57397 | 1.2936e+12 | 4.61883 | 30 | 6292.85ms | 10377903 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 458.562 | 2.1583e+07 | 0.575008 | 5.02455 | 4.62053e+11 | 4.78297 | 30 | 6678.76ms | 10377903 |
| simdjson (ondemand) | 4(Loss) | true | 428.433 | 2.31008e+07 | 0.511673 | 2.08701 | 4.19141e+11 | 5.1192 | 30 | 6879.94ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 840.769 | 1.17715e+07 | 2.35318 | 0.690988 | 3.06928e+12 | 2.60858 | 40 | 10487ms | 10377903 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 808.828 | 1.22364e+07 | 1.11694 | 0.0225029 | 7.47183e+11 | 2.71159 | 40 | 11076.4ms | 10377903 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 690.382 | 1.43358e+07 | 0.434948 | 1.47838 | 1.16637e+11 | 3.17683 | 30 | 5237.31ms | 10377903 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 661.393 | 1.49641e+07 | 2.36722 | 4.51954 | 3.76441e+12 | 3.31602 | 30 | 5524.86ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1225.86 | 8.61867e+06 | 1.36323 | 5.38022 | 5.52174e+11 | 1.78908 | 40 | 5992.34ms | 11078530 |
| Glaze | 2(Loss) | true | 849.204 | 1.24414e+07 | 0.609281 | 0.139433 | 1.72384e+11 | 2.58273 | 30 | 8705.02ms | 11078526 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4001.95 | 2.64004e+06 | 0.274153 | 0.314586 | 2.09541e+09 | 0.547785 | 40 | 8272.73ms | 11078530 |
| Glaze | 2(Loss) | true | 2582.6 | 4.09095e+06 | 0.251334 | 0.209079 | 8.4575e+09 | 0.849047 | 80 | 6231.71ms | 11078526 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3112.02 | 2.63189e+06 | 0.24404 | 0.261426 | 3.30026e+09 | 0.704533 | 80 | 8299.33ms | 8588350 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 2838.22 | 2.88578e+06 | 0.994636 | 3.11207 | 1.31818e+11 | 0.772496 | 160 | 8767.89ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 2556.44 | 3.20387e+06 | 0.263431 | 0.335915 | 5.69867e+09 | 0.857689 | 80 | 10102.7ms | 8588350 |
| Glaze | 4(Loss) | true | 1924.98 | 4.25484e+06 | 0.200438 | 0.222004 | 5.81858e+09 | 1.13918 | 80 | 6459.36ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3765.75 | 2.175e+06 | 0.201252 | 0.434484 | 1.53281e+09 | 0.58216 | 80 | 7584.26ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 3494.21 | 2.34402e+06 | 0.155994 | 0.567443 | 2.13923e+09 | 0.627398 | 160 | 8094.3ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 2970.36 | 2.75741e+06 | 0.42185 | 0.0717371 | 5.41227e+09 | 0.738128 | 40 | 9289.14ms | 8588350 |
| Glaze | 4(Loss) | true | 2160.88 | 3.79035e+06 | 0.240257 | 0.119865 | 6.63436e+09 | 1.01473 | 80 | 6127.22ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3383.13 | 2.92544e+06 | 0.163115 | 0.488617 | 3.64323e+09 | 0.648093 | 160 | 9215.61ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 3289.16 | 3.00902e+06 | 0.268605 | 0.291863 | 2.61299e+09 | 0.666597 | 40 | 9441.65ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 2949.97 | 3.355e+06 | 0.285216 | 0.802048 | 7.32523e+09 | 0.743276 | 80 | 5095.21ms | 10377903 |
| Glaze | 4(Loss) | true | 2114.89 | 4.67974e+06 | 0.217775 | 0.033079 | 8.30904e+09 | 1.03687 | 80 | 7078.52ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4031.61 | 2.45489e+06 | 0.355505 | 0.194978 | 3.0466e+09 | 0.543807 | 40 | 8476.72ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 3868.05 | 2.55869e+06 | 0.233437 | 1.27214 | 2.85407e+09 | 0.566785 | 80 | 8704.86ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 3383.85 | 2.92482e+06 | 0.282567 | 1.0771 | 5.46425e+09 | 0.647915 | 80 | 9840.02ms | 10377903 |
| Glaze | 4(Loss) | true | 2330.69 | 4.24644e+06 | 0.478121 | 0.814593 | 1.64887e+10 | 0.94082 | 40 | 6725.93ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 801.995 | 555211 | 0.310253 | 0.31673 | 1.89901e+09 | 2.73382 | 640 | 7086.82ms | 466906 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 673.261 | 661372 | 0.422069 | 0.177581 | 2.4935e+09 | 3.25635 | 320 | 8502ms | 466906 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 667.833 | 666748 | 0.580275 | 0.00287457 | 5.98756e+08 | 3.2826 | 40 | 8556.53ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 546.667 | 814529 | 0.529317 | 0.784892 | 1.48708e+09 | 4.0109 | 80 | 5240.77ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1317.65 | 337931 | 0.761135 | 0.342458 | 5.29261e+08 | 1.66416 | 80 | 5167.11ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 1041.3 | 427617 | 0.29125 | 0.00175388 | 4.96353e+08 | 2.10589 | 320 | 6372.59ms | 466906 |
| Glaze | 3(Loss) | true | 983.628 | 452688 | 0.228841 | 0.102787 | 6.86821e+08 | 2.22942 | 640 | 6636.52ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 801.055 | 555862 | 0.222014 | 0.149375 | 9.74712e+08 | 2.73742 | 640 | 7878.28ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8263.34 | 54930 | 0.231841 | 0.266531 | 4.15185e+07 | 0.265189 | 2560 | 5577.55ms | 475954 |
| Glaze | 2(Loss) | true | 2835.63 | 160072 | 0.613342 | 0.47438 | 6.16902e+08 | 0.7731 | 640 | 8286.12ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8459.16 | 53658.4 | 0.24816 | 0.266642 | 4.5392e+07 | 0.259037 | 2560 | 5419.26ms | 475954 |
| Glaze | 2(Loss) | true | 3242.17 | 140000 | 0.360681 | 0.807021 | 6.52747e+08 | 0.676195 | 2560 | 7213.15ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 916.141 | 657386 | 0.746924 | 0.565252 | 3.85757e+09 | 2.39319 | 160 | 8410.02ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 855.694 | 703825 | 0.19105 | 0.396215 | 1.15718e+09 | 2.56195 | 640 | 9023.83ms | 631514 |
| Glaze | 3(Loss) | true | 785.34 | 766877 | 0.807573 | 0.343504 | 1.15063e+09 | 2.79193 | 30 | 9862.6ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 703.781 | 855747 | 0.334521 | 0.0272349 | 1.31117e+09 | 3.1152 | 160 | 5424.22ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1395.82 | 431472 | 0.237497 | 0.47592 | 6.72052e+08 | 1.57098 | 640 | 6384.65ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 1271.53 | 473648 | 0.803549 | 0.553765 | 1.15885e+09 | 1.72444 | 80 | 6977.64ms | 631514 |
| Glaze | 3(Loss) | true | 1104.08 | 545484 | 0.257903 | 0.0217936 | 1.26665e+09 | 1.98618 | 640 | 7853.9ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 1035.34 | 581703 | 0.474622 | 0.572066 | 1.2196e+09 | 2.11791 | 160 | 8272.94ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3851.96 | 177359 | 0.220972 | 0.0640884 | 1.96604e+08 | 0.569201 | 1280 | 9174.64ms | 716365 |
| Glaze | 2(Loss) | true | 902.671 | 756841 | 0.576801 | 0.0765277 | 1.52458e+09 | 2.42831 | 80 | 9663.23ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3867.74 | 176635 | 0.187297 | 0.227287 | 2.80193e+08 | 0.566848 | 2560 | 9105.65ms | 716365 |
| Glaze | 2(Loss) | true | 1794.8 | 380642 | 0.596823 | 0.0641595 | 1.65149e+09 | 1.22179 | 320 | 9882.34ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5879.88 | 75728.8 | 0.242438 | 0.239899 | 4.31452e+07 | 0.372762 | 1280 | 7713.03ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 5317.67 | 83735.2 | 0.162749 | 0.00181938 | 4.75435e+07 | 0.412178 | 2560 | 8544.18ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 3997.66 | 111384 | 0.327671 | 0.233022 | 8.52518e+07 | 0.54827 | 640 | 5823.24ms | 466906 |
| Glaze | 4(Loss) | true | 1732.47 | 257018 | 0.251111 | 0.291685 | 2.66586e+08 | 1.26574 | 640 | 6564.08ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6288.76 | 70805.1 | 0.142464 | 0.0870427 | 4.97564e+07 | 0.348432 | 4890 | 7426.31ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 5676.92 | 78436.2 | 0.752564 | 0.748157 | 2.78747e+07 | 0.386011 | 80 | 8277.37ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 4334.66 | 102725 | 0.279299 | 0.301926 | 5.26825e+07 | 0.505568 | 640 | 5507.5ms | 466906 |
| Glaze | 4(Loss) | true | 1804.44 | 246767 | 0.211547 | 0.270468 | 1.74407e+08 | 1.21518 | 640 | 6411.02ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6297.51 | 95634.5 | 0.519148 | 0.815357 | 6.31032e+08 | 0.348102 | 2560 | 9133.48ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 5758.63 | 104584 | 0.400896 | 0.223405 | 5.62524e+07 | 0.380343 | 320 | 5350.38ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 4715.84 | 127710 | 0.207824 | 0.250952 | 9.01673e+07 | 0.464744 | 1280 | 6634.62ms | 631514 |
| Glaze | 4(Loss) | true | 2096.73 | 287237 | 0.229788 | 0.0313776 | 2.78816e+08 | 1.04586 | 640 | 7407.77ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7067.39 | 85216.6 | 0.131145 | 0.147336 | 6.10747e+07 | 0.310097 | 4890 | 8897.9ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 6042.78 | 99665.9 | 0.289818 | 0.293011 | 1.06796e+08 | 0.362727 | 1280 | 5296.04ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 4991.02 | 120668 | 0.2069 | 0.372688 | 7.97841e+07 | 0.438984 | 1280 | 6375.2ms | 631514 |
| Glaze | 4(Loss) | true | 2171.4 | 277359 | 0.190438 | 0.493971 | 1.78555e+08 | 1.00984 | 640 | 7254.04ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 444.814 | 1.14266e+06 | 0.610644 | 0.385038 | 1.46059e+09 | 4.92989 | 30 | 7330.46ms | 532959 |
| Jsonifier | 2(Loss) | true | 435.406 | 1.16735e+06 | 0.25886 | 0.263578 | 2.92199e+09 | 5.03595 | 320 | 7417.65ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 382.558 | 1.32861e+06 | 0.474764 | 0.236394 | 1.19363e+09 | 5.7315 | 30 | 8416.04ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 313.61 | 1.62071e+06 | 0.736774 | 0.529683 | 2.28137e+10 | 6.99228 | 160 | 10069.6ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1(Tie) | true | 567.309 | 895930 | 0.709546 | 1.88355 | 1.61648e+09 | 3.86512 | 40 | 7046.34ms | 532959 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 563.239 | 902404 | 0.415737 | 0.0211979 | 1.12597e+09 | 3.89305 | 80 | 7122.07ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 481.404 | 1.05581e+06 | 0.684937 | 0.969394 | 1.56888e+09 | 4.55429 | 30 | 8117.12ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 405.681 | 1.25288e+06 | 0.528885 | 0.00931275 | 1.31723e+09 | 5.40559 | 30 | 9394.07ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1651.79 | 326639 | 0.256606 | 0.0659697 | 4.49622e+08 | 1.32672 | 640 | 8440.82ms | 565748 |
| Glaze | 2(Loss) | true | 873.997 | 617324 | 0.465627 | 0.268786 | 6.60985e+08 | 2.50788 | 80 | 7900.9ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6096.63 | 88497.9 | 0.326255 | 0.652104 | 1.06707e+08 | 0.359342 | 1280 | 8955.9ms | 565748 |
| Glaze | 2(Loss) | true | 1879.82 | 287017 | 0.431321 | 0.328817 | 2.45209e+08 | 1.16622 | 160 | 7424.93ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 528.624 | 1.27148e+06 | 0.337587 | 0.0900351 | 1.47394e+09 | 4.14796 | 80 | 8231.66ms | 704785 |
| Glaze | 2(Loss) | true | 507.697 | 1.32389e+06 | 0.518036 | 0.055171 | 1.41106e+09 | 4.31937 | 30 | 8500.16ms | 704785 |
| Jsonifier (two-stage) | 3(Loss) | true | 477.937 | 1.40632e+06 | 0.329177 | 0.00533276 | 8.57214e+08 | 4.58764 | 40 | 9007.74ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 415.559 | 1.61742e+06 | 0.203402 | 0.0466623 | 1.73173e+09 | 5.27676 | 160 | 5039ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 668.164 | 1.00594e+06 | 0.17293 | 0.247041 | 9.68364e+08 | 3.28164 | 320 | 7854.63ms | 704785 |
| Glaze | 2(Loss) | true | 633.597 | 1.06082e+06 | 0.296272 | 0.313176 | 1.58047e+09 | 3.4609 | 160 | 8165.31ms | 704785 |
| Jsonifier (two-stage) | 3(Loss) | true | 593.697 | 1.13212e+06 | 0.419308 | 0.146523 | 1.80277e+09 | 3.69331 | 80 | 8699.43ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 525.31 | 1.2795e+06 | 0.209947 | 0.939826 | 1.15457e+09 | 4.17408 | 160 | 9504.53ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1822.63 | 431488 | 0.840783 | 1.02765 | 4.21167e+09 | 1.20277 | 320 | 5580.55ms | 824646 |
| Glaze | 2(Loss) | true | 621.722 | 1.26494e+06 | 0.53549 | 0.439359 | 1.37647e+09 | 3.52587 | 30 | 6541.43ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 2110.17 | 372692 | 0.469103 | 0.144429 | 4.89055e+08 | 1.03883 | 160 | 9602.69ms | 824646 |
| Jsonifier | 2(Loss) | true | 1931.71 | 407122 | 0.881469 | 0.211686 | 1.03028e+09 | 1.13474 | 80 | 5185.66ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2148.19 | 236603 | 0.290038 | 0.319135 | 1.50695e+08 | 1.0208 | 320 | 6104.53ms | 532959 |
| Jsonifier | 2(Loss) | true | 1874.71 | 271119 | 0.197003 | 0.0994554 | 1.82578e+08 | 1.16975 | 640 | 7024.16ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 1778.91 | 285720 | 0.161817 | 0.165042 | 2.73614e+08 | 1.23271 | 1280 | 7306.74ms | 532959 |
| Glaze | 4(Loss) | true | 1486.38 | 341950 | 0.860565 | 0.574253 | 6.9276e+08 | 1.47536 | 80 | 8856.55ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2625.05 | 193622 | 0.276778 | 0.548839 | 9.19021e+07 | 0.835253 | 320 | 5711.1ms | 532959 |
| Jsonifier | 2(Loss) | true | 2180.13 | 233137 | 0.22766 | 0.348295 | 3.60584e+08 | 1.00564 | 1280 | 6611.19ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 2061.32 | 246575 | 0.496839 | 0.960969 | 1.20066e+08 | 1.06378 | 80 | 6977ms | 532959 |
| Glaze | 4(Loss) | true | 1688.89 | 300949 | 0.464095 | 0.915858 | 3.12118e+08 | 1.29841 | 160 | 8410.48ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2515.28 | 267221 | 0.433714 | 0.128804 | 1.07458e+08 | 0.871843 | 80 | 6898.91ms | 704785 |
| Jsonifier | 2(Loss) | true | 2285.09 | 294140 | 0.456972 | 0.336571 | 7.22681e+07 | 0.959642 | 40 | 7595.12ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 2231.78 | 301166 | 0.300004 | 0.555969 | 2.61225e+08 | 0.982584 | 320 | 7769.84ms | 704785 |
| Glaze | 4(Loss) | true | 1654.86 | 406158 | 0.295246 | 0.0431822 | 4.60159e+08 | 1.32517 | 320 | 5211.64ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2964.29 | 226744 | 0.193938 | 0.211931 | 1.2376e+08 | 0.739698 | 640 | 6523.56ms | 704785 |
| Jsonifier | 2(Loss) | true | 2668.96 | 251834 | 0.50598 | 1.00419 | 1.29893e+08 | 0.82158 | 80 | 7104.52ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 2559.46 | 262609 | 0.389293 | 0.0955832 | 1.67221e+08 | 0.856704 | 160 | 7437.16ms | 704785 |
| Glaze | 4(Loss) | true | 1858.63 | 361629 | 0.194082 | 0.363087 | 3.15266e+08 | 1.17988 | 640 | 9985.33ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 884.324 | 2838.4 | 0.404403 | 0.387731 | 644297 | 2.45034 | 4890 | 289.39ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 802.821 | 3126.56 | 0.16401 | 0.110066 | 8414.48 | 2.70166 | 320 | 324.716ms | 2632 |
| Glaze | 3(Loss) | true | 593.199 | 4231.41 | 0.311796 | 0.363305 | 851179 | 3.66461 | 4890 | 431.075ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 498.03 | 5040 | 0.2224 | 0.263852 | 5025.64 | 4.37339 | 40 | 516.438ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1217 | 2062.5 | 0.448942 | 0.0403877 | 3429.49 | 1.76159 | 40 | 261.505ms | 2632 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1023.5 | 2452.43 | 0.475131 | 0.294416 | 663943 | 2.10564 | 4890 | 302.944ms | 2632 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1016.37 | 2469.63 | 0.475526 | 0.191082 | 674408 | 2.12567 | 4890 | 300.917ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 764.66 | 3282.6 | 0.374418 | 0.848943 | 738681 | 2.83468 | 4890 | 382.368ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5257.98 | 477.383 | 0.20673 | 0.204985 | 2493.34 | 0.385503 | 2560 | 53.7187ms | 2632 |
| Glaze | 2(Loss) | true | 1994.06 | 1258.77 | 0.529224 | 0.632656 | 217011 | 1.06801 | 4890 | 130.938ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6167.37 | 406.992 | 0.12753 | 1.19464 | 689.66 | 0.326126 | 2560 | 45.8133ms | 2632 |
| Glaze | 2(Loss) | true | 2401.98 | 1045 | 0.231045 | 0.450586 | 3730.83 | 0.886113 | 640 | 111.43ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 993.984 | 3233.33 | 0.342456 | 0.205761 | 3678.16 | 2.18465 | 30 | 343.827ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 927.311 | 3465.81 | 0.405772 | 0.427941 | 967123 | 2.34289 | 4890 | 352.336ms | 3370 |
| Glaze | 3(Loss) | true | 691.158 | 4650 | 0.305005 | 0.0716332 | 6034.48 | 3.14928 | 30 | 488.45ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 630.173 | 5100 | 0.280829 | 0.0654022 | 8205.13 | 3.45674 | 40 | 545.185ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1326.68 | 2422.5 | 0.193939 | 0.623053 | 1765.82 | 1.63242 | 80 | 298.976ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 1231.08 | 2610.62 | 0.197869 | 1.64822 | 8538.79 | 1.76121 | 320 | 336.854ms | 3370 |
| Glaze | 3(Loss) | true | 1135.15 | 2831.25 | 0.222975 | 0.132626 | 3188.29 | 1.91194 | 80 | 340.576ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 957.581 | 3356.25 | 0.19721 | 0.0372301 | 3504.75 | 2.25861 | 80 | 446.291ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5301.02 | 655.391 | 0.502025 | 0.368171 | 13856.8 | 0.388725 | 1280 | 71.5199ms | 3643 |
| Glaze | 2(Loss) | true | 2081.14 | 1687.27 | 0.60794 | 0.0741393 | 269357 | 1.02821 | 2560 | 176.139ms | 3682 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6302.47 | 551.25 | 0.771176 | 0.675676 | 2891.51 | 0.327814 | 160 | 60.6622ms | 3643 |
| Glaze | 2(Loss) | true | 2420.11 | 1450.94 | 0.311228 | 1.04433 | 13050.8 | 0.886549 | 640 | 163.641ms | 3682 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1559.05 | 1610 | 0.579938 | 0.207469 | 3487.18 | 1.37185 | 40 | 170.267ms | 2632 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1549.13 | 1620.31 | 0.163675 | 0.0578258 | 2250.69 | 1.38623 | 320 | 174.249ms | 2632 |
| simdjson (ondemand) | 3(Loss) | true | 940.101 | 2670 | 0.300926 | 1.01946 | 5164.56 | 2.30254 | 80 | 336.373ms | 2632 |
| Glaze | 4(Loss) | true | 914.416 | 2745 | 0.318177 | 0.543478 | 3051.28 | 2.37618 | 40 | 268.454ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1943.91 | 1291.25 | 0.313969 | 0.0967118 | 1314.87 | 1.09929 | 80 | 157.096ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1849.68 | 1357.03 | 0.147943 | 0.0576037 | 2579.59 | 1.15618 | 640 | 199.803ms | 2632 |
| Glaze | 3(Loss) | true | 1676.87 | 1496.88 | 0.280483 | 0.787075 | 2820.36 | 1.27791 | 160 | 198.909ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1472.18 | 1705 | 0.360694 | 0.294118 | 1512.82 | 1.44563 | 40 | 195.754ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1725.57 | 1862.5 | 0.386501 | 0 | 4145.57 | 1.24786 | 80 | 191.981ms | 3370 |
| Jsonifier | 2(Loss) | true | 1653.44 | 1943.75 | 0.162797 | 0.240577 | 6408.45 | 1.30547 | 640 | 222.43ms | 3370 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1121.28 | 2866.25 | 0.255474 | 0.218531 | 4289.56 | 1.92705 | 80 | 322.232ms | 3370 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1120.12 | 2869.22 | 0.388256 | 1.2236 | 606839 | 1.93542 | 4890 | 298.376ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2021.31 | 1590 | 0.551926 | 0.421053 | 2310.34 | 1.06198 | 30 | 177.83ms | 3370 |
| Jsonifier | 2(Loss) | true | 1970.2 | 1631.25 | 0.319689 | 0.684932 | 2175.63 | 1.09145 | 80 | 193.879ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 1777.17 | 1808.43 | 0.62096 | 0.259202 | 616648 | 1.21234 | 4890 | 201.223ms | 3370 |
| Glaze | 4(Loss) | true | 908.839 | 3536.25 | 0.249392 | 0.439908 | 24888.7 | 2.37951 | 320 | 249.666ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 344.162 | 13724.8 | 0.448273 | 0.561547 | 4.84512e+06 | 6.35583 | 1280 | 1457.22ms | 4953 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 340.943 | 13854.4 | 0.609914 | 0 | 2.28487e+06 | 6.41635 | 320 | 1414.11ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 208.88 | 22613.7 | 0.202098 | 0.677042 | 1.02136e+07 | 10.478 | 4890 | 2305.29ms | 4953 |
| Glaze | 4(Loss) | true | 195.892 | 24113 | 0.478795 | 0.233379 | 8.53061e+06 | 11.1793 | 640 | 2457.7ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 422.977 | 11167.4 | 0.243328 | 0.119489 | 3.61073e+06 | 5.16938 | 4890 | 1378.71ms | 4953 |
| Jsonifier | 2(Loss) | true | 409.438 | 11536.7 | 0.127984 | 0.552005 | 6540.23 | 5.34271 | 30 | 1437.73ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 240.709 | 19623.5 | 0.223651 | 0.306407 | 9.41899e+06 | 9.0886 | 4890 | 2230.8ms | 4953 |
| Glaze | 4(Loss) | true | 223.181 | 21164.7 | 0.181818 | 0.181951 | 7.24114e+06 | 9.80851 | 4890 | 2390.77ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 957.349 | 4612.23 | 0.294948 | 0.043266 | 904943 | 2.27097 | 4890 | 476.757ms | 4630 |
| Glaze | 2(Loss) | true | 633.957 | 6965 | 0.158867 | 0.408457 | 4897.44 | 3.43522 | 40 | 684.234ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 950.254 | 4646.67 | 0.199371 | 0 | 2574.71 | 2.2908 | 30 | 487.218ms | 4630 |
| Glaze | 2(Loss) | true | 730.44 | 6045 | 0.177202 | 0.0275786 | 4589.74 | 2.97871 | 40 | 634.966ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 792.875 | 14315.8 | 0.399163 | 1.4404 | 4.17966e+06 | 2.75954 | 1280 | 1484.6ms | 11902 |
| Jsonifier | 2(Loss) | true | 763.83 | 14860.2 | 0.569086 | 0.27096 | 4.57702e+06 | 2.86476 | 640 | 1502.8ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 472.804 | 24007.1 | 0.265243 | 0.176202 | 1.03802e+07 | 4.63044 | 2560 | 2422.4ms | 11902 |
| Glaze | 4(Loss) | true | 421.33 | 26940 | 0.130299 | 0.246853 | 36965.5 | 5.19661 | 30 | 2766.67ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 912.909 | 12433.5 | 0.513948 | 0.136478 | 1.04535e+07 | 2.39407 | 2560 | 1475.38ms | 11902 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 910.438 | 12467.2 | 0.314697 | 0.0278778 | 3.94063e+06 | 2.40157 | 2560 | 1514.49ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 550.959 | 20601.6 | 0.24181 | 0.258279 | 1.21355e+07 | 3.97159 | 4890 | 2319.23ms | 11902 |
| Glaze | 4(Loss) | true | 461.362 | 24602.4 | 0.30133 | 0.290979 | 1.40696e+07 | 4.74572 | 2560 | 2721.6ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2515.08 | 5610 | 0.43031 | 0.296209 | 17482.8 | 0.865986 | 30 | 575.223ms | 14795 |
| Glaze | 2(Loss) | true | 1702.36 | 8288.28 | 0.511866 | 0.496372 | 2.30383e+06 | 1.28259 | 1280 | 842.486ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2666.59 | 5291.25 | 0.0962364 | 0.446849 | 2074.37 | 0.816328 | 80 | 564.486ms | 14795 |
| Glaze | 2(Loss) | true | 1932.48 | 7301.29 | 0.252603 | 0.203707 | 1.66335e+06 | 1.12969 | 4890 | 744.622ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10758.3 | 439.062 | 0.661738 | 0.21398 | 2701.31 | 0.188518 | 320 | 58.56ms | 4953 |
| Glaze | 2(Loss) | true | 7955.45 | 593.75 | 0.811917 | 0.635593 | 1859.18 | 0.261609 | 80 | 63.3669ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 6017.26 | 785 | 0.728372 | 0.211864 | 1307.69 | 0.352705 | 40 | 84.5309ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 4303.92 | 1097.5 | 0.609264 | 0.828313 | 1788.46 | 0.491177 | 40 | 116.119ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12259 | 385.312 | 0.975088 | 1.04334 | 4517.14 | 0.164802 | 320 | 41.7544ms | 4953 |
| Glaze | 2(Loss) | true | 8823.91 | 535.312 | 0.59367 | 1.48104 | 3231.88 | 0.22815 | 320 | 57.3351ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 6463.7 | 730.781 | 0.199142 | 0.57398 | 2710.88 | 0.323094 | 1280 | 79.1188ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 4771.26 | 990 | 0.705033 | 0 | 1948.72 | 0.444347 | 40 | 107.58ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14271.9 | 795.312 | 0.352648 | 0.663544 | 2517.14 | 0.147911 | 320 | 96.4475ms | 11902 |
| Glaze | 2(Loss) | true | 10449.4 | 1086.25 | 0.425282 | 0.115207 | 1707.28 | 0.203531 | 80 | 112.151ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 8245.01 | 1376.67 | 0.570511 | 1.19617 | 1850.57 | 0.259083 | 30 | 148.842ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 6621.46 | 1714.22 | 0.0875248 | 0.632911 | 1440.7 | 0.324351 | 640 | 173.279ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15757.2 | 720.348 | 0.711931 | 0.511799 | 128608 | 0.132987 | 4890 | 76.1081ms | 11902 |
| Glaze | 2(Loss) | true | 11107.7 | 1021.88 | 1.01432 | 0.304878 | 34378.9 | 0.189772 | 320 | 105.609ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 8731.26 | 1300 | 0.368818 | 1.01523 | 689.655 | 0.244614 | 30 | 137.186ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 6963.58 | 1630 | 0.222958 | 0 | 2113.21 | 0.30791 | 160 | 173.059ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 531.917 | 5778.52 | 0.761741 | 1.07822 | 2.48003e+06 | 4.09368 | 1280 | 597.385ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 444.577 | 6913.75 | 0.245104 | 0.490552 | 22973.1 | 4.90496 | 80 | 699.159ms | 3223 |
| Glaze | 3(Loss) | true | 381.351 | 8060 | 0.379039 | 0.247525 | 28000 | 5.7252 | 30 | 878.693ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 341.521 | 9000 | 0.213095 | 0.184843 | 11034.5 | 6.39226 | 30 | 952.413ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 779.502 | 3943.15 | 0.366119 | 0.384252 | 1.01915e+06 | 2.78337 | 4890 | 510.216ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 633.261 | 4853.75 | 1.27502 | 0.0773196 | 1.22557e+06 | 3.43571 | 320 | 603.889ms | 3223 |
| Glaze | 3(Loss) | true | 500.058 | 6146.67 | 0.28907 | 0.646552 | 9471.26 | 4.34974 | 30 | 745.732ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 402.447 | 7637.5 | 0.218326 | 0.185833 | 11121.8 | 5.41649 | 40 | 916.639ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3733.23 | 823.333 | 0.953931 | 0 | 1850.57 | 0.5571 | 30 | 72.3485ms | 3223 |
| Glaze | 2(Loss) | true | 1832.95 | 1676.91 | 0.799849 | 1.18783 | 879723 | 1.15937 | 4890 | 176.807ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5184.93 | 592.812 | 0.339495 | 0.0527426 | 1296.14 | 0.3949 | 320 | 63.4902ms | 3223 |
| Glaze | 2(Loss) | true | 2202.02 | 1395.85 | 0.568027 | 0.505501 | 307414 | 0.972808 | 4890 | 143.365ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 779.418 | 7144.44 | 0.314895 | 0.0788872 | 2.47501e+06 | 2.79733 | 4890 | 719.785ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 766.569 | 7264.19 | 0.382897 | 1.30266 | 3.7831e+06 | 2.84667 | 4890 | 749.458ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 598.703 | 9300.94 | 0.287194 | 0.710948 | 3.48911e+06 | 3.64599 | 4890 | 952.209ms | 5839 |
| Glaze | 4(Loss) | true | 571.424 | 9744.96 | 0.356283 | 0.858006 | 3.08595e+06 | 3.8238 | 2560 | 1022.75ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1074.48 | 5182.5 | 0.48497 | 0.225611 | 1.61715e+06 | 2.02338 | 2560 | 631.166ms | 5839 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1073.73 | 5186.13 | 0.364502 | 0.0549542 | 914802 | 2.0286 | 2560 | 652.051ms | 5839 |
| Glaze | 3(Loss) | true | 729.339 | 7635 | 0.178886 | 0.972763 | 7461.54 | 2.99075 | 40 | 895.991ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 697.808 | 7980 | 1.28841 | 0.0938967 | 845671 | 3.12906 | 80 | 910.952ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4613.38 | 1434.22 | 0.678711 | 0.536382 | 242572 | 0.461648 | 2560 | 164.275ms | 6938 |
| Glaze | 2(Loss) | true | 2269.26 | 2925 | 0.41961 | 0.170648 | 6025.64 | 0.952162 | 40 | 295.57ms | 6960 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5041.21 | 1312.5 | 0.826898 | 0.568182 | 4711.54 | 0.423847 | 40 | 134.973ms | 6938 |
| Glaze | 2(Loss) | true | 2763 | 2402.31 | 0.546806 | 1.35671 | 843789 | 0.780602 | 4890 | 245.546ms | 6960 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3830.15 | 802.5 | 0.382345 | 0 | 753.165 | 0.549527 | 80 | 85.2986ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 3659.16 | 840 | 0.933886 | 0.398406 | 2461.54 | 0.588458 | 40 | 91.5182ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 2434.01 | 1262.81 | 1.16685 | 0.12975 | 555834 | 0.875427 | 2560 | 127.798ms | 3223 |
| Glaze | 4(Loss) | true | 2159.34 | 1423.44 | 0.219246 | 0.502403 | 3116.67 | 0.993915 | 320 | 149.926ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4088.04 | 751.875 | 0.372069 | 0.838223 | 2504.31 | 0.506378 | 320 | 79.7795ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 3854.16 | 797.5 | 0.332612 | 0.156495 | 1125.79 | 0.544093 | 160 | 85.0703ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 2943.09 | 1044.38 | 0.386702 | 0.0598086 | 2609.67 | 0.725314 | 160 | 108.554ms | 3223 |
| Glaze | 4(Loss) | true | 2466.35 | 1246.25 | 0.472209 | 0.301811 | 2770.57 | 0.869446 | 80 | 138.132ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5831.58 | 954.888 | 0.562337 | 0.69418 | 140996 | 0.363658 | 4890 | 99.7172ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 5354.33 | 1040 | 0.529979 | 0.240964 | 2430.38 | 0.398112 | 80 | 112.951ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 3765.98 | 1478.63 | 0.821935 | 0.866855 | 378125 | 0.568824 | 2560 | 150.284ms | 5839 |
| Glaze | 4(Loss) | true | 3255.54 | 1710.47 | 0.456433 | 0.36223 | 298054 | 0.661174 | 4890 | 177.251ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6558.42 | 849.062 | 0.329654 | 0.480769 | 2506.96 | 0.316577 | 320 | 96.3292ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 5454.3 | 1020.94 | 0.231399 | 0.709001 | 1785.95 | 0.388515 | 320 | 121.593ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 4747.68 | 1172.89 | 0.123037 | 0.956591 | 2665.6 | 0.449216 | 1280 | 130.387ms | 5839 |
| Glaze | 4(Loss) | true | 3727.87 | 1493.75 | 0.275297 | 0.589226 | 1352.85 | 0.568719 | 80 | 155.691ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 744.993 | 6217.5 | 0.29301 | 0.0670601 | 13275.6 | 2.9217 | 40 | 632.438ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 650.219 | 7123.75 | 0.177006 | 0.617938 | 12719.9 | 3.35229 | 80 | 753.261ms | 4857 |
| Glaze | 3(Loss) | true | 613.381 | 7551.57 | 0.272546 | 0.496533 | 2.0714e+06 | 3.55629 | 4890 | 797.255ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 442.266 | 10473.3 | 0.354409 | 0.319285 | 41333.3 | 4.93572 | 30 | 1128.42ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1187.69 | 3900 | 0.242905 | 0.170648 | 3589.74 | 1.83387 | 40 | 494.188ms | 4857 |
| Glaze | 2(Loss) | true | 998.292 | 4639.92 | 0.530629 | 1.06698 | 1.55182e+06 | 2.17645 | 2560 | 548.497ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 870.676 | 5320 | 0.147281 | 0.653595 | 4911.39 | 2.50343 | 80 | 619.637ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 602.144 | 7692.5 | 0.269463 | 0.293351 | 34373.4 | 3.6223 | 80 | 873.975ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5489.77 | 843.75 | 0.236976 | 0 | 2558.69 | 0.384203 | 640 | 100.395ms | 4857 |
| Glaze | 2(Loss) | true | 2140.03 | 2164.45 | 0.793547 | 0.467038 | 755235 | 1.00779 | 2560 | 225.326ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5938.46 | 780 | 0.82117 | 0.862069 | 1641.03 | 0.345481 | 40 | 83.7031ms | 4857 |
| Glaze | 2(Loss) | true | 2723.2 | 1700.94 | 0.141307 | 0.165624 | 1848.65 | 0.787307 | 320 | 183.895ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 854.493 | 7478.79 | 0.436212 | 1.09994 | 2.72457e+06 | 2.55329 | 2560 | 760.666ms | 6701 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 853.214 | 7490 | 0.218023 | 0.581916 | 10666.7 | 2.56067 | 40 | 784.493ms | 6701 |
| Glaze | 3(Loss) | true | 702.912 | 9091.56 | 0.502602 | 0.286108 | 2.67261e+06 | 3.10537 | 1280 | 925.208ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 575.336 | 11107.5 | 0.250079 | 0.271942 | 3.77311e+06 | 3.7978 | 4890 | 1126.69ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1203.5 | 5310 | 0.175838 | 0.0628141 | 3487.18 | 1.81083 | 40 | 627.675ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1137.11 | 5620 | 0.198251 | 0.178253 | 3724.14 | 1.91781 | 30 | 674.412ms | 6701 |
| Glaze | 3(Loss) | true | 1088.13 | 5873.01 | 0.548217 | 0.782266 | 2.65379e+06 | 2.00022 | 2560 | 679.189ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 781.091 | 8181.6 | 0.365023 | 0.0739794 | 4.36139e+06 | 2.79125 | 4890 | 892.05ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4094.68 | 1717.91 | 0.540423 | 0.437831 | 421483 | 0.525524 | 4890 | 176.465ms | 7376 |
| Glaze | 2(Loss) | true | 2052.31 | 3427.51 | 0.461821 | 0.425915 | 1.22521e+06 | 1.05638 | 4890 | 351.847ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4396.44 | 1600 | 0.67007 | 0.208768 | 3448.28 | 0.483993 | 30 | 163.38ms | 7376 |
| Glaze | 2(Loss) | true | 2371.98 | 2965.58 | 0.554714 | 0.569514 | 1.32333e+06 | 0.907706 | 4890 | 306.123ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2247.86 | 2060.62 | 0.202266 | 0.395859 | 2779.48 | 0.959412 | 160 | 220.332ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 2069.22 | 2238.53 | 0.570214 | 0.257714 | 796728 | 1.04471 | 4890 | 243.827ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 1560.91 | 2967.5 | 0.304949 | 0.253378 | 3275.64 | 1.39017 | 40 | 304.082ms | 4857 |
| Glaze | 4(Loss) | true | 666.474 | 6950 | 0.177334 | 0.324792 | 12151.9 | 3.27033 | 80 | 405.527ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2786.16 | 1662.5 | 0.466296 | 0.0501002 | 2403.85 | 0.768643 | 40 | 206.281ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 2569.32 | 1802.81 | 0.121214 | 0.603032 | 1528.12 | 0.836993 | 320 | 216.816ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 2174.93 | 2129.73 | 0.639366 | 0.303554 | 474665 | 0.993303 | 2560 | 241.338ms | 4857 |
| Glaze | 4(Loss) | true | 1490.29 | 3108.12 | 0.136728 | 0.896772 | 2889.54 | 1.45478 | 160 | 336.216ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2501.2 | 2555 | 0.169299 | 0.0977517 | 2993.71 | 0.864843 | 160 | 267.393ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 2033.59 | 3142.5 | 0.37596 | 0.132415 | 5583.33 | 1.06512 | 40 | 337.933ms | 6701 |
| Glaze | 3(Loss) | true | 1369.16 | 4667.5 | 0.19388 | 0.0535332 | 3275.64 | 1.58963 | 40 | 481.817ms | 6701 |
| Jsonifier (two-stage) | 4(Loss) | true | 1219.57 | 5240 | 0.8805 | 0 | 63862.1 | 1.77742 | 30 | 268.514ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3057.69 | 2090 | 0.333963 | 0.317965 | 1948.72 | 0.704432 | 40 | 258.447ms | 6701 |
| Jsonifier | 2(Loss) | true | 2950.91 | 2165.62 | 0.178684 | 0.0865052 | 2395.83 | 0.727557 | 160 | 253.885ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 2930.61 | 2180.62 | 0.197097 | 0.484883 | 2955.58 | 0.73636 | 160 | 264.297ms | 6701 |
| Glaze | 4(Loss) | true | 1734.21 | 3685 | 0.128632 | 0.203943 | 1797.47 | 1.25316 | 80 | 408.23ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 776.252 | 2077.5 | 0.530869 | 0.120192 | 4865.38 | 2.75234 | 40 | 222.935ms | 1691 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 678.927 | 2375.31 | 0.56562 | 0.124828 | 462094 | 3.18371 | 2560 | 249.812ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 678.54 | 2376.67 | 0.594471 | 0.27972 | 5988.51 | 3.19176 | 30 | 257.674ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 431.41 | 3738.12 | 0.15164 | 0.15025 | 5141.12 | 5.02886 | 160 | 384.892ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1125.28 | 1433.12 | 0.186454 | 0.606849 | 2284.87 | 1.89118 | 320 | 195.606ms | 1691 |
| Glaze | 2(Loss) | true | 988.606 | 1631.25 | 0.402074 | 0.684932 | 3441.46 | 2.1713 | 80 | 214.115ms | 1691 |
| Jsonifier (two-stage) | 3(Loss) | true | 886.178 | 1819.8 | 0.49737 | 1.00769 | 400602 | 2.42893 | 4890 | 224.093ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 553.942 | 2911.25 | 0.193171 | 0.128645 | 2530.06 | 3.91725 | 80 | 350.224ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5255.66 | 362.188 | 1.00499 | 1.6129 | 4239.71 | 0.397529 | 320 | 40.5116ms | 1996 |
| Glaze | 2(Loss) | true | 1870.8 | 1017.5 | 0.5179 | 0 | 2221.52 | 1.14163 | 80 | 95.8064ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6957.9 | 273.579 | 0.349576 | 2.15681 | 4472.57 | 0.2788 | 4890 | 32.2199ms | 1996 |
| Glaze | 2(Loss) | true | 2768.78 | 687.5 | 0.749239 | 0.181488 | 4245.28 | 0.737876 | 160 | 74.6423ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 846.926 | 2430 | 0.322442 | 0.409836 | 4911.39 | 2.5589 | 80 | 255.866ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 787.009 | 2615 | 0.272959 | 0.576923 | 4075.95 | 2.75161 | 80 | 281.572ms | 2158 |
| Glaze | 3(Loss) | true | 728.53 | 2824.91 | 0.463169 | 0.132431 | 837138 | 2.97569 | 4890 | 285.026ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 543.733 | 3785 | 0.194869 | 0.197759 | 8704.4 | 3.99714 | 160 | 395.756ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1193.06 | 1725 | 0.940709 | 0 | 84263.3 | 1.80525 | 320 | 228.344ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 1046.01 | 1967.5 | 0.422407 | 0.212224 | 2762.82 | 2.04849 | 40 | 245.169ms | 2158 |
| Glaze | 3(Loss) | true | 978.285 | 2103.71 | 0.675208 | 0.471262 | 516520 | 2.20719 | 2560 | 252.093ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 678.099 | 3035 | 0.269661 | 0.123711 | 10717 | 3.19825 | 160 | 353.575ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3961.2 | 690 | 1.27183 | 0.485437 | 2310.34 | 0.516702 | 30 | 58.7142ms | 2866 |
| Glaze | 2(Loss) | true | 2210.42 | 1236.52 | 0.649245 | 0.703067 | 315160 | 0.963907 | 4890 | 132.78ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6129.18 | 445.938 | 0.326893 | 0.383944 | 2720 | 0.332449 | 1280 | 49.8433ms | 2866 |
| Glaze | 2(Loss) | true | 2805.11 | 974.375 | 0.466197 | 1.10246 | 3301.49 | 0.74423 | 160 | 111.287ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2646.42 | 609.375 | 0.243949 | 0.813835 | 1414.32 | 0.784388 | 640 | 66.0435ms | 1691 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2636.96 | 611.562 | 0.342254 | 0.356415 | 1401.94 | 0.785922 | 320 | 66.3146ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 1983.29 | 813.125 | 0.546544 | 0.0768049 | 3159.98 | 1.06629 | 160 | 85.6562ms | 1691 |
| Glaze | 4(Loss) | true | 1740.28 | 926.667 | 0.886161 | 0.714286 | 2022.99 | 1.20063 | 30 | 89.5671ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3112.5 | 518.125 | 0.589633 | 0.120773 | 1493.32 | 0.656291 | 160 | 61.2155ms | 1691 |
| simdjson (ondemand) | 2(Loss) | true | 2532.98 | 636.667 | 1.40553 | 0.526316 | 2402.3 | 0.820934 | 30 | 81.8891ms | 1691 |
| Glaze | 3(Loss) | true | 2385.82 | 675.938 | 0.252304 | 0.688705 | 1861.4 | 0.85537 | 640 | 78.6022ms | 1691 |
| Jsonifier (two-stage) | 4(Loss) | true | 1480.78 | 1089.06 | 0.294732 | 0.143678 | 3296.92 | 1.42255 | 320 | 67.6771ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3081.75 | 667.812 | 0.397264 | 0.789229 | 2252.25 | 0.676874 | 320 | 72.129ms | 2158 |
| Jsonifier | 2(Loss) | true | 2782 | 739.766 | 1.1044 | 2.11908 | 170876 | 0.752254 | 2560 | 75.5004ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 2464.71 | 835 | 0.465287 | 0.3003 | 2415.09 | 0.860073 | 160 | 90.342ms | 2158 |
| Glaze | 4(Loss) | true | 2102.71 | 978.75 | 0.785838 | 1.42487 | 4732.59 | 1.0133 | 80 | 103.234ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3649.59 | 563.906 | 0.339197 | 0.578512 | 2341.52 | 0.564015 | 640 | 66.0708ms | 2158 |
| Jsonifier | 2(Loss) | true | 3579.18 | 575 | 0.847265 | 0.436681 | 1898.73 | 0.587315 | 80 | 68.4517ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 3057.42 | 673.125 | 0.374554 | 1.03189 | 2034.09 | 0.679521 | 320 | 77.8846ms | 2158 |
| Glaze | 4(Loss) | true | 1220.18 | 1686.67 | 0.549256 | 0.197239 | 2574.71 | 1.74056 | 30 | 96.0594ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 882.557 | 4743.75 | 0.16705 | 0.0263574 | 5023.73 | 2.47085 | 80 | 501.39ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 692.136 | 6048.85 | 0.362877 | 0.176405 | 2.35599e+06 | 3.15133 | 4890 | 614.799ms | 4390 |
| Glaze | 3(Loss) | true | 546.842 | 7656.02 | 0.453472 | 0.481918 | 3.08565e+06 | 3.98911 | 2560 | 786.233ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 368.331 | 11366.5 | 0.237014 | 0.330717 | 3.54904e+06 | 5.93224 | 4890 | 1162.06ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1048.96 | 3991.21 | 0.382504 | 0.571332 | 1.13969e+06 | 2.06649 | 4890 | 489.033ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 836.176 | 5006.88 | 0.090509 | 0.0124844 | 3285.77 | 2.59951 | 160 | 593.01ms | 4390 |
| Glaze | 3(Loss) | true | 709.899 | 5897.5 | 0.166132 | 0.436128 | 3839.74 | 3.07122 | 40 | 695.235ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 399.458 | 10480.8 | 0.575435 | 0.264574 | 2.32788e+06 | 5.47049 | 640 | 1164.42ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4453.86 | 940 | 0.644551 | 0.265252 | 2936.71 | 0.475985 | 80 | 87.7107ms | 4390 |
| Glaze | 2(Loss) | true | 1750.81 | 2391.25 | 0.259777 | 0.157068 | 3087.03 | 1.22706 | 80 | 218.433ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5533.75 | 756.562 | 0.371459 | 0.123762 | 2527.33 | 0.379932 | 320 | 80.4406ms | 4390 |
| Glaze | 2(Loss) | true | 2309.07 | 1813.12 | 0.202351 | 0.582591 | 2153.69 | 0.928556 | 160 | 191.139ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1430.83 | 6250.59 | 0.341657 | 0.116488 | 2.23014e+06 | 1.52458 | 4890 | 630.937ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 1291.33 | 6925.85 | 0.266586 | 0.426972 | 1.66698e+06 | 1.6904 | 4890 | 712.748ms | 9378 |
| Glaze | 3(Loss) | true | 905.222 | 9879.96 | 0.353652 | 0.0422868 | 3.12537e+06 | 2.41291 | 2560 | 992.1ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 740.18 | 12082.9 | 0.212806 | 0.117091 | 3.23311e+06 | 2.95206 | 4890 | 1222.18ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1712.23 | 5223.33 | 0.150364 | 0.0637755 | 1850.57 | 1.27629 | 30 | 613.152ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 1551.69 | 5763.75 | 0.11232 | 0.108319 | 3352.85 | 1.40607 | 80 | 716.099ms | 9378 |
| Glaze | 3(Loss) | true | 1073.98 | 8327.5 | 0.0960239 | 0.468127 | 2557.69 | 2.03284 | 40 | 912.193ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 800.835 | 11167.8 | 0.287525 | 0.33902 | 5.04191e+06 | 2.72774 | 4890 | 1230.56ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3665.48 | 2997.5 | 0.319454 | 0.166528 | 7335.44 | 0.587505 | 80 | 173.497ms | 11521 |
| Glaze | 2(Loss) | true | 2779.45 | 3953.05 | 0.42973 | 0.437691 | 1.41112e+06 | 0.7803 | 4890 | 401.953ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7947.4 | 1382.5 | 0.422377 | 0.181159 | 2727.85 | 0.268126 | 80 | 143.958ms | 11521 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3333.98 | 3295.54 | 0.424995 | 2.7236 | 959248 | 0.64741 | 4890 | 347.502ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1341.84 | 3120.06 | 0.576605 | 0.106842 | 1.58268e+06 | 1.61727 | 4890 | 323.446ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1300.2 | 3220 | 0.318423 | 0.514933 | 4205.13 | 1.66552 | 40 | 333.734ms | 4390 |
| Glaze | 3(Loss) | true | 970.531 | 4313.75 | 0.163627 | 1.28719 | 3985.76 | 2.24401 | 80 | 478.728ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 752.146 | 5566.25 | 0.146258 | 0.33799 | 5302.22 | 2.89903 | 80 | 582.238ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1454.73 | 2877.93 | 0.458425 | 0.235537 | 851153 | 1.48525 | 4890 | 318.603ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1382.88 | 3027.46 | 0.517689 | 0.658476 | 628831 | 1.56851 | 2560 | 331.011ms | 4390 |
| Glaze | 3(Loss) | true | 1011.3 | 4139.84 | 0.903508 | 0.075543 | 1.79078e+06 | 2.13841 | 1280 | 442.579ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 807.639 | 5183.79 | 0.499011 | 0.042934 | 1.71299e+06 | 2.69682 | 2560 | 547.752ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2448.05 | 3653.33 | 0.285529 | 0.642792 | 3264.37 | 0.885384 | 30 | 384.381ms | 9378 |
| Jsonifier | 2(Loss) | true | 2114.3 | 4230.04 | 0.650125 | 0.150297 | 1.93608e+06 | 1.02905 | 2560 | 455.091ms | 9378 |
| Glaze | 3(Loss) | true | 1554.73 | 5752.5 | 0.164535 | 0.0723798 | 3583.33 | 1.39871 | 40 | 610.415ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1449.46 | 6170.29 | 0.283839 | 0.280814 | 1.4999e+06 | 1.50485 | 4890 | 628.169ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2720.47 | 3287.5 | 0.311647 | 0.0759878 | 4198.72 | 0.796012 | 40 | 375.041ms | 9378 |
| Jsonifier | 2(Loss) | true | 2339.2 | 3823.33 | 0.271388 | 0.08726 | 3229.89 | 0.929658 | 30 | 424.28ms | 9378 |
| Glaze | 3(Loss) | true | 1644.79 | 5437.5 | 0.157041 | 0.015328 | 2916.67 | 1.32431 | 40 | 592.728ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1558.79 | 5737.5 | 0.161385 | 0.305944 | 3429.49 | 1.39932 | 40 | 599.916ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1382.05 | 3221.82 | 0.421827 | 0.0650204 | 903191 | 1.5687 | 4890 | 334.105ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 957.571 | 4650 | 0.267889 | 0.143575 | 4655.17 | 2.26907 | 30 | 486.995ms | 4669 |
| Glaze | 3(Loss) | true | 733.559 | 6070 | 0.164222 | 0.788709 | 7949.37 | 2.97023 | 80 | 612.009ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 526.271 | 8460.86 | 0.476968 | 0.0138486 | 2.08457e+06 | 4.14872 | 1280 | 858.543ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1666.12 | 2672.5 | 0.29921 | 0.403727 | 2557.69 | 1.28555 | 40 | 307.802ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1040.34 | 4280.06 | 0.407933 | 0.552062 | 1.49069e+06 | 2.08991 | 4890 | 466.889ms | 4669 |
| Glaze | 3(Loss) | true | 893.977 | 4980.78 | 0.498241 | 0.504461 | 1.57657e+06 | 2.43294 | 2560 | 535.338ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 585.514 | 7604.79 | 0.333065 | 0.0382512 | 3.13719e+06 | 3.71775 | 4890 | 786.982ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6864.34 | 648.672 | 0.415941 | 0.729316 | 9318.02 | 0.298951 | 1280 | 70.0744ms | 4669 |
| Glaze | 2(Loss) | true | 1784.88 | 2494.69 | 1.15676 | 1.2814 | 532961 | 1.20994 | 640 | 234.354ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7826.24 | 568.945 | 0.195455 | 0.74281 | 3165.75 | 0.26517 | 2560 | 61.96ms | 4669 |
| Glaze | 2(Loss) | true | 2415.12 | 1843.68 | 0.665079 | 0.0365256 | 735236 | 0.886531 | 4890 | 186.34ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1640.62 | 4610.78 | 0.986483 | 0.401647 | 1.32406e+06 | 1.32513 | 640 | 469.586ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 1458.41 | 5186.84 | 0.695871 | 0.0112954 | 3.33506e+06 | 1.49227 | 2560 | 520.55ms | 7932 |
| Glaze | 3(Loss) | true | 1046.72 | 7226.88 | 0.0782924 | 0.147237 | 5122.25 | 2.08467 | 160 | 776.679ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 861.148 | 8784.26 | 0.480834 | 0.163467 | 4.5671e+06 | 2.53539 | 2560 | 895.399ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1930.96 | 3917.5 | 0.18021 | 0.233447 | 1993.59 | 1.12726 | 40 | 449.279ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 1654.05 | 4573.33 | 0.255371 | 0.218182 | 4091.95 | 1.31466 | 30 | 506.184ms | 7932 |
| Glaze | 3(Loss) | true | 1132.76 | 6677.97 | 0.396822 | 0.249809 | 1.79771e+06 | 1.9256 | 2560 | 707.83ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 954.934 | 7921.53 | 0.313734 | 0.349985 | 3.0203e+06 | 2.28178 | 4890 | 823.078ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6270.99 | 1406.56 | 0.320632 | 2.23719 | 6508.52 | 0.340735 | 320 | 158.036ms | 9249 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1781.92 | 4950.02 | 0.59837 | 5.53959 | 4.29004e+06 | 1.22187 | 4890 | 477.422ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6582.49 | 1340 | 0.64352 | 0.248139 | 2974.36 | 0.32304 | 40 | 140.865ms | 9249 |
| Glaze | 2(Loss) | true | 1641.41 | 5373.75 | 1.88821 | 1.03408 | 3.29461e+06 | 1.32104 | 320 | 440.159ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3949.18 | 1127.5 | 0.522688 | 1.57658 | 2778.48 | 0.540806 | 80 | 119.919ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 3040.9 | 1464.27 | 0.533294 | 0.204269 | 298185 | 0.706456 | 4890 | 153.553ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 2404.18 | 1852.07 | 0.46313 | 0.139133 | 359772 | 0.896135 | 4890 | 199.916ms | 4669 |
| Glaze | 4(Loss) | true | 1921.34 | 2317.51 | 0.524187 | 0.0660002 | 721645 | 1.12541 | 4890 | 234.955ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4587.46 | 970.625 | 0.37215 | 0.322997 | 2087.66 | 0.456902 | 160 | 104.962ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 3353.67 | 1327.71 | 0.553711 | 0.679402 | 264290 | 0.635481 | 4890 | 140.718ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 2990.9 | 1488.75 | 0.252592 | 0.0840336 | 2262.58 | 0.716173 | 160 | 160.003ms | 4669 |
| Glaze | 4(Loss) | true | 2276.42 | 1956.02 | 0.726257 | 0.148 | 258306 | 0.938529 | 1280 | 202.598ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4890.7 | 1546.72 | 0.749364 | 0.467548 | 343913 | 0.439053 | 2560 | 163.806ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 4282.83 | 1766.25 | 0.333186 | 0.211864 | 2770.57 | 0.503955 | 80 | 184.299ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 3342.87 | 2262.89 | 0.625828 | 0.306326 | 513425 | 0.64383 | 2560 | 239.436ms | 7932 |
| Glaze | 4(Loss) | true | 2580.76 | 2931.13 | 0.370558 | 0.0306422 | 302012 | 0.840617 | 2560 | 300.472ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5355.43 | 1412.5 | 0.452574 | 0.177305 | 1634.62 | 0.396048 | 40 | 164.619ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 4703.95 | 1608.12 | 0.131843 | 0.425697 | 1438.48 | 0.455237 | 320 | 171.446ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 4228.96 | 1788.75 | 0.263004 | 1.92308 | 1770.57 | 0.507312 | 80 | 186.102ms | 7932 |
| Glaze | 4(Loss) | true | 3004.78 | 2517.5 | 0.183925 | 0.199005 | 1715.19 | 0.717521 | 80 | 266.041ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 305.972 | 14350.1 | 0.305636 | 0.150578 | 4.92444e+06 | 7.14896 | 2560 | 1443.05ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 277.046 | 15848.3 | 0.259159 | 0.532767 | 8.24912e+06 | 7.89692 | 4890 | 1618.86ms | 4604 |
| simdjson (ondemand) | 3(Loss) | true | 182.309 | 24083.9 | 0.294943 | 0.348629 | 1.29172e+07 | 12.0105 | 2560 | 2437.75ms | 4604 |
| Glaze | 4(Loss) | true | 157.735 | 27836 | 0.273686 | 0.520153 | 1.4858e+07 | 13.8838 | 2560 | 2834.08ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 393.875 | 11147.5 | 0.192686 | 0.0821631 | 18455.1 | 5.55 | 40 | 1388.78ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 341.007 | 12875.7 | 0.385806 | 0.127887 | 6.31716e+06 | 6.41154 | 2560 | 1534.85ms | 4604 |
| simdjson (ondemand) | 3(Loss) | true | 216.817 | 20250.8 | 0.538452 | 0.101179 | 7.60951e+06 | 10.0962 | 640 | 2234.67ms | 4604 |
| Glaze | 4(Loss) | true | 177.571 | 24726.6 | 0.387197 | 0.15696 | 1.17328e+07 | 12.3322 | 1280 | 2711.15ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1362.43 | 3442.5 | 0.217865 | 0.577617 | 4500 | 1.58831 | 80 | 362.407ms | 4918 |
| Glaze | 2(Loss) | true | 509.953 | 8610.04 | 0.305908 | 1.06733 | 3.39236e+06 | 4.28087 | 4890 | 876.594ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1461.32 | 3209.55 | 0.40785 | 0.14525 | 837910 | 1.48605 | 4890 | 331.904ms | 4918 |
| Glaze | 2(Loss) | true | 548.094 | 8010.88 | 0.272727 | 1.08499 | 2.33413e+06 | 3.98468 | 4890 | 807.712ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1036.92 | 16780.3 | 0.324325 | 0.218575 | 7.58228e+06 | 2.1095 | 2560 | 1714.68ms | 18245 |
| Jsonifier | 2(Loss) | true | 888.538 | 19582.5 | 0.140312 | 0.149165 | 30198.7 | 2.46449 | 40 | 2030.66ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 682.245 | 25503.7 | 0.221009 | 0.261488 | 1.55359e+07 | 3.20912 | 4890 | 2561.76ms | 18245 |
| Glaze | 4(Loss) | true | 532.75 | 32660.3 | 0.257135 | 0.249874 | 1.80552e+07 | 4.11137 | 2560 | 3279.65ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1233.2 | 14109.4 | 0.264955 | 0.0980648 | 6.83398e+06 | 1.7728 | 4890 | 1675.94ms | 18245 |
| Jsonifier | 2(Loss) | true | 1016.28 | 17121.1 | 0.216315 | 0.397394 | 6.70725e+06 | 2.15213 | 4890 | 1947.43ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 800.678 | 21731.3 | 0.305441 | 0.234922 | 1.12789e+07 | 2.73383 | 2560 | 2398.45ms | 18245 |
| Glaze | 4(Loss) | true | 615.976 | 28247.5 | 0.0738979 | 0.0795897 | 17429.5 | 3.55491 | 40 | 3156.5ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4002.54 | 5931.19 | 0.270629 | 0.064824 | 1.25991e+06 | 0.544026 | 4890 | 606.64ms | 24893 |
| Glaze | 2(Loss) | true | 1698.77 | 13798.4 | 0.223939 | 0.442491 | 4.66901e+06 | 1.28691 | 4890 | 1393.77ms | 24579 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4205.63 | 5644.77 | 0.643343 | 2.41679 | 1.68806e+06 | 0.518111 | 1280 | 587.243ms | 24893 |
| Glaze | 2(Loss) | true | 1922.08 | 12195.3 | 0.755844 | 1.78189 | 5.43788e+06 | 1.13686 | 640 | 1232.96ms | 24579 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5676.89 | 773.438 | 0.160312 | 0.0201979 | 1967.85 | 0.369871 | 1280 | 82.39ms | 4604 |
| Glaze | 2(Loss) | true | 3874.16 | 1133.33 | 0.880661 | 0.293255 | 2988.51 | 0.548089 | 30 | 126.029ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 3166.62 | 1386.56 | 0.161554 | 0.248531 | 1605.7 | 0.676823 | 320 | 157.506ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 1389.47 | 3160 | 0.33613 | 0.105597 | 4512.82 | 1.55783 | 40 | 181.38ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6921.33 | 634.375 | 0.419194 | 0.694444 | 2262.93 | 0.297521 | 320 | 70.9335ms | 4604 |
| Glaze | 2(Loss) | true | 4343.21 | 1010.94 | 0.215636 | 0.622084 | 3041.37 | 0.476133 | 640 | 110.27ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 3374.23 | 1301.25 | 0.101906 | 0 | 562.696 | 0.63201 | 320 | 140.374ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 2739.92 | 1602.5 | 0.3524 | 0.0519751 | 1275.64 | 0.785632 | 40 | 174.571ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11837.5 | 1469.88 | 0.627021 | 0.141047 | 217455 | 0.181026 | 2560 | 155.158ms | 18245 |
| Glaze | 2(Loss) | true | 8064.79 | 2157.5 | 0.223401 | 0.576037 | 3716.98 | 0.268206 | 160 | 221.807ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 7268.84 | 2393.75 | 0.201389 | 0.0521921 | 1859.18 | 0.297895 | 80 | 253.47ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 5780.66 | 3010 | 0.460291 | 0 | 5758.62 | 0.374093 | 30 | 310.701ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13514.4 | 1287.5 | 0.215036 | 0.483092 | 1226.42 | 0.158159 | 160 | 142.341ms | 18245 |
| Glaze | 2(Loss) | true | 8645.86 | 2012.5 | 0.263142 | 0.206612 | 1121.79 | 0.247887 | 40 | 212.088ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 7489.15 | 2323.33 | 0.33805 | 0 | 1850.57 | 0.289935 | 30 | 243.489ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 5974.52 | 2912.33 | 0.486286 | 0.078161 | 980787 | 0.362732 | 4890 | 303.553ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 420.065 | 2767.5 | 0.374698 | 0.568862 | 4301.28 | 5.17166 | 40 | 299.407ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 380.378 | 3056.25 | 0.191671 | 0.534539 | 2745.25 | 5.73837 | 80 | 319.181ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 187.95 | 6185.31 | 1.13928 | 0.0960858 | 1.58903e+06 | 11.6064 | 320 | 631.775ms | 1219 |
| Glaze | 4(Loss) | true | 177.553 | 6547.5 | 0.256428 | 0.063678 | 11275.6 | 12.3068 | 40 | 690.784ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 527.822 | 2202.5 | 0.2564 | 1.08533 | 1275.64 | 4.10861 | 40 | 269.893ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 469.707 | 2475.01 | 0.473364 | 0.695471 | 671202 | 4.60624 | 4890 | 283.796ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 418.929 | 2775 | 0.309402 | 0.656325 | 2948.72 | 5.18782 | 40 | 338.678ms | 1219 |
| Glaze | 4(Loss) | true | 288.29 | 4032.5 | 0.185989 | 0.10322 | 2250 | 7.48831 | 40 | 454.521ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 915.088 | 1303.75 | 0.574938 | 1.31132 | 17979.6 | 2.34067 | 320 | 137.767ms | 1251 |
| Glaze | 2(Loss) | true | 531.66 | 2118.44 | 0.193835 | 0.572015 | 5395.67 | 4.06581 | 320 | 227.605ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 906.238 | 1316.48 | 0.567852 | 0.0384547 | 273281 | 2.32452 | 4890 | 134.24ms | 1251 |
| Glaze | 2(Loss) | true | 573.905 | 1962.5 | 0.471818 | 0.380711 | 3429.49 | 3.73124 | 40 | 208.421ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 643.913 | 3194.65 | 0.484648 | 0.821004 | 613676 | 3.37202 | 2560 | 325.565ms | 2157 |
| Jsonifier | 2(Loss) | true | 547.941 | 3754.19 | 0.376957 | 0.0263536 | 979321 | 3.96958 | 4890 | 379.824ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 333.76 | 6163.33 | 0.263617 | 0 | 7919.54 | 6.54832 | 30 | 645.913ms | 2157 |
| Glaze | 4(Loss) | true | 287.361 | 7158.51 | 0.277733 | 0.363849 | 1.93289e+06 | 7.58722 | 4890 | 739.842ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 823.929 | 2496.67 | 0.233891 | 0.266312 | 1022.99 | 2.63137 | 30 | 296.742ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 705.384 | 2916.25 | 0.154846 | 0.64711 | 1631.33 | 3.07029 | 80 | 341.736ms | 2157 |
| Jsonifier | 3(Loss) | true | 664.041 | 3097.81 | 0.472279 | 0.0831548 | 547959 | 3.2652 | 2560 | 347.219ms | 2157 |
| Glaze | 4(Loss) | true | 480.251 | 4283.33 | 0.226194 | 0.155885 | 2816.09 | 4.53272 | 30 | 484.448ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1552.5 | 1576.25 | 0.440633 | 0.0792393 | 3859.18 | 1.39124 | 80 | 158.75ms | 2566 |
| Glaze | 2(Loss) | true | 939.911 | 2543.71 | 0.467393 | 0.280236 | 361860 | 2.30164 | 2560 | 268.264ms | 2507 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1750.29 | 1398.12 | 0.293863 | 0.313901 | 2700.86 | 1.22551 | 160 | 145.276ms | 2566 |
| Glaze | 2(Loss) | true | 957.751 | 2496.33 | 1.11323 | 0.424288 | 988517 | 2.24327 | 1280 | 261.619ms | 2507 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1750.63 | 664.062 | 0.300955 | 0.0940291 | 2556.24 | 1.1922 | 640 | 71.7931ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1603.49 | 725 | 0.489191 | 0.172712 | 2012.58 | 1.30725 | 160 | 87.4926ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 837.859 | 1387.5 | 0.460728 | 0.301205 | 1634.62 | 2.55394 | 40 | 152.694ms | 1219 |
| Glaze | 4(Loss) | true | 826.659 | 1406.3 | 0.42103 | 0.290136 | 171431 | 2.59298 | 4890 | 146.961ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2064.42 | 563.125 | 0.248254 | 1.29286 | 2501.56 | 1.0021 | 1280 | 62.041ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1883.93 | 617.076 | 0.737859 | 0.484207 | 101375 | 1.10306 | 4890 | 66.1017ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 1703.63 | 682.383 | 1.13766 | 0.465839 | 154285 | 1.21292 | 2560 | 73.7814ms | 1219 |
| Glaze | 4(Loss) | true | 1429.71 | 813.125 | 0.329338 | 0.0768049 | 1147.41 | 1.42404 | 160 | 82.831ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2547.46 | 807.5 | 0.522308 | 1.12245 | 711.538 | 0.836625 | 40 | 90.5359ms | 2157 |
| Jsonifier | 2(Loss) | true | 2242.04 | 917.5 | 0.35573 | 0.407056 | 1704.4 | 0.942971 | 160 | 97.9699ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1427.75 | 1440.78 | 0.142572 | 0.699978 | 2700.48 | 1.50125 | 640 | 150.228ms | 2157 |
| Glaze | 4(Loss) | true | 1318.64 | 1560 | 0.754293 | 0.636943 | 5538.46 | 1.61215 | 40 | 162.155ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3152.61 | 652.5 | 0.903188 | 0 | 2778.48 | 0.663595 | 80 | 73.5126ms | 2157 |
| simdjson (ondemand) | 2(Loss) | true | 2718.6 | 756.667 | 1.21611 | 0 | 2540.23 | 0.765075 | 30 | 81.8785ms | 2157 |
| Jsonifier | 3(Loss) | true | 2488.4 | 826.667 | 1.15028 | 0.404858 | 2712.64 | 0.844104 | 30 | 93.6747ms | 2157 |
| Glaze | 4(Loss) | true | 2292.6 | 897.266 | 0.281986 | 0.604415 | 8194.24 | 0.904911 | 1280 | 92.3103ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 900.339 | 3654.38 | 0.321744 | 0.291595 | 22119.1 | 2.40902 | 160 | 378.891ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 793.052 | 4148.75 | 0.210473 | 0.300391 | 12199.7 | 2.74164 | 160 | 434.249ms | 3450 |
| Glaze | 3(Loss) | true | 696.529 | 4723.67 | 0.575078 | 0.336874 | 944545 | 3.12028 | 1280 | 491.007ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 568.789 | 5784.53 | 0.449014 | 0.0324035 | 1.72701e+06 | 3.82902 | 2560 | 593.366ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1148.5 | 2864.76 | 0.458118 | 0.771257 | 842250 | 1.87963 | 4890 | 376.248ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 976.313 | 3370 | 0.727547 | 0.297619 | 18034.5 | 2.21799 | 30 | 421.815ms | 3450 |
| Glaze | 3(Loss) | true | 914.931 | 3596.09 | 0.962361 | 0.281629 | 766511 | 2.36794 | 640 | 427.165ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 780.896 | 4213.33 | 0.295287 | 0.237906 | 4643.68 | 2.77275 | 30 | 515.443ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7001.29 | 469.939 | 0.465204 | 0.420947 | 23371 | 0.289915 | 4890 | 50.9427ms | 3450 |
| Glaze | 2(Loss) | true | 2782.76 | 1182.34 | 0.948517 | 0.864667 | 160986 | 0.763601 | 1280 | 124.343ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8514.81 | 386.406 | 0.394797 | 0.76244 | 1489.41 | 0.234138 | 640 | 42.2467ms | 3450 |
| Glaze | 2(Loss) | true | 3722.97 | 883.75 | 0.816258 | 0.702247 | 4162.97 | 0.562652 | 80 | 94.8124ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 971.893 | 4240 | 0.525553 | 0.235294 | 14896.6 | 2.23411 | 30 | 452.18ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 903.305 | 4561.94 | 0.312889 | 0.244405 | 996295 | 2.4074 | 4890 | 469.149ms | 4321 |
| Glaze | 3(Loss) | true | 779.168 | 5288.75 | 0.196111 | 0.308203 | 8606.01 | 2.79834 | 80 | 549.34ms | 4321 |
| simdjson (ondemand) | 4(Loss) | true | 705.218 | 5843.33 | 0.390794 | 0.848416 | 15643.7 | 3.08768 | 30 | 610.683ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1176.96 | 3501.25 | 0.362574 | 0.426591 | 25784.6 | 1.84528 | 160 | 430.949ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 1127.94 | 3653.4 | 0.62595 | 0.196049 | 1.33879e+06 | 1.92074 | 2560 | 468.927ms | 4321 |
| Glaze | 3(Loss) | true | 972.789 | 4236.09 | 0.698151 | 0.307089 | 1.11954e+06 | 2.23089 | 1280 | 493.755ms | 4321 |
| simdjson (ondemand) | 4(Loss) | true | 956.941 | 4306.25 | 0.150902 | 0.261932 | 3378.16 | 2.26554 | 80 | 514ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4880.3 | 909.453 | 0.956602 | 0.102978 | 193760 | 0.430231 | 2560 | 94.4691ms | 4654 |
| Glaze | 2(Loss) | true | 2763.21 | 1606.25 | 0.32045 | 0.329649 | 16956.2 | 0.776779 | 640 | 172.511ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6785.9 | 654.062 | 0.224788 | 0.455964 | 2766.91 | 0.307629 | 1280 | 72.3073ms | 4654 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3287.13 | 1350.23 | 2.25129 | 2.81167 | 2.36549e+06 | 0.649195 | 2560 | 151.966ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3349.85 | 982.188 | 0.271982 | 0.543826 | 2283.6 | 0.626165 | 320 | 105.129ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 3258.61 | 1009.69 | 0.196045 | 0.217122 | 1253.82 | 0.652853 | 320 | 107.981ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 2377.72 | 1383.75 | 0.434894 | 0.0904159 | 2897.15 | 0.890312 | 80 | 141.508ms | 3450 |
| Glaze | 4(Loss) | true | 1690.79 | 1945.94 | 0.157159 | 0.597738 | 2992.85 | 1.27457 | 320 | 214.057ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3981.68 | 826.328 | 0.953085 | 0.0662252 | 79392.3 | 0.52494 | 1280 | 98.8773ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 3796.36 | 866.667 | 1.01005 | 0.775194 | 2298.85 | 0.550551 | 30 | 109.924ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 2994.52 | 1098.73 | 0.993378 | 0.840863 | 582535 | 0.708667 | 4890 | 122.96ms | 3450 |
| Glaze | 4(Loss) | true | 1891.84 | 1739.14 | 1.01333 | 0.18384 | 397536 | 1.12974 | 1280 | 194.102ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3448.5 | 1194.96 | 0.927675 | 0.880491 | 314586 | 0.615924 | 2560 | 121.703ms | 4321 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3422.76 | 1203.95 | 0.728057 | 0.0975573 | 375712 | 0.622592 | 4890 | 124.437ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 2843.17 | 1449.38 | 0.293366 | 0.472103 | 2892.69 | 0.750246 | 160 | 150.167ms | 4321 |
| Glaze | 4(Loss) | true | 1826.41 | 2256.25 | 0.323585 | 1.04167 | 4264.24 | 1.18524 | 80 | 239.858ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 4204.93 | 980 | 0.45922 | 0.507614 | 1620.25 | 0.493792 | 80 | 116.617ms | 4321 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 4134.61 | 996.667 | 0.758094 | 0 | 1712.64 | 0.514001 | 30 | 145.142ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 3484.84 | 1182.5 | 0.516221 | 0.424628 | 2981.01 | 0.60707 | 80 | 132.449ms | 4321 |
| Glaze | 4(Loss) | true | 2113.24 | 1950 | 0.476142 | 0.847458 | 2586.21 | 1.01987 | 30 | 212.755ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1014.17 | 2716.67 | 0.613497 | 0.366748 | 8333.33 | 2.12664 | 30 | 289.66ms | 2889 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 809.599 | 3403.12 | 1.47176 | 0.479793 | 802749 | 2.68121 | 320 | 348.177ms | 2889 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 804.721 | 3423.75 | 0.23948 | 1.19048 | 5378.16 | 2.69591 | 80 | 349.649ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 778.158 | 3540.62 | 1.21637 | 0.552971 | 1.18705e+06 | 2.79125 | 640 | 359.412ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1459.93 | 1887.19 | 0.112242 | 0.181818 | 2871.58 | 1.47461 | 640 | 236.792ms | 2889 |
| Glaze | 2(Loss) | true | 1111.51 | 2478.75 | 0.180233 | 0.100756 | 3193.4 | 1.93961 | 160 | 282.359ms | 2889 |
| Jsonifier (two-stage) | 3(Loss) | true | 1056.97 | 2606.67 | 0.364796 | 0.128041 | 2712.64 | 2.03459 | 30 | 285.911ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 958.097 | 2875.66 | 0.639199 | 0.131937 | 864945 | 2.26241 | 2560 | 313.361ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4423.85 | 638.75 | 0.984401 | 0.195312 | 3162.97 | 0.464116 | 80 | 54.0615ms | 2963 |
| Glaze | 2(Loss) | true | 2194.75 | 1287.5 | 0.74558 | 0.706941 | 3685.9 | 0.970874 | 40 | 114.757ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7057.45 | 400.391 | 0.186187 | 0.293542 | 711.341 | 0.285581 | 1280 | 44.8724ms | 2963 |
| Glaze | 2(Loss) | true | 3179.45 | 888.75 | 0.663666 | 1.28205 | 2783.23 | 0.653358 | 80 | 103.557ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1058 | 3432.5 | 0.352011 | 0.0728863 | 5839.74 | 2.05123 | 40 | 361.745ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 1000.61 | 3629.38 | 0.137004 | 0.241671 | 7911.83 | 2.17016 | 320 | 382.155ms | 3808 |
| Jsonifier (two-stage) | 3(Loss) | true | 991.767 | 3661.74 | 0.421811 | 0.00906732 | 1.16659e+06 | 2.19015 | 4890 | 369.985ms | 3808 |
| Glaze | 4(Loss) | true | 931.754 | 3897.59 | 0.454369 | 0.266523 | 1.53362e+06 | 2.33281 | 4890 | 392.777ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1411.24 | 2573.33 | 0.369521 | 0.129366 | 2712.64 | 1.53489 | 30 | 297.298ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 1342.55 | 2705 | 0.134352 | 0.138825 | 2113.21 | 1.60829 | 160 | 311.624ms | 3808 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1239.45 | 2930 | 0.290431 | 0 | 2172.41 | 1.75361 | 30 | 322.558ms | 3808 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1238.39 | 2932.5 | 0.283406 | 0.428082 | 2762.82 | 1.74745 | 40 | 331.11ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3497.48 | 1172.5 | 0.625099 | 0.213675 | 4297.47 | 0.605494 | 80 | 113.178ms | 4300 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1570.44 | 2611.25 | 2.35105 | 3.28704 | 301517 | 1.38111 | 80 | 266.524ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4434.8 | 924.688 | 0.261085 | 0.0338066 | 1865.11 | 0.476725 | 320 | 98.7847ms | 4300 |
| Glaze | 2(Loss) | true | 2255.61 | 1818.05 | 0.8466 | 1.64672 | 606466 | 0.951308 | 2560 | 191.06ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3764.53 | 731.875 | 0.504944 | 0.255537 | 2185.14 | 0.557195 | 160 | 79.3582ms | 2889 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3724.77 | 739.688 | 0.370328 | 0.378788 | 2401.16 | 0.561615 | 320 | 79.3496ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 3210.1 | 858.281 | 0.64918 | 0.641261 | 19868.7 | 0.657137 | 640 | 88.9571ms | 2889 |
| Glaze | 4(Loss) | true | 1715.47 | 1606.07 | 0.612068 | 0.198578 | 472540 | 1.25251 | 4890 | 163.551ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4399.47 | 626.25 | 0.557185 | 0.988142 | 1948.11 | 0.479405 | 160 | 73.786ms | 2889 |
| Jsonifier | 2(Loss) | true | 4135.33 | 666.25 | 0.798508 | 0.566038 | 2264.24 | 0.486855 | 80 | 81.8694ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 3935.95 | 700 | 0 | 0 | 0 | 0.530305 | 40 | 88.3678ms | 2889 |
| Glaze | 4(Loss) | true | 1926.69 | 1430 | 0.360545 | 0.704225 | 2126.58 | 1.09932 | 80 | 163.871ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4158.31 | 873.333 | 1.08882 | 0.383142 | 2712.64 | 0.504062 | 30 | 101.001ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 3967.6 | 915.312 | 0.240574 | 0.102529 | 1551.63 | 0.533139 | 320 | 98.546ms | 3808 |
| Jsonifier (two-stage) | 3(Loss) | true | 2046.69 | 1774.38 | 0.357721 | 0.0352361 | 6446.15 | 1.04489 | 160 | 102.183ms | 3808 |
| Glaze | 4(Loss) | true | 2029.53 | 1789.38 | 0.133656 | 0.659264 | 1830.33 | 1.06243 | 320 | 187.732ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4850.21 | 748.75 | 0.751076 | 0.166667 | 2530.06 | 0.431933 | 80 | 83.9569ms | 3808 |
| Jsonifier | 2(Loss) | true | 4702.99 | 772.188 | 0.238315 | 0.842697 | 2167.35 | 0.442215 | 640 | 86.2847ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 4466.22 | 813.125 | 0.232511 | 0.231125 | 1143.81 | 0.470465 | 320 | 89.351ms | 3808 |
| Glaze | 4(Loss) | true | 2090.73 | 1736.99 | 0.543909 | 0.254865 | 436473 | 1.01818 | 4890 | 181.895ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 932.734 | 4659.3 | 0.389141 | 0.373799 | 1.60755e+06 | 2.33316 | 4890 | 472.39ms | 4557 |
| Glaze | 2(Loss) | true | 859.709 | 5055.08 | 0.450153 | 0.0309191 | 1.32561e+06 | 2.53001 | 2560 | 514.524ms | 4557 |
| Jsonifier (two-stage) | 3(Loss) | true | 829.437 | 5239.57 | 0.435416 | 0.313355 | 1.33242e+06 | 2.62777 | 2560 | 539.232ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 772.41 | 5626.41 | 0.690869 | 0.124813 | 967017 | 2.82249 | 640 | 580.877ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1214.35 | 3578.79 | 0.364841 | 0.835493 | 833661 | 1.78385 | 4890 | 436.327ms | 4557 |
| Glaze | 2(Loss) | true | 1151.05 | 3775.59 | 0.636964 | 0.630218 | 1.4806e+06 | 1.88334 | 2560 | 472.184ms | 4557 |
| Jsonifier (two-stage) | 3(Loss) | true | 1077.05 | 4035 | 0.0962861 | 0.738007 | 2415.09 | 2.01731 | 160 | 488.47ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 851.504 | 5103.78 | 0.35363 | 0.499683 | 1.59291e+06 | 2.55663 | 4890 | 592.308ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7102.3 | 636.875 | 0.632217 | 0.875486 | 2593.95 | 0.292499 | 160 | 71.1484ms | 4743 |
| Glaze | 2(Loss) | true | 2633.64 | 1717.5 | 0.50585 | 0.145349 | 3019.23 | 0.81478 | 40 | 166.264ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9954.94 | 454.375 | 0.651259 | 0.818554 | 2802.12 | 0.207435 | 320 | 54.1916ms | 4743 |
| Glaze | 2(Loss) | true | 3917.98 | 1154.49 | 0.786972 | 0.320405 | 211320 | 0.541173 | 2560 | 120.019ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 994.617 | 5093.33 | 0.229299 | 0.650195 | 4091.95 | 2.18761 | 30 | 526.102ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 935.246 | 5416.67 | 0.235582 | 0.793651 | 4885.06 | 2.33455 | 30 | 564.369ms | 5312 |
| Glaze | 3(Loss) | true | 900.341 | 5626.67 | 0.408073 | 0.416419 | 15816.1 | 2.41727 | 30 | 588.815ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 878.023 | 5769.69 | 0.43299 | 0.442168 | 1.59772e+06 | 2.48326 | 2560 | 584.501ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1321.54 | 3833.33 | 0.260369 | 0.086881 | 2988.51 | 1.64519 | 30 | 469.447ms | 5312 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1161.31 | 4362.23 | 0.450875 | 0.182169 | 1.89164e+06 | 1.87025 | 4890 | 536.431ms | 5312 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1155.78 | 4383.12 | 0.682505 | 0.145944 | 1.14549e+06 | 1.88191 | 1280 | 536.13ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 997.883 | 5076.67 | 0.204387 | 1.1039 | 3229.89 | 2.18572 | 30 | 598.684ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5635.57 | 992.5 | 0.348245 | 0.252525 | 955.696 | 0.376292 | 80 | 105.093ms | 5865 |
| Glaze | 2(Loss) | true | 2808.39 | 1991.64 | 0.416538 | 2.20412 | 336541 | 0.765745 | 4890 | 204.197ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7734.9 | 723.125 | 0.508842 | 0.430293 | 2166.27 | 0.271454 | 160 | 77.7212ms | 5865 |
| Glaze | 2(Loss) | true | 3586.89 | 1559.38 | 0.391041 | 1.22724 | 5949.29 | 0.594853 | 160 | 165.632ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 4421.9 | 982.812 | 0.261735 | 0.350989 | 2117.46 | 0.480442 | 320 | 105.424ms | 4557 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 4407.88 | 985.938 | 0.266872 | 0.0949968 | 2215.42 | 0.481829 | 320 | 106.487ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 3904.23 | 1113.12 | 0.429855 | 0.391499 | 3663.13 | 0.547024 | 160 | 119.16ms | 4557 |
| Glaze | 4(Loss) | true | 2981.65 | 1457.55 | 0.623247 | 1.16633 | 403528 | 0.718601 | 4890 | 152.046ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 5143.07 | 845 | 0.662395 | 0.588235 | 2506.33 | 0.407845 | 80 | 95.6772ms | 4557 |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 5090.36 | 853.75 | 0.463144 | 2.70677 | 2501.57 | 0.407623 | 160 | 97.5006ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 4321.58 | 1005.62 | 0.332798 | 0.309789 | 1792.06 | 0.490846 | 160 | 113.231ms | 4557 |
| Glaze | 4(Loss) | true | 3274.71 | 1327.11 | 0.985777 | 0.621964 | 219069 | 0.646741 | 1280 | 139.825ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4642.31 | 1091.25 | 0.494286 | 0.569476 | 2327.53 | 0.464237 | 80 | 124.147ms | 5312 |
| Jsonifier | 2(Loss) | true | 4305.31 | 1176.67 | 0.881819 | 0.282486 | 3229.89 | 0.496775 | 30 | 119.328ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 4073.1 | 1243.75 | 0.569315 | 0.100402 | 4011.08 | 0.524365 | 80 | 142.815ms | 5312 |
| Glaze | 4(Loss) | true | 2997.58 | 1690 | 0.714917 | 0 | 4379.31 | 0.720771 | 30 | 176.545ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5287.32 | 958.125 | 0.408355 | 0.195312 | 2449.29 | 0.394159 | 160 | 108.152ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 5169.3 | 980 | 0.75794 | 0.675676 | 1655.17 | 0.405735 | 30 | 111.593ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 4765.12 | 1063.12 | 0.260823 | 0 | 2460.42 | 0.44523 | 320 | 120.248ms | 5312 |
| Glaze | 4(Loss) | true | 3289.56 | 1540 | 0.590726 | 0.215983 | 2482.76 | 0.644553 | 30 | 173.621ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9827.82 | 45307.7 | 1.52052 | 0.179305 | 1.21499e+09 | 0.22292 | 2560 | 4572.01ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 9057.23 | 49162.5 | 0.965667 | 0.897808 | 1.10213e+09 | 0.241866 | 4890 | 4969.35ms | 466906 |
| Glaze | 3(Loss) | true | 981.561 | 453641 | 0.530081 | 0.067567 | 3.70075e+09 | 2.23412 | 640 | 5800.38ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13420.2 | 33179.5 | 0.215059 | 0.309173 | 1.30345e+07 | 0.163029 | 2560 | 3350.05ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 11819.1 | 37674.2 | 0.447007 | 1.79728 | 1.81508e+07 | 0.185266 | 640 | 3845.21ms | 466906 |
| Glaze | 3(Loss) | true | 1026.45 | 433804 | 0.394634 | 0.134385 | 2.34459e+08 | 2.13637 | 80 | 5527.88ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 1441.11 | 462840 | 0.709054 | 1.27446 | 6.89287e+09 | 1.52169 | 640 | 5903.46ms | 699405 |
| Jsonifier | 2(Loss) | true | 1408.22 | 473652 | 0.781627 | 0.204328 | 5.48251e+08 | 1.55622 | 40 | 6068.03ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 698.511 | 1.04759e+06 | 1.09559 | 0.22216 | 4.21526e+10 | 3.13804 | 320 | 6666.19ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2464.83 | 270609 | 0.538703 | 0.0518815 | 1.36008e+09 | 0.889617 | 640 | 6760.29ms | 699405 |
| Glaze | 2(Loss) | true | 1525.15 | 437337 | 0.170148 | 0.157453 | 3.54375e+08 | 1.43784 | 640 | 5583.17ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 563.908 | 1.29764e+06 | 1.69202 | 0.0239915 | 3.85667e+10 | 3.88734 | 80 | 8232.3ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3297.98 | 182615 | 0.192756 | 0.669803 | 7.92987e+07 | 0.664784 | 640 | 9545.47ms | 631514 |
| Glaze | 2(Loss) | true | 1307.82 | 460504 | 0.268491 | 0.425386 | 2.44595e+08 | 1.67682 | 160 | 5912.33ms | 631514 |
