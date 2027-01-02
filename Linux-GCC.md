# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the GCC 16.2.0 compiler).  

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

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 1780.35 | 255901 | 0.102963 | 1.23788 | 1.11076e+07 | 1.39045 | 160 | 6698.47ms | 477723 |
| Jsonifier | 2(Loss) | true | 1620.84 | 281084 | 0.825166 | 0.99287 | 2.15186e+08 | 1.52728 | 40 | 7285.7ms | 477723 |
| simdjson (reflection) | 3(Loss) | true | 1011.76 | 450299 | 0.224568 | 0.277572 | 4.09032e+07 | 2.44688 | 40 | 6025.34ms | 477723 |
| simdjson (ondemand) | 4(Loss) | true | 521.84 | 873049 | 0.223332 | 0.302349 | 6.08273e+08 | 4.74421 | 160 | 5530.67ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1973.2 | 230890 | 0.0419146 | 0.327621 | 1.19881e+07 | 1.25453 | 1280 | 6045.6ms | 477723 |
| simdjson (reflection) | 2(Loss) | true | 277.687 | 1.64067e+06 | 0.0972127 | 0.107387 | 1.01753e+08 | 8.91559 | 40 | 5116.59ms | 477723 |
| Glaze | 3(Loss) | true | 24.6159 | 1.85081e+07 | 0.476425 | 0.295169 | 2.33256e+11 | 100.577 | 30 | 5587.38ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2314.05 | 196881 | 0.307524 | 0.542346 | 1.09974e+07 | 1.0697 | 30 | 5322.82ms | 477723 |
| simdjson (reflection) | 2(Loss) | true | 1607.19 | 283472 | 0.0375459 | 0.808448 | 1.44996e+07 | 1.5403 | 1280 | 9589.44ms | 477723 |
| Glaze | 3(Loss) | true | 953.356 | 477882 | 0.0408032 | 0.00775028 | 2.43338e+07 | 2.5966 | 640 | 7405.39ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 816.314 | 1.66722e+06 | 0.340057 | 0.154302 | 9.643e+08 | 3.03285 | 30 | 5224.9ms | 1427089 |
| Glaze | 2(Loss) | true | 741.765 | 1.83478e+06 | 0.032965 | 0.25199 | 1.46331e+07 | 3.33766 | 40 | 5867.96ms | 1427089 |
| simdjson (ondemand) | 3(Loss) | true | 450.247 | 3.02273e+06 | 0.0679932 | 0.0432787 | 1.26722e+08 | 5.49874 | 30 | 9465.05ms | 1427089 |
| simdjson (reflection) | 4(Loss) | true | 435.505 | 3.12506e+06 | 0.204168 | 0.806246 | 3.25674e+09 | 5.68484 | 80 | 10003.3ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 463.619 | 2.77875e+06 | 0.354815 | 0.158125 | 7.77663e+09 | 5.34011 | 80 | 8671.36ms | 1350860 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 359.462 | 3.58391e+06 | 0.091096 | 2.54424 | 3.19767e+08 | 6.88745 | 30 | 5266.84ms | 1350860 |
| Glaze | 3(Loss) | true | 66.106 | 1.9487e+07 | 0.347719 | 0.917963 | 1.37742e+11 | 37.4512 | 30 | 5881.32ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 903.277 | 1.42623e+06 | 0.124081 | 1.13471 | 1.25271e+08 | 2.74085 | 40 | 9112.72ms | 1350860 |
| Glaze | 2(Loss) | true | 820.364 | 1.57029e+06 | 0.121963 | 0.354837 | 5.86857e+08 | 3.01784 | 160 | 5117.27ms | 1350784 |
| simdjson (reflection) | 3(Loss) | true | 665.053 | 1.93711e+06 | 0.183275 | 0.0737518 | 3.78125e+08 | 3.72262 | 30 | 6325.71ms | 1350860 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 772.198 | 619542 | 0.0762092 | 0.0853491 | 1.78339e+07 | 3.20603 | 80 | 8265.48ms | 501648 |
| simdjson (reflection) | 2(Loss) | true | 556.071 | 860337 | 0.148653 | 0.464398 | 1.30851e+08 | 4.45218 | 80 | 5541.41ms | 501648 |
| Glaze | 3(Loss) | true | 530.89 | 901145 | 0.0504307 | 0.193777 | 6.19586e+06 | 4.66337 | 30 | 5790.19ms | 501648 |
| simdjson (ondemand) | 4(Loss) | true | 263.418 | 1.81616e+06 | 0.0629962 | 0.19262 | 1.04719e+08 | 9.39864 | 80 | 5737.44ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1146.77 | 417179 | 0.232042 | 0.178306 | 3.74832e+07 | 2.15873 | 40 | 5516.87ms | 501648 |
| simdjson (reflection) | 2(Loss) | true | 269.114 | 1.77772e+06 | 0.154853 | 1.47391 | 3.03128e+08 | 9.19969 | 40 | 5587.57ms | 501648 |
| Glaze | 3(Loss) | true | 28.8493 | 1.6583e+07 | 0.656136 | 1.37509 | 3.5517e+11 | 85.8179 | 30 | 5141.84ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1314.54 | 363936 | 0.1504 | 0.124408 | 4.79366e+07 | 1.88326 | 160 | 5001.6ms | 501648 |
| simdjson (reflection) | 2(Loss) | true | 1099.2 | 435235 | 0.107278 | 0.177078 | 1.74406e+07 | 2.25218 | 80 | 6773.99ms | 501648 |
| Glaze | 3(Loss) | true | 794.199 | 602379 | 0.0620503 | 0.133876 | 2.23536e+07 | 3.11709 | 160 | 9179.04ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1844.79 | 3.16744e+06 | 0.202113 | 0.120316 | 1.63933e+09 | 1.342 | 40 | 9845.8ms | 6127099 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 1364.25 | 4.28314e+06 | 0.243211 | 3.87559 | 3.25545e+09 | 1.81471 | 30 | 6504.95ms | 6127099 |
| Glaze | 3(Loss) | true | 1315.05 | 4.44337e+06 | 0.0829052 | 0.367163 | 4.07107e+08 | 1.88259 | 30 | 6707.76ms | 6127099 |
| simdjson (ondemand) | 4(Loss) | true | 1130.1 | 5.17057e+06 | 0.100276 | 0.015748 | 1.0753e+09 | 2.19077 | 40 | 7836.48ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3718.42 | 1.57143e+06 | 0.120159 | 0.380587 | 1.42614e+08 | 0.665803 | 40 | 5004.45ms | 6127099 |
| Glaze | 2(Loss) | true | 2045.21 | 2.85704e+06 | 0.0835052 | 0.156393 | 1.70758e+08 | 1.21052 | 30 | 9193.51ms | 6127099 |
| simdjson (reflection) | 3(Loss) | true | 1853.22 | 3.15302e+06 | 0.0750117 | 0.185085 | 1.67816e+08 | 1.33592 | 30 | 10018.5ms | 6127099 |
| simdjson (ondemand) | 4(Loss) | true | 1425.03 | 4.10044e+06 | 0.598781 | 0.358637 | 1.80849e+10 | 1.73735 | 30 | 6074.29ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1661.11 | 3.51768e+06 | 0.465882 | 5.29798 | 2.14859e+10 | 1.49039 | 80 | 5570.46ms | 6127099 |
| Glaze | 2(Loss) | true | 1523.48 | 3.83547e+06 | 0.195783 | 2.38631 | 2.25552e+09 | 1.62505 | 40 | 5913.68ms | 6127095 |
| simdjson (reflection) | 3(Loss) | true | 1205.23 | 4.84827e+06 | 0.585366 | 0.349267 | 3.22172e+10 | 2.05414 | 40 | 7404.03ms | 6127099 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4556.3 | 1.28246e+06 | 0.197356 | 0.139352 | 2.04991e+09 | 0.543341 | 320 | 8885.31ms | 6127099 |
| simdjson (reflection) | 2(Loss) | true | 3263.64 | 1.79041e+06 | 0.53491 | 1.08863 | 7.33765e+09 | 0.758544 | 80 | 6311.04ms | 6127099 |
| Glaze | 3(Loss) | true | 3205.12 | 1.8231e+06 | 0.395933 | 0.43777 | 4.16827e+09 | 0.772419 | 80 | 6096.98ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 752.906 | 635828 | 0.0621023 | 0.121747 | 2.49467e+07 | 3.28814 | 160 | 8113.19ms | 501973 |
| Glaze | 2(Loss) | true | 611.465 | 782904 | 0.0681033 | 0.14595 | 1.13714e+07 | 4.04877 | 40 | 9953.83ms | 501973 |
| simdjson (reflection) | 3(Loss) | true | 600.173 | 797634 | 0.0483141 | 0.591195 | 4.75232e+07 | 4.12492 | 320 | 5120.06ms | 501973 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 260.068 | 1.84075e+06 | 0.466563 | 2.79874 | 2.95032e+09 | 9.5197 | 40 | 5660.2ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1165.44 | 410762 | 0.167275 | 0.184324 | 1.41634e+07 | 2.12417 | 30 | 5144.42ms | 501973 |
| simdjson (reflection) | 2(Loss) | true | 255.886 | 1.87083e+06 | 0.152716 | 0.182987 | 3.2651e+08 | 9.67514 | 40 | 5764.13ms | 501973 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 230.083 | 2.08064e+06 | 0.291894 | 2.92093 | 1.47538e+09 | 10.7602 | 40 | 6441.73ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1535.3 | 311809 | 0.192836 | 0.584034 | 1.08461e+07 | 1.61246 | 30 | 8649.89ms | 501973 |
| simdjson (reflection) | 2(Loss) | true | 1109.03 | 431656 | 0.101533 | 0.121673 | 1.53667e+07 | 2.23212 | 80 | 6481.96ms | 501973 |
| Glaze | 3(Loss) | true | 828.646 | 577712 | 0.041892 | 0.145073 | 3.74856e+07 | 2.98747 | 640 | 8624.13ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1670.47 | 54037.4 | 0.0639505 | 0.184163 | 3.05715e+06 | 1.4814 | 2560 | 5422.43ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1575.83 | 57283.1 | 0.0749724 | 0.0884459 | 2.36083e+06 | 1.5704 | 1280 | 5604.1ms | 94653 |
| Glaze | 3(Loss) | true | 1539.34 | 58640.7 | 0.133346 | 0.620889 | 1.95663e+06 | 1.60766 | 320 | 5978.86ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1361.75 | 66288.2 | 0.0648511 | 0.12258 | 2.36547e+06 | 1.81736 | 1280 | 6655.03ms | 94653 |
| simdjson (reflection) | 5(Loss) | true | 1118.31 | 80718.2 | 0.048753 | 0.0639285 | 7.57277e+06 | 2.21315 | 4890 | 8049.49ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2534.49 | 35615.9 | 0.126019 | 0.0938962 | 1.28927e+06 | 0.976151 | 640 | 4902.22ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 2330.53 | 38732.8 | 0.0590759 | 0.121605 | 1.34035e+06 | 1.06162 | 2560 | 5196.42ms | 94653 |
| Glaze | 3(Loss) | true | 2087.33 | 43245.8 | 0.108886 | 0.112687 | 5.67633e+06 | 1.18541 | 2560 | 5577.09ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1900.75 | 47490.9 | 0.0937308 | 0.133902 | 2.53627e+06 | 1.30184 | 1280 | 5966.75ms | 94653 |
| simdjson (reflection) | 5(Loss) | true | 1411.41 | 63956 | 0.0676525 | 0.119133 | 2.3963e+06 | 1.75343 | 1280 | 7598.73ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 26467.7 | 3410.5 | 0.053878 | 0.068463 | 101.293 | 0.0928606 | 30 | 343.801ms | 94653 |
| simdjson (reflection) | 2(Loss) | true | 17420.3 | 5181.77 | 0.0401103 | 0.000482458 | 172.794 | 0.141291 | 40 | 524.646ms | 94653 |
| Glaze | 3(Loss) | true | 6152.7 | 14671.3 | 0.168441 | 0.0774644 | 390855 | 0.401692 | 640 | 1471.65ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 27148.3 | 3325 | 0.0373037 | 0.180126 | 61.5385 | 0.0904538 | 40 | 340.524ms | 94653 |
| simdjson (reflection) | 2(Loss) | true | 16456.8 | 5485.15 | 0.0921571 | 0.211488 | 2044.21 | 0.149785 | 80 | 556.274ms | 94653 |
| Glaze | 3(Loss) | true | 6334.13 | 14251.1 | 0.112565 | 0.129985 | 658783 | 0.3901 | 2560 | 1411.21ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2004.22 | 59287.3 | 0.401022 | 0.140806 | 9.04442e+06 | 1.23476 | 160 | 5805.72ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1808.49 | 65704.1 | 0.118899 | 0.563486 | 3.90589e+06 | 1.36846 | 640 | 6666.44ms | 124597 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1801.69 | 65951.8 | 0.160803 | 0.0409415 | 7.19818e+06 | 1.37361 | 640 | 6606.53ms | 124597 |
| Glaze | 4(Loss) | true | 1666.17 | 71316.1 | 0.148645 | 0.0491628 | 1.79802e+06 | 1.48536 | 160 | 7175.36ms | 124597 |
| simdjson (reflection) | 5(Loss) | true | 1449.35 | 81985.2 | 0.0683092 | 0.0879253 | 4.01457e+06 | 1.7077 | 1280 | 8315.06ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2888.94 | 41131 | 0.0919756 | 0.00169241 | 1.83187e+06 | 0.856476 | 1280 | 5508.14ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2409.3 | 49319.2 | 0.0524443 | 0.243369 | 3.27143e+06 | 1.02707 | 4890 | 6038.64ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 2383.49 | 49853.3 | 0.171852 | 0.127474 | 4.69761e+06 | 1.0382 | 640 | 6573.25ms | 124597 |
| Glaze | 4(Loss) | true | 2254.25 | 52711.5 | 0.132761 | 0.278941 | 3.13424e+06 | 1.09776 | 640 | 6611.54ms | 124597 |
| simdjson (reflection) | 5(Loss) | true | 1810.09 | 65646 | 0.0358201 | 0.0632324 | 2.70382e+06 | 1.36726 | 4890 | 7731.84ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 24284.4 | 5342.32 | 0.0356381 | 0.0562796 | 144.994 | 0.101439 | 40 | 587.049ms | 136037 |
| Glaze | 2(Loss) | true | 6228.46 | 20835.4 | 0.021611 | 0.160048 | 608.24 | 0.397023 | 30 | 2107.72ms | 136076 |
| simdjson (reflection) | 3(Loss) | true | 583.55 | 222320 | 0.52034 | 0.302595 | 4.0147e+07 | 4.24183 | 30 | 5495.68ms | 136037 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 24793.5 | 5232.62 | 0.0255527 | 0.305317 | 143.022 | 0.0993363 | 80 | 525.134ms | 136037 |
| Glaze | 2(Loss) | true | 6767.43 | 19176 | 0.147109 | 0.00465241 | 509298 | 0.36536 | 640 | 1972.75ms | 136076 |
| simdjson (reflection) | 3(Loss) | true | 615.401 | 210814 | 0.0633962 | 0.599671 | 1.14316e+07 | 4.02251 | 640 | 5388.14ms | 136037 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2737.16 | 32978.8 | 0.0615365 | 0.175351 | 2.01393e+06 | 0.903796 | 4890 | 3307.76ms | 94653 |
| Jsonifier | 2(Loss) | true | 2622.41 | 34421.8 | 0.36135 | 0.340697 | 1.23769e+06 | 0.94343 | 80 | 3502.08ms | 94653 |
| simdjson (reflection) | 3(Loss) | true | 2422.29 | 37265.7 | 0.230498 | 0.0867669 | 1.18052e+06 | 1.0214 | 160 | 3775.54ms | 94653 |
| Glaze | 4(Loss) | true | 2322.33 | 38869.6 | 0.111976 | 0.10591 | 1.2124e+06 | 1.06539 | 640 | 3945.44ms | 94653 |
| simdjson (ondemand) | 5(Loss) | true | 2085.64 | 43280.8 | 0.0497601 | 0.134185 | 2.2681e+06 | 1.18638 | 4890 | 4347.76ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3386.95 | 26651.8 | 0.0677633 | 0.0927026 | 1.59496e+06 | 0.730265 | 4890 | 3154.23ms | 94653 |
| Jsonifier | 2(Loss) | true | 3199.94 | 28209.3 | 0.0757939 | 0.0351904 | 1.17029e+06 | 0.772967 | 2560 | 3265.89ms | 94653 |
| simdjson (reflection) | 3(Loss) | true | 2870.68 | 31444.9 | 0.0625813 | 0.0177052 | 991356 | 0.861748 | 2560 | 3611.73ms | 94653 |
| Glaze | 4(Loss) | true | 2781.44 | 32453.8 | 0.0754298 | 0.0692048 | 2.93039e+06 | 0.889421 | 4890 | 3736.64ms | 94653 |
| simdjson (ondemand) | 5(Loss) | true | 2641.43 | 34173.9 | 0.155537 | 0.0949541 | 904082 | 0.936607 | 320 | 4007.83ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 3045.54 | 39016 | 0.0614136 | 0.025605 | 1.46979e+06 | 0.812408 | 2560 | 3954.98ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 2905.61 | 40895.1 | 0.0626201 | 0.0830057 | 1.67884e+06 | 0.851536 | 2560 | 4101.31ms | 124597 |
| Jsonifier | 3(Loss) | true | 2866.98 | 41446 | 0.0672406 | 0.0114377 | 1.98824e+06 | 0.863033 | 2560 | 4162.18ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 2644.74 | 44928.9 | 0.0639466 | 0.159105 | 2.11313e+06 | 0.93561 | 2560 | 4573.6ms | 124597 |
| Glaze | 5(Loss) | true | 2497.73 | 47573.1 | 0.0422991 | 0.222672 | 1.98014e+06 | 0.990693 | 4890 | 4817.95ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 3579.88 | 33192.4 | 0.1623 | 0.219972 | 928680 | 0.691064 | 320 | 3799.46ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 3431.87 | 34623.9 | 0.0769228 | 0.337511 | 907973 | 0.720889 | 1280 | 3919.35ms | 124597 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 3427.68 | 34666.3 | 0.0719971 | 0.0716356 | 1.59472e+06 | 0.72177 | 2560 | 3910.93ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 3313.19 | 35864.2 | 0.118087 | 0.00599519 | 1.14792e+06 | 0.746731 | 640 | 4120.53ms | 124597 |
| Glaze | 5(Loss) | true | 2886.18 | 41170.3 | 0.15098 | 0.251777 | 2.47278e+06 | 0.857292 | 640 | 4572.08ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1010.54 | 2.12436e+06 | 0.0933692 | 0.131294 | 1.18028e+08 | 2.44994 | 30 | 6624.21ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 968.729 | 2.21604e+06 | 0.0536915 | 0.0718674 | 5.66277e+07 | 2.55571 | 40 | 6959.57ms | 2251027 |
| Glaze | 3(Loss) | true | 801.435 | 2.67863e+06 | 0.0558932 | 0.065017 | 6.72458e+07 | 3.08922 | 30 | 8479.63ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 797.492 | 2.69187e+06 | 0.0639411 | 0.0491749 | 2.37006e+08 | 3.10447 | 80 | 8374.51ms | 2251027 |
| simdjson (reflection) | 5(Loss) | true | 792.558 | 2.70863e+06 | 0.0995733 | 0.268772 | 2.90968e+08 | 3.1238 | 40 | 8505.02ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1214.61 | 1.76744e+06 | 0.094632 | 0.226857 | 2.23799e+08 | 2.03834 | 80 | 6687.47ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 1138.55 | 1.88551e+06 | 0.0406082 | 0.0347113 | 4.69003e+07 | 2.1745 | 80 | 6993.59ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 983.514 | 2.18273e+06 | 0.0545914 | 0.13798 | 5.67948e+07 | 2.51728 | 40 | 7994.6ms | 2251027 |
| Glaze | 4(Loss) | true | 932.016 | 2.30334e+06 | 0.0719551 | 0.0129225 | 2.19749e+08 | 2.65637 | 80 | 8336.8ms | 2251027 |
| simdjson (reflection) | 5(Loss) | true | 926.817 | 2.31626e+06 | 0.0459642 | 0.000950518 | 4.53393e+07 | 2.67127 | 40 | 8273.46ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1648.68 | 1.20914e+06 | 0.0304882 | 0.0167362 | 2.1744e+07 | 1.50167 | 160 | 7738.49ms | 2090326 |
| Glaze | 2(Loss) | true | 1403.61 | 1.42019e+06 | 0.0896864 | 0.191763 | 4.8671e+07 | 1.76385 | 30 | 9134.7ms | 2090234 |
| simdjson (reflection) | 3(Loss) | true | 1274.98 | 1.56355e+06 | 0.0247 | 0.0387824 | 4.77273e+07 | 1.94181 | 320 | 9890.63ms | 2090326 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1649.76 | 1.20835e+06 | 0.02869 | 0.107558 | 3.8459e+07 | 1.50067 | 320 | 7639.04ms | 2090326 |
| Glaze | 2(Loss) | true | 1423.17 | 1.40068e+06 | 0.0503007 | 0.00788668 | 1.98556e+07 | 1.73961 | 40 | 8970.57ms | 2090234 |
| simdjson (reflection) | 3(Loss) | true | 1273.35 | 1.56555e+06 | 0.0778048 | 1.10629 | 4.74783e+08 | 1.94429 | 320 | 9939.07ms | 2090326 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2074.65 | 2.46996e+06 | 0.0921833 | 0.238284 | 1.55527e+08 | 1.19335 | 30 | 7667.59ms | 5373214 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2069.44 | 2.47617e+06 | 0.157875 | 0.163528 | 2.44516e+09 | 1.19636 | 160 | 7760ms | 5373214 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1791.4 | 2.86051e+06 | 0.11587 | 0.11649 | 4.39429e+08 | 1.38204 | 40 | 9079.68ms | 5373214 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 1788.62 | 2.86495e+06 | 0.0466604 | 0.0691645 | 5.36107e+07 | 1.3842 | 30 | 8967.7ms | 5373214 |
| Glaze | 5(Loss) | true | 1597.11 | 3.20848e+06 | 0.0568299 | 0.152838 | 1.32988e+08 | 1.55017 | 40 | 10023.4ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2459.83 | 2.08319e+06 | 0.032953 | 0.0182847 | 3.76997e+07 | 1.00648 | 80 | 7652.48ms | 5373214 |
| Jsonifier | 2(Loss) | true | 2453.89 | 2.08823e+06 | 0.0372882 | 0.0580775 | 4.85053e+07 | 1.00892 | 80 | 7690.58ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 2148.32 | 2.38526e+06 | 0.69455 | 0.694769 | 8.23377e+09 | 1.15243 | 30 | 8617.22ms | 5373214 |
| simdjson (reflection) | 4(Loss) | true | 2062.61 | 2.48437e+06 | 0.0264562 | 0.29869 | 1.72802e+07 | 1.20032 | 40 | 8827.54ms | 5373214 |
| Glaze | 5(Loss) | true | 1792.95 | 2.85803e+06 | 0.608186 | 0.188236 | 2.41711e+10 | 1.38084 | 80 | 10272.4ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4570.17 | 1.39018e+06 | 0.186301 | 0.847214 | 2.01231e+08 | 0.541717 | 30 | 8731.22ms | 6661989 |
| Glaze | 2(Loss) | true | 3326.94 | 1.90965e+06 | 0.0384767 | 0.091104 | 8.63818e+07 | 0.744157 | 160 | 6055.3ms | 6661897 |
| simdjson (reflection) | 3(Loss) | true | 449.291 | 1.41409e+07 | 0.360257 | 0.502168 | 7.78571e+10 | 5.51028 | 30 | 9845.12ms | 6661989 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4736.27 | 1.34143e+06 | 0.0469611 | 0.0357088 | 3.1747e+07 | 0.52272 | 80 | 8469.38ms | 6661989 |
| Glaze | 2(Loss) | true | 3578.67 | 1.77532e+06 | 0.0321386 | 0.092671 | 1.30217e+07 | 0.691812 | 40 | 5570.25ms | 6661897 |
| simdjson (reflection) | 3(Loss) | true | 452.031 | 1.40552e+07 | 0.271843 | 0.889316 | 5.83942e+10 | 5.47692 | 40 | 9847.98ms | 6661989 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 53520.4 | 40110.8 | 0.0587525 | 0.293401 | 2.71572e+06 | 0.0462258 | 4890 | 4086.61ms | 2251027 |
| Glaze | 2(Loss) | true | 21890.5 | 98067.4 | 0.0664031 | 0.269672 | 5.42795e+06 | 0.113069 | 1280 | 5031.6ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 14875 | 144319 | 0.0800619 | 0.120141 | 8.54437e+06 | 0.166407 | 640 | 7461.55ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 9579.27 | 224103 | 0.157732 | 0.121794 | 9.99596e+06 | 0.258426 | 80 | 5799.25ms | 2251027 |
| simdjson (reflection) | 5(Loss) | true | 9505.69 | 225838 | 0.124513 | 0.00756268 | 2.53032e+07 | 0.260417 | 320 | 5904.45ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 53761.1 | 39931.2 | 0.0739148 | 0.433742 | 2.23012e+06 | 0.0460205 | 2560 | 4083.14ms | 2251027 |
| Glaze | 2(Loss) | true | 21833.7 | 98322.4 | 0.10585 | 0.0203109 | 2.77284e+07 | 0.113359 | 2560 | 5026.28ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 14870.9 | 144359 | 0.124416 | 0.0573143 | 1.03226e+07 | 0.16645 | 320 | 7422.55ms | 2251027 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 9556.66 | 224634 | 0.07973 | 0.191549 | 2.05292e+07 | 0.259017 | 640 | 5733.47ms | 2251027 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 9548.68 | 224821 | 0.137315 | 0.0338028 | 6.09948e+07 | 0.259242 | 640 | 5895.53ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 54608.4 | 93837.2 | 0.0476899 | 0.0292979 | 5.12675e+06 | 0.0453249 | 2560 | 9458.59ms | 5373214 |
| Glaze | 2(Loss) | true | 21964.7 | 233297 | 0.0442019 | 0.018395 | 1.36117e+07 | 0.112705 | 1280 | 5985.11ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 19463.4 | 263279 | 0.106817 | 0.0316447 | 1.2654e+07 | 0.127185 | 160 | 6731.92ms | 5373214 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 13385 | 382838 | 0.0579123 | 0.0666325 | 3.14595e+07 | 0.184954 | 640 | 9868.04ms | 5373214 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 13374.4 | 383142 | 0.0852017 | 0.38377 | 1.70505e+07 | 0.185099 | 160 | 9856.89ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 54690.3 | 93696.7 | 0.0810505 | 0.146156 | 3.69096e+06 | 0.0452566 | 640 | 9519.08ms | 5373214 |
| Glaze | 2(Loss) | true | 21975.1 | 233186 | 0.14917 | 0.0114246 | 9.67955e+06 | 0.112652 | 80 | 6067.7ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 19467.4 | 263224 | 0.100196 | 0.0394662 | 1.11294e+07 | 0.127162 | 160 | 6732.26ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 13379.2 | 383005 | 0.0502254 | 1.63581 | 2.36829e+07 | 0.185034 | 640 | 5039.89ms | 5373214 |
| simdjson (reflection) | 5(Loss) | true | 13335.9 | 384247 | 0.120374 | 0.1905 | 3.42299e+07 | 0.185633 | 160 | 9959.21ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2429.49 | 196388 | 0.0680453 | 0.0804088 | 1.14289e+07 | 1.01887 | 640 | 5039.48ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 2119.09 | 225155 | 0.0753687 | 0.381911 | 1.84299e+07 | 1.16813 | 640 | 5775.69ms | 500299 |
| simdjson (reflection) | 3(Loss) | true | 1745.99 | 273267 | 0.118857 | 0.0112551 | 3.3758e+07 | 1.41777 | 320 | 7105.37ms | 500299 |
| Glaze | 4(Loss) | true | 1675.09 | 284833 | 0.0680415 | 0.191727 | 2.40385e+07 | 1.47785 | 640 | 7272.41ms | 500299 |
| simdjson (ondemand) | 5(Loss) | true | 1584.74 | 301073 | 0.200795 | 0.285818 | 1.0964e+07 | 1.56206 | 30 | 7986.92ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3096.27 | 154096 | 0.070441 | 0.188706 | 7.54069e+06 | 0.79946 | 640 | 9662.59ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 2592.82 | 184016 | 0.0826012 | 0.112331 | 2.95731e+07 | 0.954706 | 1280 | 5537.57ms | 500299 |
| simdjson (reflection) | 3(Loss) | true | 2101.91 | 226995 | 0.124745 | 0.114299 | 1.28292e+07 | 1.17772 | 160 | 6706.69ms | 500299 |
| Glaze | 4(Loss) | true | 1963.96 | 242939 | 0.0521454 | 0.0718439 | 2.05417e+07 | 1.26046 | 1280 | 7109.69ms | 500299 |
| simdjson (ondemand) | 5(Loss) | true | 1894.82 | 251803 | 0.103713 | 0.330743 | 1.09121e+07 | 1.30646 | 160 | 7370.44ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 10208 | 46740.2 | 0.134451 | 0.132626 | 2.52748e+06 | 0.242394 | 640 | 4708.47ms | 500299 |
| Jsonifier | 2(Loss) | true | 10145.9 | 47026 | 0.0535999 | 0.0793899 | 3.10679e+06 | 0.243878 | 4890 | 4738.4ms | 500299 |
| Glaze | 3(Loss) | true | 3930 | 121405 | 0.0403045 | 0.0780512 | 6.12945e+06 | 0.629795 | 2560 | 6221.83ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 10276 | 46430.8 | 0.0648895 | 0.0658141 | 2.32381e+06 | 0.240797 | 2560 | 4711.71ms | 500299 |
| Jsonifier | 2(Loss) | true | 9668.12 | 49350.1 | 0.138755 | 0.0647518 | 3.00089e+06 | 0.255917 | 640 | 4693.03ms | 500299 |
| Glaze | 3(Loss) | true | 4367.12 | 109253 | 0.0672616 | 0.211413 | 6.91215e+06 | 0.56677 | 1280 | 5616.69ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4285.83 | 256323 | 0.133794 | 0.00963048 | 9.40892e+06 | 0.577592 | 80 | 6645.03ms | 1151920 |
| Jsonifier | 2(Loss) | true | 4088.9 | 268668 | 1.13771 | 0.142656 | 7.4746e+08 | 0.605401 | 80 | 6841.63ms | 1151920 |
| simdjson (reflection) | 3(Loss) | true | 3587.82 | 306190 | 0.19717 | 0.0496452 | 1.09342e+07 | 0.689973 | 30 | 7926.35ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 3271.06 | 335842 | 0.188654 | 0.00981539 | 2.56911e+08 | 0.756796 | 640 | 8648.13ms | 1151920 |
| Glaze | 5(Loss) | true | 2635.04 | 416903 | 0.0649991 | 0.120226 | 4.69963e+07 | 0.939495 | 640 | 5356.4ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5130.29 | 214131 | 0.0461973 | 0.23014 | 1.25257e+07 | 0.482509 | 1280 | 6346.76ms | 1151920 |
| Jsonifier | 2(Loss) | true | 4936.79 | 222525 | 0.241039 | 0.274361 | 1.15078e+07 | 0.501432 | 40 | 6523.5ms | 1151920 |
| simdjson (reflection) | 3(Loss) | true | 4176.54 | 263030 | 0.147 | 0.105641 | 1.19602e+07 | 0.592723 | 80 | 7536.56ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 3870.28 | 283844 | 0.0586152 | 0.215268 | 3.54315e+07 | 0.639625 | 1280 | 8093.17ms | 1151920 |
| Glaze | 5(Loss) | true | 2953.53 | 371947 | 0.16102 | 0.142284 | 5.73905e+07 | 0.838178 | 160 | 5227.49ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15246.3 | 90046.3 | 0.0911827 | 0.043368 | 1.72582e+07 | 0.162333 | 2560 | 9317.32ms | 1439562 |
| Glaze | 2(Loss) | true | 5268.58 | 260581 | 0.154481 | 0.10929 | 1.03709e+08 | 0.469858 | 640 | 6686.1ms | 1439584 |
| simdjson (reflection) | 3(Loss) | true | 632.919 | 2.16911e+06 | 0.0915634 | 0.114144 | 1.57786e+08 | 3.91166 | 40 | 6821.31ms | 1439562 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17590.3 | 78047.2 | 0.22127 | 0.250545 | 9.54355e+06 | 0.140693 | 320 | 7812.62ms | 1439562 |
| Glaze | 2(Loss) | true | 6480.31 | 211856 | 0.074551 | 0.138523 | 3.193e+07 | 0.381989 | 1280 | 5542.1ms | 1439584 |
| simdjson (reflection) | 3(Loss) | true | 627.451 | 2.18802e+06 | 0.0941077 | 0.0253259 | 1.69594e+08 | 3.94578 | 40 | 6809.5ms | 1439562 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9427.28 | 50610.8 | 0.0726138 | 0.147827 | 1.72876e+06 | 0.262491 | 1280 | 5088.25ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 7674.38 | 62170.8 | 0.066181 | 0.0977297 | 4.33391e+06 | 0.322438 | 2560 | 6319.97ms | 500299 |
| Glaze | 3(Loss) | true | 6585.33 | 72452.3 | 0.0496663 | 0.0311891 | 3.31488e+06 | 0.375827 | 2560 | 7341.76ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 5856.9 | 81463.3 | 0.10337 | 0.230169 | 4.53827e+06 | 0.42255 | 640 | 8305.73ms | 500299 |
| simdjson (reflection) | 5(Loss) | true | 5641.8 | 84569.2 | 0.197956 | 0.452314 | 4.48418e+06 | 0.438668 | 160 | 8516.42ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9547.5 | 49973.5 | 0.0402227 | 0.0114472 | 1.97575e+06 | 0.259184 | 4890 | 5067.32ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 7834.25 | 60902.1 | 0.318118 | 0.113816 | 3.00284e+06 | 0.31588 | 80 | 6170.78ms | 500299 |
| Glaze | 3(Loss) | true | 6602.13 | 72267.9 | 0.0356706 | 0.295985 | 3.24954e+06 | 0.374871 | 4890 | 7298.1ms | 500299 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 5610.68 | 85038.2 | 1.68707 | 0.729229 | 6.17471e+07 | 0.441086 | 30 | 8475.52ms | 500299 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 5581.08 | 85489.3 | 0.315865 | 0.2472 | 2.91666e+06 | 0.443462 | 40 | 8539.18ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21903.7 | 50153.9 | 0.0684327 | 0.148447 | 3.01563e+06 | 0.112963 | 2560 | 5064.37ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 12451.7 | 88225.5 | 0.0836017 | 0.16848 | 6.96352e+06 | 0.198735 | 1280 | 9038.76ms | 1151920 |
| Glaze | 3(Loss) | true | 10987.7 | 99980.2 | 0.0690344 | 0.167804 | 6.09775e+06 | 0.225261 | 1280 | 5228.54ms | 1151920 |
| simdjson (reflection) | 4(Loss) | true | 9873.93 | 111258 | 0.280665 | 0.125451 | 3.12025e+07 | 0.250648 | 320 | 5770.94ms | 1151920 |
| simdjson (ondemand) | 5(Loss) | true | 9674.98 | 113546 | 0.269386 | 0.681643 | 3.74245e+06 | 0.255808 | 40 | 6058.8ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20642.1 | 53219.2 | 0.248223 | 0.48607 | 2.79217e+06 | 0.119871 | 160 | 5134.07ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 12503.1 | 87862.6 | 0.396355 | 0.168253 | 4.85107e+06 | 0.19794 | 40 | 8887.16ms | 1151920 |
| Glaze | 3(Loss) | true | 11088.7 | 99070.3 | 0.071062 | 0.0708724 | 6.34413e+06 | 0.223213 | 1280 | 5088.41ms | 1151920 |
| simdjson (reflection) | 4(Loss) | true | 9605.11 | 114372 | 0.229055 | 0.149289 | 1.09809e+07 | 0.257683 | 160 | 5947.94ms | 1151920 |
| simdjson (ondemand) | 5(Loss) | true | 9289.87 | 118253 | 0.0867724 | 0.231557 | 1.34772e+07 | 0.26642 | 1280 | 5971.39ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2521.1 | 21323.1 | 0.0706842 | 0.0548304 | 1.11085e+06 | 0.980853 | 4890 | 2137.05ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2218.22 | 24234.6 | 0.065795 | 0.241751 | 1.24327e+06 | 1.11495 | 4890 | 2513.46ms | 56369 |
| simdjson (reflection) | 3(Loss) | true | 1740.97 | 30877.9 | 0.0861152 | 0.0948405 | 905035 | 1.42091 | 1280 | 3208.36ms | 56369 |
| Glaze | 4(Loss) | true | 1667.15 | 32245.3 | 0.122687 | 0.0697583 | 1.00163e+06 | 1.48386 | 640 | 3243.25ms | 56369 |
| simdjson (ondemand) | 5(Loss) | true | 1597.08 | 33660 | 0.168314 | 0.0265129 | 1.02711e+06 | 1.54901 | 320 | 3401.41ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3476.08 | 15465 | 0.166909 | 0.279556 | 426425 | 0.711007 | 640 | 1851.26ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2940.63 | 18281 | 0.108713 | 0.0841959 | 505563 | 0.840717 | 1280 | 2144.88ms | 56369 |
| Glaze | 3(Loss) | true | 2076.62 | 25887.1 | 0.0532249 | 0.069648 | 928341 | 1.19106 | 4890 | 2906.69ms | 56369 |
| simdjson (reflection) | 4(Loss) | true | 2010.3 | 26741.2 | 0.0806109 | 0.101405 | 1.18956e+06 | 1.23038 | 2560 | 3043.63ms | 56369 |
| simdjson (ondemand) | 5(Loss) | true | 1988.35 | 27036.3 | 0.103795 | 0.0223823 | 2.016e+06 | 1.24398 | 2560 | 3025.84ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16691.8 | 3220.6 | 0.0579622 | 0.00698676 | 278.775 | 0.147158 | 80 | 327.248ms | 56369 |
| simdjson (reflection) | 2(Loss) | true | 14635 | 3673.23 | 0.0839016 | 0.119929 | 284.944 | 0.167953 | 30 | 372.405ms | 56369 |
| Glaze | 3(Loss) | true | 5534.69 | 9712.86 | 0.127473 | 0.0991579 | 392435 | 0.446151 | 2560 | 979.573ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17484.6 | 3074.57 | 0.0369111 | 0.125064 | 103.032 | 0.140407 | 80 | 310.743ms | 56369 |
| simdjson (reflection) | 2(Loss) | true | 15129.9 | 3553.07 | 0.0990582 | 0.0719516 | 495.507 | 0.162493 | 40 | 357.726ms | 56369 |
| Glaze | 3(Loss) | true | 5727.96 | 9385.13 | 0.156158 | 0.0685952 | 6443.64 | 0.430881 | 30 | 905.028ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3133.56 | 25552 | 0.144094 | 0.104384 | 867605 | 0.789294 | 640 | 2584.21ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2939.3 | 27240.7 | 0.131034 | 0.0996766 | 1.63085e+06 | 0.841518 | 1280 | 2789.27ms | 83958 |
| simdjson (reflection) | 3(Loss) | true | 2491.23 | 32140.2 | 0.0548988 | 0.128704 | 1.52241e+06 | 0.993012 | 4890 | 3219.98ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 2258.91 | 35445.7 | 0.100735 | 0.285071 | 3.26386e+06 | 1.09523 | 2560 | 3635.81ms | 83958 |
| Glaze | 5(Loss) | true | 1986.85 | 40299.3 | 0.231224 | 0.139138 | 1.38925e+06 | 1.2453 | 160 | 4114.56ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3998.05 | 20026.9 | 0.100966 | 0.260317 | 1.0467e+06 | 0.6184 | 2560 | 2320.97ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3727.12 | 21482.7 | 0.10476 | 0.137601 | 1.29662e+06 | 0.663374 | 2560 | 2459.82ms | 83958 |
| simdjson (reflection) | 3(Loss) | true | 2851.15 | 28082.9 | 0.0711547 | 0.222104 | 1.02219e+06 | 0.867567 | 2560 | 3172.5ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 2794.58 | 28651.4 | 0.153177 | 0.173317 | 1.23271e+06 | 0.885144 | 640 | 3194.22ms | 83958 |
| Glaze | 5(Loss) | true | 2339.21 | 34228.9 | 0.0687159 | 0.0154832 | 2.70526e+06 | 1.05761 | 4890 | 3885.98ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16775.9 | 5364.73 | 0.0390688 | 0.111967 | 131.789 | 0.146845 | 30 | 523.969ms | 94370 |
| Glaze | 2(Loss) | true | 5116.99 | 17588.1 | 0.0738099 | 0.0773602 | 824094 | 0.48313 | 4890 | 1781.67ms | 94370 |
| simdjson (reflection) | 3(Loss) | true | 575.014 | 156515 | 0.0782666 | 0.0706352 | 1.92077e+07 | 4.3045 | 1280 | 8163.51ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18180.7 | 4950.2 | 0.0441414 | 0.00808113 | 190.985 | 0.135467 | 40 | 510.317ms | 94370 |
| Glaze | 2(Loss) | true | 5726.08 | 15717.2 | 0.28439 | 0.0459078 | 319669 | 0.431683 | 160 | 1652.12ms | 94370 |
| simdjson (reflection) | 3(Loss) | true | 575.775 | 156308 | 0.0768886 | 0.119374 | 3.69766e+07 | 4.29902 | 2560 | 8129.38ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3039.5 | 17686.4 | 0.221387 | 0.371115 | 490603 | 0.813371 | 320 | 1789.32ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2882.52 | 18649.6 | 0.164595 | 0.106792 | 603049 | 0.857697 | 640 | 1872.46ms | 56369 |
| simdjson (reflection) | 3(Loss) | true | 2619.7 | 20520.5 | 0.0839575 | 0.232002 | 1.45146e+06 | 0.94389 | 4890 | 2057.82ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 2530.71 | 21242.2 | 0.174058 | 0.0442565 | 874919 | 0.977126 | 640 | 2143.86ms | 56369 |
| Glaze | 5(Loss) | true | 1253.08 | 42900.5 | 0.0957357 | 0.0571971 | 4.3183e+06 | 1.97449 | 2560 | 4352.18ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3788.82 | 14188.5 | 0.108594 | 0.00851059 | 607751 | 0.652283 | 2560 | 1690.21ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 3561.71 | 15093.2 | 0.0371737 | 0.19844 | 1259.2 | 0.693967 | 40 | 1847.81ms | 56369 |
| simdjson (reflection) | 3(Loss) | true | 3083.54 | 17433.8 | 0.129156 | 0.216707 | 648965 | 0.801728 | 1280 | 2030.61ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 2948.09 | 18234.7 | 0.166435 | 0.0371425 | 589477 | 0.838152 | 640 | 2033.38ms | 56369 |
| Glaze | 5(Loss) | true | 1381.24 | 38919.9 | 0.058823 | 0.135833 | 1.34177e+06 | 1.79128 | 2560 | 4213.59ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3849.13 | 20801.8 | 0.0700513 | 0.104866 | 1.03834e+06 | 0.642404 | 4890 | 2083.37ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3712.59 | 21566.8 | 0.132916 | 0.100712 | 525904 | 0.66605 | 640 | 2225.19ms | 83958 |
| simdjson (reflection) | 3(Loss) | true | 3642.27 | 21983.2 | 0.172399 | 0.0716331 | 919246 | 0.678964 | 640 | 2215.47ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 3570.07 | 22427.8 | 0.0685278 | 0.255451 | 604708 | 0.692703 | 2560 | 2378.54ms | 83958 |
| Glaze | 5(Loss) | true | 1586.38 | 50472.5 | 0.0863407 | 0.0130236 | 2.43081e+06 | 1.55988 | 1280 | 5065.58ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4629.95 | 17293.6 | 0.25181 | 0.0192666 | 303415 | 0.533935 | 160 | 2036.81ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 4320.57 | 18532 | 0.0318076 | 0.0402745 | 1042.38 | 0.572193 | 30 | 2102.35ms | 83958 |
| simdjson (reflection) | 3(Loss) | true | 4268.72 | 18757.1 | 0.145087 | 0.321268 | 473985 | 0.579204 | 640 | 2216.53ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 4107.76 | 19492 | 0.0199373 | 0.110166 | 604.1 | 0.601883 | 40 | 2181.04ms | 83958 |
| Glaze | 5(Loss) | true | 1721.34 | 46515.2 | 0.105469 | 0.0170555 | 3.08068e+06 | 1.43752 | 1280 | 4925.01ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2139.72 | 23769.7 | 0.114679 | 0.0297934 | 1.90218e+06 | 1.15584 | 2560 | 2391.47ms | 53331 |
| simdjson (reflection) | 2(Loss) | true | 1884.35 | 26991 | 0.226835 | 0.398323 | 1.83303e+07 | 1.31263 | 4890 | 2701ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 1731.37 | 29375.8 | 0.120413 | 0.00128722 | 1.60152e+06 | 1.42873 | 1280 | 2960.34ms | 53331 |
| Jsonifier (two-stage) | 4(Loss) | true | 1710.58 | 29732.9 | 0.218032 | 0.148689 | 1.34482e+06 | 1.44609 | 320 | 2978.45ms | 53331 |
| Glaze | 5(Loss) | true | 1540.32 | 33019.4 | 0.091226 | 0.405233 | 2.32282e+06 | 1.60609 | 2560 | 3392.9ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2925.91 | 17382.7 | 0.121699 | 0.152088 | 2.18836e+06 | 0.844913 | 4890 | 2187.94ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 2120.65 | 23983.4 | 0.142526 | 0.11629 | 1.49561e+06 | 1.16619 | 1280 | 2789.76ms | 53331 |
| simdjson (reflection) | 3(Loss) | true | 2113.13 | 24068.8 | 0.0659532 | 0.0804825 | 1.23222e+06 | 1.17028 | 4890 | 2900.32ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 2008.13 | 25327.3 | 0.264346 | 0.313154 | 1.4344e+06 | 1.23163 | 320 | 3073.34ms | 53331 |
| Glaze | 5(Loss) | true | 1922.72 | 26452.4 | 0.135092 | 0.42796 | 1.63456e+06 | 1.2864 | 1280 | 3109.8ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16733.7 | 3338.61 | 0.244278 | 0.055592 | 85135.2 | 0.146811 | 1280 | 336.775ms | 58581 |
| simdjson (reflection) | 2(Loss) | true | 12716.7 | 4393.2 | 0.0826886 | 0.0924817 | 395.89 | 0.193522 | 30 | 451.141ms | 58581 |
| Glaze | 3(Loss) | true | 6862.68 | 8140.73 | 0.1305 | 0.0929642 | 4514.46 | 0.359654 | 40 | 831.691ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16794.6 | 3326.5 | 0.0765289 | 0.0260602 | 259.231 | 0.146262 | 40 | 331.952ms | 58581 |
| simdjson (reflection) | 2(Loss) | true | 13036.5 | 4285.44 | 0.0497695 | 0.0458156 | 363.92 | 0.18878 | 80 | 434.487ms | 58581 |
| Glaze | 3(Loss) | true | 7789.38 | 7172.23 | 0.099866 | 0.116585 | 250872 | 0.316704 | 4890 | 721.488ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2466.33 | 25173.8 | 0.22162 | 0.116974 | 996020 | 1.00283 | 320 | 2565.82ms | 65103 |
| simdjson (reflection) | 2(Loss) | true | 2394.08 | 25933.5 | 0.324689 | 0.12584 | 2.26886e+06 | 1.03311 | 320 | 2686.69ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 2106.57 | 29473.1 | 0.0845351 | 0.0740157 | 1.58915e+06 | 1.17425 | 2560 | 2966ms | 65103 |
| Jsonifier (two-stage) | 4(Loss) | true | 1895 | 32763.7 | 0.0831945 | 0.136077 | 1.90201e+06 | 1.30545 | 2560 | 3321.54ms | 65103 |
| Glaze | 5(Loss) | true | 1883.23 | 32968.3 | 0.0554448 | 0.195503 | 1.63389e+06 | 1.31365 | 4890 | 3308.49ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3199.77 | 19403.6 | 0.0996233 | 0.00912884 | 956590 | 0.772721 | 2560 | 2331.67ms | 65103 |
| simdjson (reflection) | 2(Loss) | true | 2527.17 | 24567.8 | 0.160383 | 0.10323 | 993640 | 0.978576 | 640 | 2951.72ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 2381.77 | 26067.6 | 0.207616 | 0.149498 | 1.87459e+06 | 1.03846 | 640 | 3088.76ms | 65103 |
| Jsonifier (two-stage) | 4(Loss) | true | 2333.96 | 26601.6 | 0.258459 | 0.276146 | 756344 | 1.05975 | 160 | 3084.49ms | 65103 |
| Glaze | 5(Loss) | true | 2231.42 | 27824 | 0.0697846 | 0.334163 | 1.8436e+06 | 1.10846 | 4890 | 3164.76ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15512.7 | 4843.05 | 0.0798466 | 0.134048 | 598.151 | 0.158789 | 40 | 483.287ms | 78778 |
| Glaze | 2(Loss) | true | 5216.04 | 14403.4 | 0.140285 | 0.150525 | 522591 | 0.473793 | 1280 | 1499.05ms | 78778 |
| simdjson (reflection) | 3(Loss) | true | 729.991 | 102917 | 0.11431 | 0.0551172 | 4.42884e+06 | 3.39039 | 320 | 5423.43ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15545.6 | 4832.77 | 0.0634687 | 0.0657404 | 376.333 | 0.15837 | 40 | 500.206ms | 78778 |
| Glaze | 2(Loss) | true | 6010.21 | 12500.2 | 0.506079 | 0.404055 | 320153 | 0.411134 | 80 | 1273.91ms | 78778 |
| simdjson (reflection) | 3(Loss) | true | 729.633 | 102968 | 0.103123 | 0.184028 | 7.21594e+06 | 3.39218 | 640 | 5406.34ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12799.9 | 3973.5 | 0.0491499 | 0.120655 | 152.564 | 0.192154 | 40 | 410.153ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 11351.2 | 4480.61 | 0.156507 | 0.0822796 | 125887 | 0.216763 | 2560 | 451.37ms | 53331 |
| simdjson (reflection) | 3(Loss) | true | 8930.29 | 5695.27 | 0.0686876 | 0.0520629 | 459.099 | 0.275984 | 30 | 576.969ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 7574.35 | 6714.82 | 0.139032 | 0.179573 | 223119 | 0.325582 | 2560 | 666.11ms | 53331 |
| Glaze | 5(Loss) | true | 6500.29 | 7824.32 | 0.394361 | 0.522935 | 304672 | 0.379652 | 320 | 773.568ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13154 | 3866.53 | 0.0379337 | 0.0252228 | 172.101 | 0.186967 | 80 | 403.887ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 11741.8 | 4331.56 | 0.0332151 | 0.0713725 | 331.192 | 0.209572 | 160 | 453.984ms | 53331 |
| simdjson (reflection) | 3(Loss) | true | 9033.07 | 5630.47 | 0.0828054 | 0.0408659 | 652.12 | 0.272799 | 30 | 588.417ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 8303.88 | 6124.9 | 0.0415063 | 0.110055 | 193.886 | 0.296897 | 30 | 629.909ms | 53331 |
| Glaze | 5(Loss) | true | 7024.34 | 7240.6 | 0.0708377 | 0.152614 | 1052.3 | 0.351244 | 40 | 742.981ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 11105.3 | 5590.74 | 0.152969 | 0.242465 | 357648 | 0.221776 | 4890 | 550.454ms | 65103 |
| Jsonifier | 2(Loss) | true | 10791.7 | 5753.23 | 0.202967 | 0.108381 | 174535 | 0.22833 | 1280 | 579.326ms | 65103 |
| simdjson (reflection) | 3(Loss) | true | 9781.8 | 6347.2 | 0.0762139 | 0.184147 | 702.028 | 0.252066 | 30 | 642.118ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 8336.1 | 7447.98 | 0.0398221 | 0.128617 | 351.871 | 0.295909 | 40 | 767.811ms | 65103 |
| Glaze | 5(Loss) | true | 6530.72 | 9506.93 | 0.0912128 | 0.0423775 | 367706 | 0.378076 | 4890 | 956.57ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 11579 | 5362.06 | 0.023952 | 0.0566801 | 131.958 | 0.212717 | 80 | 559.233ms | 65103 |
| Jsonifier | 2(Loss) | true | 11226.2 | 5530.56 | 0.117755 | 0.0686753 | 207398 | 0.219476 | 4890 | 570.039ms | 65103 |
| simdjson (reflection) | 3(Loss) | true | 9999.04 | 6209.3 | 0.0644341 | 0.27784 | 480.217 | 0.246578 | 30 | 648.508ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 9232.96 | 6724.5 | 0.0418115 | 0.0782593 | 237.155 | 0.267147 | 30 | 695.911ms | 65103 |
| Glaze | 5(Loss) | true | 6744.59 | 9205.47 | 0.0627846 | 0.0506688 | 1002.12 | 0.366057 | 30 | 947.195ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2242.32 | 5023.74 | 0.496761 | 0.0444495 | 797185 | 1.09803 | 1280 | 491.673ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 2091.32 | 5386.46 | 0.0408759 | 0.0773368 | 387.821 | 1.17786 | 80 | 553.351ms | 11812 |
| Glaze | 3(Loss) | true | 1839.07 | 6125.28 | 0.173956 | 0.0494737 | 145326 | 1.34058 | 1280 | 625.857ms | 11812 |
| simdjson (reflection) | 4(Loss) | true | 1575.03 | 7152.1 | 0.0800126 | 0.140089 | 982.438 | 1.5664 | 30 | 757.85ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 1337.47 | 8422.46 | 0.106486 | 0.0597906 | 393344 | 1.84535 | 4890 | 835.537ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2590.99 | 4347.68 | 0.133984 | 0.061477 | 165931 | 0.949868 | 4890 | 468.765ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 2210.24 | 5096.65 | 0.0828264 | 0.0490278 | 1425.6 | 1.11457 | 80 | 552.189ms | 11812 |
| Glaze | 3(Loss) | true | 1953.07 | 5767.74 | 0.291707 | 0.0117829 | 181169 | 1.26198 | 640 | 616.19ms | 11812 |
| simdjson (reflection) | 4(Loss) | true | 1628.33 | 6917.99 | 0.116583 | 0.272209 | 318081 | 1.51438 | 4890 | 734.327ms | 11812 |
| simdjson (ondemand) | 5(Loss) | true | 1434.36 | 7853.55 | 0.0661724 | 0.158353 | 1080.31 | 1.72041 | 40 | 821.543ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15314 | 735.587 | 0.111132 | 0.0322975 | 53.4606 | 0.156214 | 80 | 76.5725ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 12725.5 | 885.212 | 0.0626913 | 0.0268369 | 49.2753 | 0.189078 | 160 | 91.5017ms | 11812 |
| Glaze | 3(Loss) | true | 3875.65 | 2906.56 | 0.202509 | 0.0215077 | 88693 | 0.633159 | 2560 | 294.001ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15679.2 | 718.456 | 0.0542007 | 0.000869928 | 24.2622 | 0.152037 | 160 | 74.7057ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 13297.5 | 847.138 | 0.0911409 | 0.0753101 | 47.6897 | 0.180621 | 80 | 88.8991ms | 11812 |
| Glaze | 3(Loss) | true | 4407.67 | 2555.72 | 0.0410434 | 0.202077 | 88.0247 | 0.556054 | 80 | 268.973ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3814.87 | 6346.72 | 0.128179 | 0.0161941 | 323626 | 0.646379 | 4890 | 635.975ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 3406.03 | 7108.54 | 0.0441117 | 0.388683 | 786.606 | 0.724267 | 80 | 733.479ms | 25388 |
| simdjson (reflection) | 3(Loss) | true | 3094.5 | 7824.17 | 0.119586 | 0.236664 | 224120 | 0.797424 | 2560 | 785.302ms | 25388 |
| Glaze | 4(Loss) | true | 2648.93 | 9140.25 | 0.10713 | 0.241352 | 245457 | 0.932021 | 2560 | 921.555ms | 25388 |
| simdjson (ondemand) | 5(Loss) | true | 2634.67 | 9189.73 | 0.0839024 | 0.0554659 | 1783.51 | 0.937019 | 30 | 901.497ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4047.39 | 5982.1 | 0.126004 | 0.475158 | 277833 | 0.608907 | 4890 | 683.141ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 3600.22 | 6725.11 | 0.0543321 | 0.0578392 | 1068.08 | 0.68508 | 80 | 709.124ms | 25388 |
| simdjson (reflection) | 3(Loss) | true | 3259.84 | 7427.31 | 0.0418655 | 0.149058 | 773.509 | 0.756796 | 80 | 831.844ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 2871.37 | 8432.16 | 0.0894052 | 0.00320317 | 277915 | 0.859584 | 4890 | 883.384ms | 25388 |
| Glaze | 5(Loss) | true | 2800.48 | 8645.61 | 0.110357 | 0.0233717 | 233040 | 0.881427 | 2560 | 900.968ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21020.4 | 1417.1 | 0.107252 | 0.140934 | 92.4 | 0.115454 | 40 | 146.118ms | 31235 |
| Glaze | 2(Loss) | true | 5780.68 | 5153.03 | 0.0668013 | 0.149849 | 355.482 | 0.426018 | 30 | 526.227ms | 31235 |
| simdjson (reflection) | 3(Loss) | true | 599.493 | 49688.7 | 0.0532681 | 0.021777 | 1.79345e+06 | 4.12755 | 2560 | 5063.59ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 24346.9 | 1223.48 | 0.0271094 | 0.0288539 | 35.2035 | 0.0995845 | 320 | 125.235ms | 31235 |
| Glaze | 2(Loss) | true | 6299.18 | 4728.88 | 0.0429804 | 0.151958 | 165.24 | 0.390767 | 40 | 479.523ms | 31235 |
| simdjson (reflection) | 3(Loss) | true | 591.352 | 50372.8 | 0.323104 | 0.0171749 | 1.05958e+06 | 4.18459 | 40 | 5159.54ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3623.97 | 3108.41 | 0.0448353 | 0.00120639 | 155.385 | 0.677503 | 80 | 316.512ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 3333.65 | 3379.12 | 0.124807 | 0.0664281 | 86975.6 | 0.736999 | 4890 | 341.754ms | 11812 |
| simdjson (ondemand) | 3(Loss) | true | 2789.2 | 4038.72 | 0.0320572 | 0.0408712 | 134.101 | 0.881853 | 80 | 410.364ms | 11812 |
| Jsonifier | 4(Loss) | true | 2781.11 | 4050.47 | 0.0519051 | 0.0156336 | 132.602 | 0.88398 | 30 | 411.294ms | 11812 |
| Glaze | 5(Loss) | true | 2350.82 | 4791.87 | 0.038852 | 0.0493649 | 103.982 | 1.04701 | 30 | 470.226ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3736.16 | 3015.07 | 0.0533528 | 0.0058045 | 103.507 | 0.656658 | 40 | 315.66ms | 11812 |
| simdjson (reflection) | 2(Loss) | true | 3153.4 | 3572.27 | 0.0387129 | 0.134188 | 57.3747 | 0.779058 | 30 | 372.124ms | 11812 |
| simdjson (ondemand) | 3(Loss) | true | 2906.51 | 3875.71 | 0.0290408 | 0.282356 | 101.347 | 0.846113 | 80 | 410.543ms | 11812 |
| Jsonifier | 4(Loss) | true | 2761.27 | 4079.57 | 0.0835415 | 0.0726673 | 348.461 | 0.890857 | 30 | 408.969ms | 11812 |
| Glaze | 5(Loss) | true | 2489.4 | 4525.1 | 0.0432913 | 0.169713 | 115.128 | 0.988749 | 30 | 466.526ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6088.75 | 3976.5 | 0.141659 | 0.0963027 | 155167 | 0.403989 | 4890 | 402.051ms | 25388 |
| simdjson (reflection) | 2(Loss) | true | 6049.95 | 4002 | 0.0488126 | 0.0507821 | 114.483 | 0.406735 | 30 | 406.049ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 5116.88 | 4731.77 | 0.131478 | 0.0223413 | 189260 | 0.481207 | 4890 | 475.724ms | 25388 |
| Jsonifier | 4(Loss) | true | 4722.38 | 5127.05 | 0.153974 | 0.0115641 | 159540 | 0.521477 | 2560 | 516.278ms | 25388 |
| Glaze | 5(Loss) | true | 3500.63 | 6916.43 | 0.0411618 | 0.138607 | 243.151 | 0.704477 | 30 | 701.578ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6226.74 | 3888.38 | 0.0284019 | 0.0125389 | 195.142 | 0.395037 | 160 | 399.643ms | 25388 |
| simdjson (reflection) | 2(Loss) | true | 6041.34 | 4007.7 | 0.0415662 | 0.100741 | 83.2517 | 0.407177 | 30 | 413.817ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 5317.12 | 4553.57 | 0.0473029 | 0.132122 | 185.584 | 0.463095 | 40 | 467.039ms | 25388 |
| Jsonifier | 4(Loss) | true | 4826.8 | 5016.13 | 0.0635885 | 0.0212602 | 305.223 | 0.510405 | 30 | 514.314ms | 25388 |
| Glaze | 5(Loss) | true | 3608.26 | 6710.12 | 0.0318479 | 0.0197502 | 182.676 | 0.683736 | 40 | 687.461ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2818.83 | 36644.8 | 0.271705 | 0.0878283 | 1.58614e+06 | 0.877695 | 160 | 3693.27ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 2696.18 | 38311.8 | 0.0466953 | 0.085328 | 1.56502e+06 | 0.917654 | 4890 | 3861.99ms | 108313 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1745.46 | 59179.6 | 0.233683 | 0.366583 | 1.52999e+06 | 1.41782 | 80 | 6027.53ms | 108313 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 1731.01 | 59673.5 | 0.41668 | 0.249862 | 4.94604e+06 | 1.42966 | 80 | 6029.36ms | 108313 |
| simdjson (ondemand) | 5(Loss) | true | 1554.89 | 66432.7 | 0.0598749 | 0.0923868 | 4.05035e+06 | 1.59167 | 2560 | 6738.37ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3218.75 | 32091.8 | 0.124435 | 0.051661 | 2.0412e+06 | 0.768573 | 1280 | 3417.54ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 3044.65 | 33926.9 | 0.116438 | 0.0207895 | 998755 | 0.812529 | 640 | 3607.46ms | 108313 |
| Glaze | 3(Loss) | true | 1863.42 | 55433.3 | 0.154 | 0.0814336 | 4.66405e+06 | 1.32802 | 640 | 5726.46ms | 108313 |
| simdjson (reflection) | 4(Loss) | true | 1780.83 | 58004.1 | 0.0751854 | 0.0896295 | 2.43441e+06 | 1.38965 | 1280 | 6005.31ms | 108313 |
| simdjson (ondemand) | 5(Loss) | true | 1640.78 | 62954.8 | 0.0476959 | 0.0725979 | 2.30813e+06 | 1.50831 | 2560 | 6622.56ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17900.9 | 5770.4 | 0.0482681 | 0.0392655 | 232.731 | 0.137696 | 30 | 585.734ms | 108313 |
| simdjson (reflection) | 2(Loss) | true | 17556.6 | 5883.57 | 0.0356151 | 0.0440298 | 175.635 | 0.140412 | 40 | 595.569ms | 108313 |
| Glaze | 3(Loss) | true | 2488.7 | 41505.7 | 0.102299 | 0.109325 | 2.30763e+06 | 0.994212 | 1280 | 4166.59ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18241.9 | 5662.52 | 0.0375743 | 0.00573982 | 181.076 | 0.135138 | 40 | 573.376ms | 108313 |
| simdjson (reflection) | 2(Loss) | true | 17790.1 | 5806.33 | 0.0398452 | 0.159275 | 160.575 | 0.13856 | 30 | 585.069ms | 108313 |
| Glaze | 3(Loss) | true | 2615.15 | 39498.8 | 0.10389 | 0.00725153 | 1.07769e+06 | 0.946115 | 640 | 3967.79ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3953.7 | 44304.9 | 0.0504224 | 0.0415582 | 2.44039e+06 | 0.625842 | 4890 | 4444.13ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 3830.56 | 45729.1 | 0.114727 | 0.0589968 | 1.34594e+07 | 0.645947 | 4890 | 4538.54ms | 183677 |
| simdjson (reflection) | 3(Loss) | true | 2838.47 | 61712.1 | 0.0407339 | 0.109381 | 3.09002e+06 | 0.871874 | 4890 | 6197.03ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 2398.89 | 73020.4 | 0.182081 | 0.0516732 | 2.82838e+06 | 1.03168 | 160 | 7306.91ms | 183677 |
| Glaze | 5(Loss) | true | 2368.73 | 73950.1 | 0.0473297 | 0.0420985 | 5.99037e+06 | 1.04485 | 4890 | 7480.51ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4383.82 | 39957.9 | 0.056221 | 0.233759 | 1.29194e+06 | 0.564397 | 2560 | 4209.2ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 4255.64 | 41161.4 | 0.047332 | 0.0572373 | 1.85608e+06 | 0.581385 | 4890 | 4285.09ms | 183677 |
| simdjson (reflection) | 3(Loss) | true | 2854.82 | 61358.7 | 0.0846982 | 0.238175 | 3.45709e+06 | 0.866881 | 1280 | 6352.45ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 2630.95 | 66579.8 | 0.0999484 | 0.0155663 | 2.83411e+06 | 0.940678 | 640 | 6891.27ms | 183677 |
| Glaze | 5(Loss) | true | 2475.46 | 70761.9 | 0.067189 | 0.181309 | 2.89338e+06 | 0.999783 | 1280 | 7308.72ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19557.6 | 10433.3 | 0.0430074 | 0.0166107 | 604.023 | 0.126259 | 30 | 982.52ms | 213963 |
| Glaze | 2(Loss) | true | 4312.76 | 47313.4 | 0.102512 | 0.0975743 | 6.02223e+06 | 0.573747 | 2560 | 4796.13ms | 213963 |
| simdjson (reflection) | 3(Loss) | true | 546.661 | 373268 | 0.0558735 | 0.0162156 | 1.39188e+07 | 4.52841 | 320 | 9592.21ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21273.3 | 9591.9 | 0.108065 | 0.00196288 | 275053 | 0.11607 | 2560 | 969.352ms | 213963 |
| Glaze | 2(Loss) | true | 4722.54 | 43207.9 | 0.103374 | 0.180786 | 2.55365e+06 | 0.523945 | 1280 | 4371.55ms | 213963 |
| simdjson (reflection) | 3(Loss) | true | 548.737 | 371856 | 0.0937852 | 0.0594812 | 3.89195e+07 | 4.51142 | 320 | 9624.87ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6898.61 | 14973.4 | 0.0885578 | 0.0564382 | 450124 | 0.358232 | 2560 | 1544.42ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 6843.21 | 15094.6 | 0.205827 | 0.0247149 | 617769 | 0.361168 | 640 | 1527.6ms | 108313 |
| simdjson (reflection) | 3(Loss) | true | 5754.69 | 17949.8 | 0.0223348 | 0.062311 | 642.897 | 0.429619 | 40 | 1837.7ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 5728.06 | 18033.2 | 0.107042 | 0.111928 | 476941 | 0.431617 | 1280 | 1815.79ms | 108313 |
| Glaze | 5(Loss) | true | 3323.47 | 31080.6 | 0.0882852 | 0.0733968 | 963749 | 0.744344 | 1280 | 3135.48ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7392.49 | 13973 | 0.02554 | 0.00954312 | 382.069 | 0.33427 | 30 | 1436.97ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 7218.26 | 14310.3 | 0.0913489 | 0.226049 | 437465 | 0.342359 | 2560 | 1475.64ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 6049.27 | 17075.7 | 0.0202047 | 0.0664734 | 476.122 | 0.408693 | 40 | 1747.94ms | 108313 |
| simdjson (reflection) | 4(Loss) | true | 5791.93 | 17834.4 | 0.233622 | 0.0582256 | 555513 | 0.426842 | 320 | 1816.18ms | 108313 |
| Glaze | 5(Loss) | true | 3364.74 | 30699.4 | 0.139407 | 0.243405 | 4.68886e+06 | 0.7352 | 2560 | 3091.88ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9574.72 | 18294.8 | 0.249296 | 0.154177 | 665639 | 0.258211 | 320 | 1851.81ms | 183677 |
| Jsonifier | 2(Loss) | true | 9258.18 | 18920.4 | 0.184702 | 0.0981139 | 781596 | 0.267065 | 640 | 1938.86ms | 183677 |
| simdjson (reflection) | 3(Loss) | true | 8193.7 | 21378.4 | 0.133097 | 0.0833894 | 518164 | 0.301792 | 640 | 2147.76ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 8162.89 | 21459.1 | 0.072239 | 0.00427214 | 1.1751e+06 | 0.30294 | 4890 | 2150.84ms | 183677 |
| Glaze | 5(Loss) | true | 4231.34 | 41397.8 | 0.198992 | 0.128465 | 1.08579e+06 | 0.584754 | 160 | 4173.46ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9961.48 | 17584.5 | 0.0708895 | 0.011292 | 759862 | 0.248163 | 4890 | 1781.11ms | 183677 |
| Jsonifier | 2(Loss) | true | 9649.79 | 18152.5 | 0.102583 | 0.000873681 | 443848 | 0.256206 | 1280 | 1836.57ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 8524.07 | 20549.8 | 0.139334 | 0.0178194 | 524699 | 0.290083 | 640 | 2075.38ms | 183677 |
| simdjson (reflection) | 4(Loss) | true | 8239.08 | 21260.6 | 0.159266 | 0.0313618 | 733801 | 0.300131 | 640 | 2152.23ms | 183677 |
| Glaze | 5(Loss) | true | 4295.56 | 40778.8 | 0.0961176 | 0.209067 | 1.96646e+06 | 0.576004 | 1280 | 4110.8ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 864.717 | 2.02289e+06 | 0.0875484 | 4.27889 | 9.40941e+07 | 2.8631 | 30 | 6186.04ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 800.411 | 2.18541e+06 | 0.0312793 | 0.250819 | 7.47654e+07 | 3.09314 | 160 | 6825.52ms | 1834197 |
| simdjson (reflection) | 3(Loss) | true | 742.1 | 2.35713e+06 | 0.113965 | 0.0250576 | 2.88648e+08 | 3.33617 | 40 | 7369.11ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 690.832 | 2.53206e+06 | 0.640217 | 1.05168 | 7.88357e+09 | 3.58376 | 30 | 7938.42ms | 1834197 |
| Glaze | 5(Loss) | true | 675.76 | 2.58853e+06 | 0.0415679 | 0.299078 | 9.26218e+07 | 3.6637 | 80 | 8105.77ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1015.24 | 1.72296e+06 | 0.0361824 | 0.193776 | 3.10912e+07 | 2.4386 | 80 | 6048.47ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 883.455 | 1.97998e+06 | 0.0670907 | 0.0143636 | 1.41169e+08 | 2.80238 | 80 | 6956.79ms | 1834197 |
| simdjson (reflection) | 3(Loss) | true | 844.254 | 2.07192e+06 | 0.0777126 | 0.235051 | 2.07405e+08 | 2.9325 | 80 | 7023.64ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 774.111 | 2.25966e+06 | 0.208644 | 0.0518018 | 1.77822e+09 | 3.19821 | 80 | 7736.63ms | 1834197 |
| Glaze | 5(Loss) | true | 740.811 | 2.36123e+06 | 0.0518906 | 0.0323842 | 1.201e+08 | 3.34196 | 80 | 8167.95ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1967.03 | 931961 | 0.146629 | 0.0744657 | 7.46955e+07 | 1.2586 | 40 | 5939.8ms | 1922245 |
| simdjson (reflection) | 2(Loss) | true | 1126.2 | 1.62777e+06 | 0.0344044 | 0.218519 | 5.01803e+07 | 2.19834 | 160 | 5111.35ms | 1922245 |
| Glaze | 3(Loss) | true | 944.112 | 1.85215e+06 | 0.094935 | 0.00904257 | 9.27524e+07 | 2.62233 | 30 | 5770.06ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1973.87 | 928733 | 0.034158 | 0.132165 | 3.22045e+07 | 1.25425 | 320 | 5973.7ms | 1922245 |
| simdjson (reflection) | 2(Loss) | true | 1127.3 | 1.62618e+06 | 0.0369478 | 0.0196088 | 2.88806e+07 | 2.19619 | 80 | 5081.3ms | 1922245 |
| Glaze | 3(Loss) | true | 939.762 | 1.86072e+06 | 0.228505 | 0.579547 | 2.89252e+09 | 2.63446 | 160 | 5690.27ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2858.94 | 2.45239e+06 | 0.145734 | 0.101521 | 1.02186e+09 | 0.865967 | 80 | 7823.58ms | 7351818 |
| Jsonifier (two-stage) | 2(Loss) | true | 2840.07 | 2.46868e+06 | 0.125913 | 0.611049 | 7.72966e+08 | 0.871712 | 80 | 7881.3ms | 7351818 |
| simdjson (reflection) | 3(Loss) | true | 2624.1 | 2.67187e+06 | 0.0973796 | 0.313216 | 2.70786e+08 | 0.943435 | 40 | 8385.78ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 2483.57 | 2.82305e+06 | 0.139357 | 2.21742 | 1.23819e+09 | 0.996842 | 80 | 8906.29ms | 7351818 |
| Glaze | 5(Loss) | true | 2091.06 | 3.35296e+06 | 0.0876909 | 0.227418 | 6.91603e+08 | 1.18396 | 80 | 5046.47ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3035.54 | 2.30972e+06 | 0.212227 | 0.406708 | 9.61124e+08 | 0.815532 | 40 | 8331.28ms | 7351818 |
| simdjson (reflection) | 2(Loss) | true | 2987.57 | 2.3468e+06 | 0.138053 | 0.0122449 | 3.14896e+08 | 0.828686 | 30 | 8033.29ms | 7351818 |
| Jsonifier | 3(Loss) | true | 2965.37 | 2.36438e+06 | 0.174746 | 1.70769 | 2.73128e+09 | 0.834861 | 160 | 7872.63ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 2731.27 | 2.56702e+06 | 0.168214 | 0.39613 | 7.45836e+08 | 0.906397 | 40 | 8680.01ms | 7351818 |
| Glaze | 5(Loss) | true | 2238.5 | 3.13211e+06 | 0.119994 | 0.0330222 | 5.65003e+08 | 1.10599 | 40 | 5175.26ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7626.46 | 1.25284e+06 | 0.267889 | 0.63548 | 3.60456e+09 | 0.324624 | 320 | 7952.29ms | 10018896 |
| Glaze | 2(Loss) | true | 3150.5 | 3.00594e+06 | 0.321032 | 0.67202 | 2.79369e+09 | 0.785762 | 30 | 9200.88ms | 9930228 |
| simdjson (reflection) | 3(Loss) | true | 418.526 | 2.28295e+07 | 0.319524 | 0.348194 | 1.59633e+11 | 5.91544 | 30 | 6953.35ms | 10018896 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7806.34 | 1.22398e+06 | 0.0466268 | 0.0474037 | 1.04224e+08 | 0.317143 | 320 | 7778.74ms | 10018896 |
| Glaze | 2(Loss) | true | 3944.6 | 2.4008e+06 | 0.0380606 | 0.267969 | 6.67965e+07 | 0.627631 | 80 | 7619.53ms | 9930228 |
| simdjson (reflection) | 3(Loss) | true | 408.982 | 2.33623e+07 | 0.347236 | 0.860054 | 1.97425e+11 | 6.05355 | 30 | 7071.3ms | 10018896 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 42343.9 | 41310 | 0.140964 | 1.3278 | 1.65819e+07 | 0.0584208 | 4890 | 4110.56ms | 1834197 |
| Glaze | 2(Loss) | true | 21009 | 83260.9 | 0.195694 | 0.0630507 | 3.3982e+07 | 0.117802 | 1280 | 8399.81ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 7141.39 | 244942 | 0.271354 | 0.0611743 | 1.32531e+07 | 0.346625 | 30 | 6015.01ms | 1834197 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 5582.42 | 313345 | 0.0745397 | 0.093139 | 1.74571e+07 | 0.443444 | 320 | 8109.73ms | 1834197 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 5579.31 | 313520 | 0.0802072 | 0.237355 | 1.01176e+07 | 0.44369 | 160 | 8181.72ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 42929.9 | 40746.1 | 0.13908 | 0.193283 | 2.05533e+06 | 0.0576269 | 640 | 4064.19ms | 1834197 |
| Glaze | 2(Loss) | true | 21179.4 | 82591 | 0.104331 | 0.0123088 | 4.75192e+06 | 0.116856 | 640 | 8515.62ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 7712.94 | 226791 | 0.0640986 | 0.00351864 | 1.35247e+07 | 0.320952 | 640 | 5829.81ms | 1834197 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 5581.17 | 313416 | 0.116388 | 0.204007 | 1.06451e+07 | 0.443553 | 80 | 8065ms | 1834197 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 5570.73 | 314003 | 0.0587802 | 0.116307 | 2.18027e+07 | 0.444386 | 640 | 8035.07ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 42122.9 | 166447 | 0.0731718 | 0.122972 | 9.49337e+06 | 0.0587656 | 640 | 8664.88ms | 7351818 |
| Glaze | 2(Loss) | true | 20326.4 | 344933 | 0.0777539 | 0.0169397 | 2.30178e+07 | 0.121792 | 320 | 8830.43ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 16451.6 | 426174 | 0.138956 | 0.0501011 | 5.61113e+07 | 0.150474 | 160 | 5570.1ms | 7351818 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 11990.9 | 584715 | 0.0499368 | 0.0162509 | 2.72823e+07 | 0.206459 | 320 | 7466.36ms | 7351818 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 11986.7 | 584919 | 0.046085 | 0.061316 | 2.3252e+07 | 0.206533 | 320 | 7776.6ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 42110.6 | 166496 | 0.0606048 | 0.218738 | 1.30326e+07 | 0.0587836 | 1280 | 8748.89ms | 7351818 |
| Glaze | 2(Loss) | true | 20279.2 | 345736 | 0.0928276 | 0.0140782 | 1.31842e+08 | 0.122077 | 1280 | 8852.46ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 16483.8 | 425341 | 0.107327 | 0.017643 | 3.33434e+07 | 0.150186 | 160 | 5458.2ms | 7351818 |
| simdjson (reflection) | 4(Loss) | true | 12009.1 | 583828 | 0.123326 | 0.0256574 | 1.55526e+07 | 0.206151 | 30 | 7533.91ms | 7351818 |
| simdjson (ondemand) | 5(Loss) | true | 11963.6 | 586046 | 0.0534458 | 0.166151 | 6.2787e+07 | 0.206934 | 640 | 7537.48ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1564.19 | 396650 | 0.0762681 | 0.147518 | 1.46426e+07 | 1.58269 | 160 | 5123.57ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1336.64 | 464176 | 0.0702444 | 0.0571095 | 1.70102e+07 | 1.85212 | 160 | 5906.29ms | 650573 |
| Glaze | 3(Loss) | true | 1235.52 | 502165 | 0.0860094 | 0.125462 | 2.98473e+07 | 2.00371 | 160 | 6456.4ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1230.74 | 504116 | 0.109083 | 0.0605049 | 2.41915e+07 | 2.01148 | 80 | 6451.64ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 1213.51 | 511272 | 0.116455 | 0.0355832 | 1.418e+07 | 2.04006 | 40 | 6571.59ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1670.11 | 371494 | 0.0405293 | 0.0533123 | 1.45085e+07 | 1.48231 | 640 | 5048.43ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1414.54 | 438612 | 0.248948 | 0.127961 | 3.57683e+07 | 1.75012 | 30 | 6027.95ms | 650573 |
| Glaze | 3(Loss) | true | 1362.78 | 455272 | 0.0670632 | 0.213857 | 2.98305e+07 | 1.81662 | 320 | 6136.77ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1337.83 | 463760 | 0.0817121 | 0.0310912 | 2.29763e+07 | 1.8505 | 160 | 6279.68ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 1285.79 | 482531 | 0.0609785 | 0.0822605 | 1.38524e+07 | 1.92539 | 160 | 6444.64ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1776.94 | 353023 | 0.157476 | 0.0545181 | 9.27168e+06 | 1.3932 | 30 | 9160.25ms | 657773 |
| simdjson (reflection) | 2(Loss) | true | 1535.98 | 408406 | 0.0584547 | 0.0745026 | 9.11892e+06 | 1.61178 | 160 | 5236.66ms | 657773 |
| Glaze | 3(Loss) | true | 1381.76 | 443580 | 0.127957 | 0.101412 | 2.5773e+07 | 1.79164 | 80 | 5757.92ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1768.32 | 354744 | 0.102282 | 0.204065 | 2.10643e+07 | 1.39999 | 160 | 9085.31ms | 657773 |
| simdjson (reflection) | 2(Loss) | true | 1529.96 | 410011 | 0.0820622 | 0.0495838 | 9.05665e+06 | 1.61811 | 80 | 5346.3ms | 657773 |
| Glaze | 3(Loss) | true | 1420.95 | 431345 | 0.0945432 | 0.404009 | 5.32181e+07 | 1.74225 | 320 | 5485.47ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2116.14 | 480486 | 0.161221 | 0.0268637 | 2.40029e+07 | 1.16987 | 40 | 6180.98ms | 1066167 |
| Jsonifier | 2(Loss) | true | 2086.45 | 487323 | 0.112212 | 0.0356618 | 2.39223e+07 | 1.18654 | 80 | 6238.49ms | 1066167 |
| simdjson (reflection) | 3(Loss) | true | 1915.55 | 530800 | 0.0754988 | 0.0450573 | 2.56958e+07 | 1.2924 | 160 | 6799.22ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 1852.02 | 549010 | 0.130009 | 0.153665 | 1.52836e+07 | 1.33672 | 30 | 6924.38ms | 1066167 |
| Glaze | 5(Loss) | true | 1702.79 | 597123 | 0.0677861 | 0.565675 | 5.24274e+07 | 1.45388 | 320 | 7676.08ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2241.37 | 453640 | 0.0951937 | 0.0559382 | 2.98372e+07 | 1.10451 | 160 | 6258.8ms | 1066167 |
| Jsonifier | 2(Loss) | true | 2196.67 | 462871 | 0.137185 | 0.0742779 | 1.20963e+07 | 1.12701 | 30 | 6246.22ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 2104.89 | 483055 | 0.0500067 | 0.0581315 | 3.73447e+07 | 1.17616 | 640 | 6530.98ms | 1066167 |
| simdjson (reflection) | 4(Loss) | true | 2025.93 | 501880 | 0.0775951 | 0.0494785 | 1.21327e+07 | 1.22198 | 80 | 6808.05ms | 1066167 |
| Glaze | 5(Loss) | true | 1860.24 | 546582 | 0.148897 | 0.00672772 | 5.29872e+07 | 1.33085 | 80 | 7339.26ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3092.66 | 382696 | 0.0558512 | 0.0281435 | 1.46192e+07 | 0.800493 | 320 | 9848.86ms | 1241040 |
| Glaze | 2(Loss) | true | 2331.96 | 501370 | 0.103579 | 1.34251 | 1.07874e+07 | 1.06161 | 40 | 6312.74ms | 1225970 |
| simdjson (reflection) | 3(Loss) | true | 348.839 | 3.39282e+06 | 0.254878 | 2.2013 | 2.24341e+09 | 7.09679 | 30 | 5033.29ms | 1241040 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3106.48 | 380994 | 0.0726869 | 0.0808283 | 1.22707e+07 | 0.796931 | 160 | 9793.92ms | 1241040 |
| Glaze | 2(Loss) | true | 2493.32 | 468923 | 0.0819264 | 0.099216 | 9.44564e+07 | 0.992924 | 640 | 5975.86ms | 1225970 |
| simdjson (reflection) | 3(Loss) | true | 356.172 | 3.32297e+06 | 0.0460625 | 0.0763817 | 9.37146e+07 | 6.95085 | 40 | 5086.58ms | 1241040 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3368.19 | 184204 | 0.166638 | 0.11015 | 7.53762e+06 | 0.73493 | 80 | 9137.82ms | 650573 |
| Glaze | 2(Loss) | true | 2964.57 | 209283 | 0.108689 | 0.135934 | 1.65573e+07 | 0.835025 | 320 | 5419.67ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2699.28 | 229852 | 0.154256 | 0.135992 | 8.0457e+07 | 0.917032 | 640 | 5874.38ms | 650573 |
| simdjson (reflection) | 4(Loss) | true | 2310.34 | 268547 | 0.0803197 | 0.185767 | 2.97758e+07 | 1.07145 | 640 | 6907ms | 650573 |
| simdjson (ondemand) | 5(Loss) | true | 2303.7 | 269321 | 0.070134 | 0.0335529 | 4.56676e+07 | 1.07457 | 1280 | 6899.37ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3523.57 | 176081 | 0.105436 | 0.0517888 | 1.10295e+07 | 0.702521 | 320 | 9050.62ms | 650573 |
| Glaze | 2(Loss) | true | 3094.91 | 200469 | 0.219635 | 0.193122 | 5.81596e+06 | 0.799849 | 30 | 5240.72ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2709.08 | 229020 | 0.156004 | 0.0280519 | 1.02119e+07 | 0.913753 | 80 | 5919ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 2409.7 | 257474 | 0.168684 | 0.0920895 | 7.54525e+06 | 1.02732 | 40 | 6679.46ms | 650573 |
| simdjson (reflection) | 5(Loss) | true | 2302.63 | 269446 | 0.168896 | 0.420769 | 3.31362e+07 | 1.07505 | 160 | 6853.94ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4597.07 | 221179 | 0.0804636 | 0.0293151 | 2.02706e+07 | 0.538492 | 640 | 5703.04ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 4169.74 | 243846 | 0.204133 | 0.0537243 | 9.91103e+06 | 0.593655 | 40 | 6374.53ms | 1066167 |
| Glaze | 3(Loss) | true | 3784.38 | 268677 | 0.0764141 | 0.362069 | 2.69767e+07 | 0.654152 | 640 | 6897.36ms | 1066167 |
| simdjson (reflection) | 4(Loss) | true | 3526.72 | 288306 | 0.116294 | 0.0422516 | 3.59727e+07 | 0.701909 | 320 | 7403.13ms | 1066167 |
| simdjson (ondemand) | 5(Loss) | true | 3498.46 | 290635 | 0.0576161 | 0.145358 | 1.79459e+07 | 0.707612 | 640 | 7478.53ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4592.14 | 221417 | 0.0709221 | 0.015778 | 1.57821e+07 | 0.539076 | 640 | 5696.55ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 4165.08 | 244119 | 0.0820683 | 0.0142631 | 2.56883e+07 | 0.594329 | 640 | 6346.04ms | 1066167 |
| Glaze | 3(Loss) | true | 4038.72 | 251757 | 0.0711911 | 0.0199309 | 2.05586e+07 | 0.612954 | 640 | 6431.45ms | 1066167 |
| simdjson (reflection) | 4(Loss) | true | 3531.06 | 287952 | 0.0744066 | 0.0545055 | 2.93794e+07 | 0.701049 | 640 | 7419.02ms | 1066167 |
| simdjson (ondemand) | 5(Loss) | true | 3435.37 | 295972 | 0.187229 | 0.0184342 | 2.45663e+07 | 0.720603 | 80 | 7242.43ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1618.65 | 5.06009e+06 | 0.169906 | 0.310522 | 2.21747e+09 | 1.52947 | 30 | 7625.46ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 1323.85 | 6.18687e+06 | 0.171987 | 1.20838 | 9.05784e+09 | 1.87007 | 80 | 9290.62ms | 8588350 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1214.77 | 6.74242e+06 | 0.47402 | 0.786296 | 8.17173e+10 | 2.03804 | 80 | 10177.6ms | 8588350 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1209.55 | 6.77152e+06 | 0.441888 | 0.0737719 | 7.16288e+10 | 2.04681 | 80 | 10157.2ms | 8588350 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 1208.45 | 6.7777e+06 | 0.875329 | 0.817505 | 1.40789e+11 | 2.04864 | 40 | 10406.2ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2326.9 | 3.51992e+06 | 0.383368 | 1.40957 | 7.28375e+09 | 1.06396 | 40 | 7090.87ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 2025.06 | 4.04457e+06 | 0.0743853 | 0.0479184 | 2.71545e+08 | 1.22254 | 30 | 8430.81ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 1896.02 | 4.31983e+06 | 0.201047 | 0.147445 | 2.26282e+09 | 1.30571 | 30 | 9112.4ms | 8588350 |
| simdjson (reflection) | 4(Loss) | true | 1743.78 | 4.69697e+06 | 0.170925 | 1.53715 | 1.9336e+09 | 1.41971 | 30 | 10783.3ms | 8588350 |
| Glaze | 5(Loss) | true | 1641.49 | 4.98968e+06 | 0.096659 | 0.585878 | 1.86089e+09 | 1.50826 | 80 | 9596.6ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9746.24 | 840395 | 1.31302 | 0.444313 | 3.65287e+09 | 0.253996 | 30 | 5667.61ms | 8588566 |
| Glaze | 2(Loss) | true | 3615.1 | 2.26569e+06 | 0.866115 | 1.71005 | 1.54032e+10 | 0.68477 | 40 | 7568.6ms | 8588562 |
| simdjson (reflection) | 3(Loss) | true | 1858.3 | 4.40762e+06 | 1.41114 | 2.43826 | 1.54741e+11 | 1.33224 | 40 | 6382.86ms | 8588566 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8832.41 | 927345 | 2.75899 | 0.635442 | 1.96383e+10 | 0.280279 | 30 | 5435.46ms | 8588566 |
| simdjson (reflection) | 2(Loss) | true | 7229.54 | 1.13295e+06 | 0.487851 | 2.38439 | 4.88782e+09 | 0.342404 | 160 | 7061.01ms | 8588566 |
| Glaze | 3(Loss) | true | 5024.66 | 1.6301e+06 | 0.451045 | 0.214059 | 8.64942e+09 | 0.492704 | 160 | 5261.93ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1676.52 | 5.90337e+06 | 0.860275 | 0.100238 | 1.03165e+11 | 1.4767 | 40 | 9105.54ms | 10377903 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1413.68 | 7.00098e+06 | 0.418127 | 0.75126 | 3.42763e+10 | 1.75122 | 40 | 5047.33ms | 10377903 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 1402.21 | 7.05822e+06 | 0.664699 | 0.718783 | 1.76088e+11 | 1.76555 | 80 | 10491.9ms | 10377903 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1397.42 | 7.08245e+06 | 0.755289 | 1.78333 | 8.5845e+10 | 1.77168 | 30 | 5011.2ms | 10377903 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1288.17 | 7.68307e+06 | 0.643559 | 5.93499 | 9.77926e+10 | 1.92189 | 40 | 5547.57ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2448.45 | 4.0422e+06 | 0.234757 | 0.468834 | 3.60189e+09 | 1.01115 | 40 | 8342.76ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 2173.99 | 4.55253e+06 | 0.291232 | 1.88146 | 1.40629e+10 | 1.13879 | 80 | 9553.87ms | 10377903 |
| simdjson (reflection) STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 2128.39 | 4.65006e+06 | 0.25025 | 3.02149 | 4.06241e+09 | 1.16318 | 30 | 10466ms | 10377903 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 2126.14 | 4.65497e+06 | 0.286606 | 0.454735 | 1.42395e+10 | 1.16441 | 80 | 10033.7ms | 10377903 |
| Glaze | 5(Loss) | true | 1696.03 | 5.83548e+06 | 0.165379 | 0.966962 | 2.79406e+09 | 1.45974 | 30 | 5215.84ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3862.24 | 2.73554e+06 | 1.68233 | 0.615386 | 8.47171e+10 | 0.640987 | 40 | 8505.79ms | 11078530 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2942.13 | 3.59104e+06 | 0.480786 | 2.58369 | 8.94264e+09 | 0.841423 | 30 | 5455.88ms | 11078526 |
| simdjson (reflection) DID NOT CONVERGE | -(Loss) | false | 197.709 | 5.34387e+07 | 0.206626 | inf | 3.65765e+11 | 12.5224 | 30 | 5324.09ms | 11078530 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7429.44 | 1.42209e+06 | 1.71998 | 0.270264 | 4.78617e+10 | 0.333211 | 80 | 8713.81ms | 11078530 |
| Glaze | 2(Loss) | true | 4082.38 | 2.58803e+06 | 0.613365 | 0.000879539 | 2.01589e+10 | 0.606427 | 80 | 7863.11ms | 11078526 |
| simdjson (reflection) | 3(Loss) | true | 242.347 | 4.35957e+07 | 0.677195 | 0.397985 | 2.61479e+12 | 10.2159 | 30 | 13147.9ms | 11078530 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7302.43 | 1.12161e+06 | 0.116169 | 0.0229238 | 1.35818e+08 | 0.339027 | 80 | 7120.31ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 6754.92 | 1.21252e+06 | 0.0792143 | 0.45371 | 2.76763e+07 | 0.366513 | 30 | 7812.38ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 6013.88 | 1.36193e+06 | 0.0547838 | 0.00653527 | 8.90707e+07 | 0.411675 | 160 | 8741.18ms | 8588350 |
| simdjson (reflection) | 4(Loss) | true | 5917.21 | 1.38418e+06 | 0.0678249 | 0.0139187 | 2.64414e+07 | 0.41839 | 30 | 8861.72ms | 8588350 |
| Glaze | 5(Loss) | true | 3745.04 | 2.18702e+06 | 0.11654 | 0.251172 | 1.94886e+08 | 0.66108 | 30 | 7021.16ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7938.78 | 1.03171e+06 | 0.0442651 | 0.00842586 | 3.337e+07 | 0.311845 | 160 | 7031.72ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 7283.48 | 1.12453e+06 | 0.0985909 | 0.242117 | 1.96669e+08 | 0.339904 | 160 | 7743.61ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 6598.42 | 1.24128e+06 | 0.0362086 | 0.130205 | 6.46419e+07 | 0.375196 | 320 | 8330.53ms | 8588350 |
| simdjson (reflection) | 4(Loss) | true | 6401.41 | 1.27948e+06 | 0.0917335 | 0.0914381 | 4.13282e+07 | 0.386739 | 30 | 8685.55ms | 8588350 |
| Glaze | 5(Loss) | true | 3713.17 | 2.20579e+06 | 0.136559 | 0.0522622 | 2.72202e+08 | 0.666754 | 30 | 6877.09ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7260.61 | 1.36313e+06 | 0.0758521 | 0.535204 | 3.42105e+08 | 0.340981 | 320 | 8694.65ms | 10377903 |
| simdjson (reflection) STATISTICAL TIE | 2(Tie) | true | 6913.44 | 1.43158e+06 | 0.0785134 | 0.608537 | 4.04267e+08 | 0.358109 | 320 | 9414.68ms | 10377903 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 6784.86 | 1.45871e+06 | 0.977377 | 0.981996 | 8.13058e+09 | 0.364857 | 40 | 9154.38ms | 10377903 |
| simdjson (ondemand) | 4(Loss) | true | 6346.5 | 1.55946e+06 | 0.577168 | 0.614547 | 1.29621e+10 | 0.390063 | 160 | 9872.11ms | 10377903 |
| Glaze | 5(Loss) | true | 4068.33 | 2.43273e+06 | 0.117248 | 0.0977637 | 1.30172e+09 | 0.60855 | 160 | 7553.37ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8003.43 | 1.23661e+06 | 0.0827634 | 0.768287 | 8.3798e+07 | 0.309334 | 80 | 8514.14ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 7898.96 | 1.25297e+06 | 0.326826 | 0.644977 | 5.36615e+09 | 0.313415 | 320 | 8636.32ms | 10377903 |
| simdjson (reflection) | 3(Loss) | true | 7538.55 | 1.31287e+06 | 0.0887199 | 0.293667 | 1.08536e+08 | 0.328412 | 80 | 8778.27ms | 10377903 |
| simdjson (ondemand) | 4(Loss) | true | 7325.13 | 1.35112e+06 | 0.500084 | 0.0637262 | 1.36961e+09 | 0.337984 | 30 | 9402.35ms | 10377903 |
| Glaze | 5(Loss) | true | 4268.9 | 2.31843e+06 | 0.105265 | 0.411258 | 1.7868e+08 | 0.579959 | 30 | 7779.57ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2143.32 | 207751 | 0.161209 | 0.0816277 | 1.79466e+07 | 1.1549 | 160 | 5351.05ms | 466906 |
| simdjson (reflection) | 2(Loss) | true | 1807.27 | 246381 | 0.365719 | 0.00743711 | 6.4953e+07 | 1.36969 | 80 | 6166.9ms | 466906 |
| Jsonifier (two-stage) | 3(Loss) | true | 1721.89 | 258598 | 0.12547 | 0.0499795 | 1.68443e+07 | 1.43763 | 160 | 6615.66ms | 466906 |
| Glaze | 4(Loss) | true | 1661.37 | 268017 | 0.169505 | 0.0534907 | 1.65112e+07 | 1.49 | 80 | 6901.31ms | 466906 |
| simdjson (ondemand) | 5(Loss) | true | 1564.21 | 284665 | 0.136157 | 0.282877 | 1.20182e+07 | 1.58255 | 80 | 7429.68ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2662.41 | 167246 | 0.111632 | 0.147981 | 2.23082e+07 | 0.929729 | 640 | 9877.39ms | 466906 |
| simdjson (reflection) | 2(Loss) | true | 2098.74 | 212164 | 0.287556 | 0.0998388 | 1.11662e+07 | 1.1794 | 30 | 6041.32ms | 466906 |
| Jsonifier (two-stage) | 3(Loss) | true | 2060.32 | 216120 | 0.0783439 | 0.0247121 | 3.66953e+07 | 1.2015 | 1280 | 6260.33ms | 466906 |
| Glaze | 4(Loss) | true | 2007.74 | 221780 | 0.150472 | 0.165386 | 8.9093e+06 | 1.23295 | 80 | 6423.58ms | 466906 |
| simdjson (ondemand) | 5(Loss) | true | 1832.11 | 243040 | 0.0880146 | 0.0648751 | 2.9285e+07 | 1.35117 | 640 | 6889.49ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17169.7 | 26436.4 | 0.0857241 | 0.0907047 | 2.51143e+06 | 0.144055 | 4890 | 2655.57ms | 475954 |
| simdjson (reflection) | 2(Loss) | true | 12733.2 | 35647.4 | 0.0971239 | 0.0451587 | 3.06865e+06 | 0.194293 | 2560 | 3636.6ms | 475954 |
| Glaze | 3(Loss) | true | 6163.63 | 73642.4 | 0.11917 | 0.0742439 | 9.85826e+06 | 0.401489 | 1280 | 7372.1ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17176.4 | 26426.1 | 0.22695 | 0.00164962 | 4.60401e+06 | 0.143997 | 1280 | 2652.08ms | 475954 |
| simdjson (reflection) | 2(Loss) | true | 12818.7 | 35409.7 | 0.389719 | 0.0377511 | 1.52348e+06 | 0.192992 | 80 | 3622.48ms | 475954 |
| Glaze | 3(Loss) | true | 7230.78 | 62774 | 0.110534 | 0.104081 | 2.35431e+07 | 0.342251 | 4890 | 6326.07ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2566.86 | 234629 | 0.0943611 | 0.192282 | 1.56855e+07 | 0.964359 | 320 | 6100.88ms | 631514 |
| simdjson (reflection) | 2(Loss) | true | 2362.55 | 254919 | 0.198578 | 0.402918 | 1.025e+07 | 1.04777 | 40 | 6654.61ms | 631514 |
| Jsonifier (two-stage) | 3(Loss) | true | 2244.23 | 268358 | 0.120089 | 0.109351 | 1.66171e+07 | 1.103 | 160 | 6922.23ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 2036.88 | 295677 | 0.196764 | 0.0613511 | 2.7078e+07 | 1.21531 | 80 | 7647.13ms | 631514 |
| Glaze | 5(Loss) | true | 1871.48 | 321809 | 0.137421 | 0.178497 | 6.25829e+07 | 1.32276 | 320 | 8254.43ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3139.98 | 191803 | 0.0845715 | 0.152194 | 1.68399e+07 | 0.788365 | 640 | 5585.73ms | 631514 |
| simdjson (reflection) | 2(Loss) | true | 2727.09 | 220843 | 0.0658347 | 0.110179 | 2.70575e+07 | 0.907735 | 1280 | 6343.03ms | 631514 |
| Jsonifier (two-stage) | 3(Loss) | true | 2690.5 | 223847 | 0.0770923 | 0.628178 | 1.90591e+07 | 0.920066 | 640 | 6548.95ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 2320.22 | 259569 | 0.233444 | 0.272305 | 1.10153e+07 | 1.06692 | 30 | 7125.52ms | 631514 |
| Glaze | 5(Loss) | true | 2171.63 | 277330 | 0.112744 | 0.0451942 | 1.56423e+07 | 1.13996 | 160 | 7766.78ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8063.24 | 84727.6 | 0.0387389 | 0.0168583 | 5.26809e+06 | 0.306908 | 4890 | 8560.52ms | 716365 |
| Glaze | 2(Loss) | true | 4515.62 | 151292 | 0.11616 | 0.0950347 | 9.88317e+06 | 0.548139 | 320 | 7770.04ms | 716365 |
| simdjson (reflection) | 3(Loss) | true | 644.012 | 1.06082e+06 | 0.0788552 | 0.209358 | 5.59798e+07 | 3.84418 | 80 | 6749.94ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7990.89 | 85494.8 | 0.159055 | 0.204143 | 4.73384e+07 | 0.309702 | 2560 | 8554.58ms | 716365 |
| Glaze | 2(Loss) | true | 5280.09 | 129388 | 0.0754299 | 0.284291 | 1.21923e+07 | 0.468801 | 1280 | 6686.33ms | 716365 |
| simdjson (reflection) | 3(Loss) | true | 637.421 | 1.07179e+06 | 0.148595 | 0.311881 | 7.60936e+07 | 3.88398 | 30 | 6908.45ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13014.3 | 34214.5 | 0.0964921 | 0.0181608 | 1.39513e+06 | 0.190097 | 1280 | 3438.01ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 11212.1 | 39713.8 | 0.130389 | 0.0376704 | 3.4322e+06 | 0.220668 | 1280 | 4001.01ms | 466906 |
| simdjson (reflection) | 3(Loss) | true | 8255.34 | 53938 | 0.104034 | 0.0818536 | 4.03041e+06 | 0.299755 | 1280 | 5300.84ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 7949.44 | 56013.5 | 0.163043 | 0.609262 | 1.06758e+07 | 0.311294 | 1280 | 5549.89ms | 466906 |
| Glaze | 5(Loss) | true | 2964.82 | 150187 | 0.217317 | 0.0204925 | 4.26098e+06 | 0.834929 | 40 | 7955.08ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13380.3 | 33278.5 | 0.160962 | 0.0038828 | 1.83633e+06 | 0.184889 | 640 | 3435.8ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 11456.1 | 38867.9 | 0.131133 | 0.122427 | 3.32519e+06 | 0.215961 | 1280 | 4075.73ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 8487.72 | 52461.3 | 0.20414 | 0.0159646 | 7.34032e+06 | 0.29155 | 640 | 5448.15ms | 466906 |
| simdjson (reflection) | 4(Loss) | true | 8328.01 | 53467.3 | 0.315673 | 0.047413 | 2.27899e+06 | 0.297139 | 80 | 5299.58ms | 466906 |
| Glaze | 5(Loss) | true | 2978.87 | 149478 | 0.264994 | 0.259259 | 4.70707e+06 | 0.830992 | 30 | 7869.29ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14500 | 41535 | 0.242829 | 0.0721761 | 1.62761e+06 | 0.170636 | 160 | 4195.4ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 12553.2 | 47976.6 | 0.257176 | 0.205601 | 2.43579e+06 | 0.1971 | 160 | 4863.35ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 9691.67 | 62141.9 | 0.0689712 | 0.117666 | 2.35133e+06 | 0.255326 | 1280 | 6460.59ms | 631514 |
| simdjson (reflection) | 4(Loss) | true | 9382.67 | 64188.4 | 0.191498 | 0.161866 | 4.83494e+06 | 0.263707 | 320 | 6346.05ms | 631514 |
| Glaze | 5(Loss) | true | 3468.71 | 173626 | 0.064169 | 0.171624 | 7.94436e+06 | 0.71365 | 640 | 9132.99ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14861.2 | 40525.6 | 0.248025 | 0.0990058 | 1.61648e+06 | 0.166486 | 160 | 4105.61ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 12865.1 | 46813.3 | 0.0794717 | 0.0913018 | 3.54326e+06 | 0.192333 | 2560 | 4793.92ms | 631514 |
| simdjson (reflection) | 3(Loss) | true | 9579.7 | 62868.2 | 0.44132 | 0.471876 | 2.30935e+06 | 0.25832 | 30 | 6483.89ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 9362.8 | 64324.6 | 0.0958417 | 0.0838622 | 9.72978e+06 | 0.264299 | 2560 | 6491.31ms | 631514 |
| Glaze | 5(Loss) | true | 3346.34 | 179975 | 0.113907 | 0.00835463 | 6.72425e+06 | 0.73975 | 160 | 9269.23ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1149.98 | 441980 | 0.14252 | 0.00165876 | 6.3486e+07 | 2.15269 | 160 | 5638.24ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 963.422 | 527567 | 0.105253 | 0.038633 | 1.97335e+08 | 2.5696 | 640 | 6674.44ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 959.885 | 529511 | 0.0685593 | 0.114392 | 8.43455e+07 | 2.57909 | 640 | 6754.82ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 911.614 | 557549 | 0.351286 | 0.335513 | 6.13773e+08 | 2.71565 | 160 | 7187.73ms | 532959 |
| Glaze | 5(Loss) | true | 841.878 | 603733 | 0.141057 | 0.612268 | 2.1757e+07 | 2.94062 | 30 | 7687.68ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1686.51 | 301374 | 0.304947 | 0.259737 | 1.35139e+08 | 1.46785 | 160 | 5487.28ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 1440.17 | 352924 | 0.120796 | 0.00398441 | 2.90794e+07 | 1.71894 | 160 | 5828.19ms | 532959 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1315.35 | 386414 | 0.211579 | 0.185776 | 2.00526e+07 | 1.8821 | 30 | 6443.44ms | 532959 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 1311.36 | 387589 | 0.153107 | 0.123718 | 2.81723e+07 | 1.88779 | 80 | 6530.61ms | 532959 |
| Glaze | 5(Loss) | true | 1105.54 | 459746 | 0.0465437 | 0.215473 | 2.93047e+07 | 2.23922 | 640 | 7461.31ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12913.1 | 41782.5 | 0.131196 | 0.0836523 | 1.92314e+06 | 0.19158 | 640 | 4238.8ms | 565748 |
| simdjson (reflection) | 2(Loss) | true | 11200.8 | 48169.7 | 0.0549808 | 0.0941203 | 3.42988e+06 | 0.220904 | 4890 | 4888.26ms | 565748 |
| Glaze | 3(Loss) | true | 4208.33 | 128208 | 0.321664 | 0.0174227 | 6.80284e+06 | 0.588091 | 40 | 6487.28ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13098.4 | 41191.3 | 0.0580671 | 0.172092 | 2.79757e+06 | 0.188871 | 4890 | 4120.03ms | 565748 |
| simdjson (reflection) | 2(Loss) | true | 11262.7 | 47904.8 | 0.0932481 | 0.028254 | 9.75769e+06 | 0.219666 | 4890 | 4818.31ms | 565748 |
| Glaze | 3(Loss) | true | 5408.84 | 99751.5 | 0.0842484 | 0.466626 | 9.04008e+06 | 0.457578 | 1280 | 5223.16ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1382.79 | 486073 | 0.182482 | 0.462868 | 3.14703e+07 | 1.79031 | 40 | 6291.01ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 1274.53 | 527358 | 0.133868 | 0.014129 | 1.49516e+07 | 1.94237 | 30 | 6810.74ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 1175.7 | 571688 | 0.151821 | 0.0476169 | 1.20531e+08 | 2.10566 | 160 | 7260.78ms | 704785 |
| Jsonifier (two-stage) | 4(Loss) | true | 1133.35 | 593052 | 0.100495 | 0.0557692 | 5.68322e+07 | 2.18436 | 160 | 7564.58ms | 704785 |
| Glaze | 5(Loss) | true | 989.095 | 679546 | 0.0389117 | 0.506878 | 4.47484e+07 | 2.50296 | 640 | 8678.7ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1936.92 | 347012 | 0.173337 | 0.0395732 | 2.31553e+08 | 1.27809 | 640 | 5996.18ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 1838.54 | 365581 | 0.0742124 | 0.224434 | 2.35543e+07 | 1.3465 | 320 | 6008.57ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 1701.78 | 394960 | 0.229931 | 0.172945 | 3.29883e+07 | 1.45472 | 40 | 6606.43ms | 704785 |
| Jsonifier (two-stage) | 4(Loss) | true | 1515.37 | 443545 | 0.201994 | 0.0374531 | 3.2108e+07 | 1.63366 | 40 | 7284.32ms | 704785 |
| Glaze | 5(Loss) | true | 1249.04 | 538120 | 0.0792383 | 0.0857037 | 2.90902e+07 | 1.98204 | 160 | 8388.06ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5896.4 | 133377 | 0.205942 | 0.0334503 | 6.03591e+06 | 0.419786 | 80 | 6696.31ms | 824646 |
| Glaze | 2(Loss) | true | 4128.74 | 190480 | 0.0655736 | 0.0588409 | 1.99695e+07 | 0.599539 | 1280 | 9714.75ms | 824646 |
| simdjson (reflection) | 3(Loss) | true | 494.952 | 1.58893e+06 | 0.169428 | 0.238653 | 1.15958e+09 | 5.00199 | 160 | 5041.68ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6037.79 | 130253 | 0.0889776 | 0.327865 | 8.59646e+06 | 0.40996 | 640 | 6729.82ms | 824646 |
| Glaze | 2(Loss) | true | 4920.89 | 159817 | 0.25054 | 0.398589 | 1.2826e+07 | 0.503028 | 80 | 8074.07ms | 824646 |
| simdjson (reflection) | 3(Loss) | true | 492.331 | 1.59739e+06 | 0.154375 | 0.71252 | 4.86477e+08 | 5.02861 | 80 | 5001.53ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4753.74 | 106920 | 0.15405 | 0.976766 | 6.94509e+07 | 0.520652 | 2560 | 5345.07ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 4415.67 | 115106 | 0.302816 | 0.00310593 | 1.94389e+07 | 0.56052 | 160 | 5986.95ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 4009.1 | 126779 | 0.164062 | 0.245387 | 6.92195e+06 | 0.61738 | 160 | 6532.12ms | 532959 |
| Jsonifier | 4(Loss) | true | 3853.77 | 131889 | 0.142056 | 0.101063 | 1.12327e+07 | 0.642306 | 320 | 6732.65ms | 532959 |
| Glaze | 5(Loss) | true | 2644.13 | 192225 | 0.0816039 | 0.00129566 | 1.57479e+07 | 0.936204 | 640 | 9772.46ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6180.53 | 82237.2 | 0.065436 | 0.400249 | 7.41327e+06 | 0.400444 | 2560 | 9480.93ms | 532959 |
| simdjson (reflection) | 2(Loss) | true | 5617.93 | 90472.7 | 0.169495 | 0.158375 | 7.52482e+06 | 0.440566 | 320 | 5353.23ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 4960.84 | 102456 | 0.135547 | 0.20042 | 1.23436e+07 | 0.498937 | 640 | 5724.02ms | 532959 |
| Jsonifier | 4(Loss) | true | 4814.27 | 105576 | 0.215046 | 0.0397741 | 4.12363e+06 | 0.514137 | 80 | 6083.54ms | 532959 |
| Glaze | 5(Loss) | true | 3067.89 | 165674 | 0.0605651 | 0.244435 | 1.28873e+07 | 0.806879 | 1280 | 9205.31ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5413.44 | 124160 | 0.233012 | 0.100394 | 6.69598e+06 | 0.457217 | 80 | 6381.83ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 5132.32 | 130961 | 0.116741 | 0.250794 | 7.47972e+06 | 0.482263 | 320 | 6734.81ms | 704785 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 4800.48 | 140014 | 0.370981 | 0.434902 | 2.15843e+07 | 0.515628 | 80 | 7259.42ms | 704785 |
| Jsonifier STATISTICAL TIE | 3(Tie) | true | 4778.86 | 140648 | 0.247179 | 0.244462 | 4.83446e+06 | 0.51796 | 40 | 7268.85ms | 704785 |
| Glaze | 5(Loss) | true | 3063.34 | 219413 | 0.0812945 | 0.122575 | 4.07245e+07 | 0.808086 | 1280 | 5667.97ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6834.82 | 98339.9 | 0.184646 | 0.386334 | 5.27546e+06 | 0.362126 | 160 | 5642.93ms | 704785 |
| simdjson (reflection) | 2(Loss) | true | 6305.23 | 106600 | 0.458875 | 0.399937 | 7.1783e+06 | 0.392552 | 30 | 6126.43ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 5807.38 | 115738 | 0.0534374 | 0.37289 | 9.79228e+06 | 0.426197 | 2560 | 6773.96ms | 704785 |
| Jsonifier | 4(Loss) | true | 5636.79 | 119241 | 0.218784 | 0.200378 | 5.44465e+06 | 0.439126 | 80 | 6860.38ms | 704785 |
| Glaze | 5(Loss) | true | 3424.73 | 196259 | 0.0644895 | 0.0528462 | 1.02522e+07 | 0.722825 | 640 | 5369.99ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2797.28 | 897.325 | 0.178735 | 0.0380616 | 102.892 | 0.857447 | 40 | 92.8094ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2626.08 | 955.825 | 0.172963 | 0.14104 | 218.653 | 0.916532 | 80 | 99.5281ms | 2632 |
| simdjson (ondemand) | 3(Loss) | true | 2104.84 | 1192.53 | 0.280683 | 0.200958 | 448.153 | 1.15076 | 40 | 124.347ms | 2632 |
| Glaze | 4(Loss) | true | 1883.38 | 1332.75 | 0.108758 | 0.0813517 | 84.0385 | 1.28811 | 40 | 127.606ms | 2632 |
| simdjson (reflection) | 5(Loss) | true | 1754.53 | 1430.62 | 0.139904 | 0.128566 | 160.24 | 1.38466 | 40 | 147.638ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3139.16 | 799.6 | 0.13734 | 0.0791436 | 36.1793 | 0.764539 | 30 | 88.2258ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2887.92 | 869.163 | 0.201955 | 0.125277 | 246.492 | 0.82927 | 80 | 95.5598ms | 2632 |
| Glaze | 3(Loss) | true | 2247.17 | 1116.99 | 0.442294 | 0.00720457 | 31241.6 | 1.07599 | 1280 | 118.556ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 2211.75 | 1134.88 | 0.221236 | 0.502357 | 30826 | 1.09146 | 4890 | 125.237ms | 2632 |
| simdjson (reflection) | 5(Loss) | true | 1801.1 | 1393.63 | 0.0864481 | 0.454911 | 232.234 | 1.34842 | 160 | 153.312ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11174 | 224.635 | 0.0849191 | 0.360049 | 46.5775 | 0.194735 | 1280 | 25.1061ms | 2632 |
| simdjson (reflection) | 2(Loss) | true | 9177.59 | 273.5 | 0.303339 | 0.219861 | 55.0633 | 0.24346 | 80 | 30.0422ms | 2632 |
| Glaze | 3(Loss) | true | 4235.93 | 592.567 | 0.164769 | 0.168473 | 28.5989 | 0.557447 | 30 | 62.0521ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14600.9 | 171.912 | 0.260797 | 0.0363425 | 16.0809 | 0.142957 | 80 | 20.0011ms | 2632 |
| simdjson (reflection) | 2(Loss) | true | 10801.5 | 232.381 | 0.183875 | 0.0672839 | 58.4247 | 0.201865 | 320 | 26.0239ms | 2632 |
| Glaze | 3(Loss) | true | 4669.9 | 537.5 | 0.227204 | 0.192618 | 44.7414 | 0.502457 | 30 | 55.4025ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3057.33 | 1051.21 | 0.0531659 | 0.140711 | 49.9761 | 0.788846 | 160 | 108.439ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 2698.81 | 1190.85 | 0.224525 | 0.0285915 | 34958.8 | 0.895663 | 4890 | 123.124ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 2578.82 | 1246.26 | 0.0653703 | 0.213845 | 212.387 | 0.938899 | 320 | 128.374ms | 3370 |
| simdjson (reflection) | 4(Loss) | true | 2174.17 | 1478.21 | 0.114513 | 0.203379 | 229.233 | 1.11875 | 80 | 152.939ms | 3370 |
| Glaze | 5(Loss) | true | 1996.29 | 1609.92 | 0.0735081 | 0.0294958 | 56.0199 | 1.2184 | 40 | 153.131ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3299.19 | 974.144 | 0.0679655 | 0.164617 | 70.1364 | 0.729486 | 160 | 108.02ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 2946.89 | 1090.6 | 0.298725 | 0.00916842 | 424.554 | 0.81951 | 40 | 117.788ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 2894.31 | 1110.41 | 0.159744 | 0.292411 | 251.714 | 0.834559 | 80 | 123.482ms | 3370 |
| Glaze | 4(Loss) | true | 2655.55 | 1210.25 | 0.123189 | 0.00964081 | 88.9103 | 0.912092 | 40 | 128.85ms | 3370 |
| simdjson (reflection) | 5(Loss) | true | 2250.65 | 1427.98 | 0.0644845 | 0.0494335 | 271.335 | 1.07882 | 320 | 157.629ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11057.1 | 314.209 | 0.178766 | 0.0844662 | 100.962 | 0.205834 | 320 | 34.0887ms | 3643 |
| Glaze | 2(Loss) | true | 4327.08 | 811.5 | 0.121638 | 0.115146 | 38.9744 | 0.553578 | 40 | 83.6789ms | 3682 |
| simdjson (reflection) | 3(Loss) | true | 611.629 | 5680.3 | 0.0729552 | 0.197369 | 686.933 | 4.02933 | 40 | 592.098ms | 3643 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17644.4 | 196.903 | 0.151801 | 0.109628 | 28.5893 | 0.121444 | 320 | 22.1567ms | 3643 |
| Glaze | 2(Loss) | true | 4820.74 | 728.4 | 0.131583 | 0.0960088 | 27.5586 | 0.495673 | 30 | 76.935ms | 3682 |
| simdjson (reflection) | 3(Loss) | true | 586.511 | 5923.57 | 0.0753613 | 0.0174414 | 597.84 | 4.20292 | 30 | 601.156ms | 3643 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4618.57 | 543.473 | 0.375455 | 0.0162413 | 10658.9 | 0.508971 | 2560 | 56.8597ms | 2632 |
| Jsonifier | 2(Loss) | true | 3859.03 | 650.441 | 0.0897 | 0.0129737 | 108.931 | 0.614723 | 320 | 68.1189ms | 2632 |
| simdjson (reflection) | 3(Loss) | true | 3575.07 | 702.103 | 0.060765 | 0.235343 | 116.49 | 0.66619 | 640 | 73.5429ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 3125.96 | 802.975 | 0.274753 | 0.201964 | 194.692 | 0.765331 | 40 | 82.6809ms | 2632 |
| Glaze | 5(Loss) | true | 2948.99 | 851.163 | 0.117167 | 0.00146856 | 159.131 | 0.813744 | 160 | 86.5909ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4900.64 | 512.192 | 0.0554083 | 0.21005 | 103.092 | 0.476595 | 1280 | 55.4204ms | 2632 |
| Jsonifier | 2(Loss) | true | 4187.57 | 599.41 | 0.0508326 | 0.00430092 | 118.835 | 0.564296 | 1280 | 64.1415ms | 2632 |
| simdjson (reflection) | 3(Loss) | true | 3689.55 | 680.319 | 0.140378 | 0.0670192 | 291.86 | 0.644142 | 320 | 74.2344ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 3631.83 | 691.131 | 0.13143 | 0.00542559 | 264.033 | 0.654823 | 320 | 73.0678ms | 2632 |
| Glaze | 5(Loss) | true | 3358.57 | 747.362 | 0.104445 | 0.250254 | 97.4904 | 0.712046 | 160 | 80.912ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4799.53 | 669.625 | 0.0870769 | 0.0559701 | 27.1994 | 0.494058 | 80 | 69.8479ms | 3370 |
| simdjson (reflection) | 2(Loss) | true | 4328.94 | 742.418 | 0.310209 | 0.16121 | 25936.7 | 0.551545 | 4890 | 77.1718ms | 3370 |
| Jsonifier | 3(Loss) | true | 4086.44 | 786.475 | 0.0594685 | 0.152347 | 69.9994 | 0.585084 | 320 | 81.9388ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 3943.55 | 814.972 | 0.298761 | 0.216885 | 28989.5 | 0.607173 | 4890 | 84.1445ms | 3370 |
| Glaze | 5(Loss) | true | 2989.94 | 1074.9 | 0.18058 | 0.117979 | 150.708 | 0.807352 | 40 | 109.22ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5177.33 | 620.761 | 0.0297059 | 0.0837483 | 21.7628 | 0.458084 | 640 | 65.8331ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 4643.48 | 692.128 | 0.111288 | 0.140616 | 189.855 | 0.513109 | 320 | 73.1041ms | 3370 |
| simdjson (reflection) | 3(Loss) | true | 4522.96 | 710.57 | 0.0711418 | 0.0411371 | 163.547 | 0.526525 | 640 | 75.8806ms | 3370 |
| Jsonifier | 4(Loss) | true | 4230.6 | 759.675 | 0.119088 | 0.0625659 | 32.7378 | 0.564303 | 40 | 79.7735ms | 3370 |
| Glaze | 5(Loss) | true | 3448.13 | 932.067 | 0.0725541 | 0.28173 | 13.7195 | 0.697141 | 30 | 96.6332ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 983.196 | 4804.28 | 0.208738 | 0.0308473 | 491776 | 2.50421 | 4890 | 484.812ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 941.346 | 5017.87 | 0.0731247 | 0.0392086 | 403.913 | 2.6159 | 30 | 506.117ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 769.684 | 6137 | 0.0833422 | 0.205432 | 1046.41 | 3.20247 | 40 | 618.216ms | 4953 |
| simdjson (reflection) | 4(Loss) | true | 748.061 | 6314.39 | 0.0510533 | 0.0857905 | 831.38 | 3.29572 | 80 | 623.994ms | 4953 |
| Glaze | 5(Loss) | true | 738.704 | 6394.38 | 0.0694768 | 0.309691 | 789.471 | 3.33738 | 40 | 630.275ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1168.39 | 4042.8 | 0.0294598 | 0.204267 | 113.478 | 2.10471 | 80 | 485.998ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 1127.75 | 4188.47 | 0.335711 | 0.0197008 | 126538 | 2.18132 | 640 | 497.191ms | 4953 |
| simdjson (reflection) | 3(Loss) | true | 877.507 | 5382.92 | 0.101647 | 0.119714 | 146398 | 2.80794 | 4890 | 624.151ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 853.094 | 5536.96 | 0.142996 | 0.0572245 | 160483 | 2.88774 | 2560 | 643.93ms | 4953 |
| Glaze | 5(Loss) | true | 847.939 | 5570.62 | 0.0405484 | 0.144267 | 204.087 | 2.90588 | 40 | 630.359ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1678.9 | 2630 | 0.0590304 | 0.0126759 | 96.4103 | 1.45989 | 40 | 264.356ms | 4630 |
| Glaze | 2(Loss) | true | 1431.59 | 3084.33 | 0.108017 | 0.0388912 | 332.989 | 1.71423 | 30 | 306.494ms | 4630 |
| simdjson (reflection) | 3(Loss) | true | 1301.76 | 3391.96 | 0.213524 | 0.0563575 | 134287 | 1.88728 | 2560 | 342.702ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1712.82 | 2577.93 | 0.0518464 | 0.0126086 | 71.4558 | 1.43026 | 40 | 258.982ms | 4630 |
| Glaze | 2(Loss) | true | 1497.68 | 2948.23 | 0.0405403 | 0.0226882 | 228.569 | 1.638 | 160 | 298.4ms | 4630 |
| simdjson (reflection) | 3(Loss) | true | 1326.87 | 3327.77 | 0.464305 | 0.0496074 | 76394.6 | 1.85145 | 320 | 335.968ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2105.64 | 5390.59 | 0.0829 | 0.11631 | 1597.61 | 1.1702 | 80 | 555.441ms | 11902 |
| Jsonifier | 2(Loss) | true | 1988.34 | 5708.6 | 0.043972 | 0.215001 | 252.041 | 1.23931 | 40 | 596.464ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 1810.69 | 6268.68 | 0.168124 | 0.0742021 | 284348 | 1.36165 | 2560 | 632.416ms | 11902 |
| simdjson (reflection) | 4(Loss) | true | 1733.08 | 6549.4 | 0.0619364 | 0.197353 | 658.195 | 1.42276 | 40 | 656.314ms | 11902 |
| Glaze | 5(Loss) | true | 1451.96 | 7817.47 | 0.0469692 | 0.0673251 | 404.464 | 1.69917 | 30 | 788.621ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2451.36 | 4630.34 | 0.0265505 | 0.00350934 | 120.91 | 1.00453 | 80 | 550.045ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 2441.35 | 4649.33 | 0.0433657 | 0.0995567 | 121.954 | 1.00836 | 30 | 551.196ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 1964.93 | 5776.6 | 0.0575885 | 0.0329021 | 885.332 | 1.25431 | 80 | 655.701ms | 11902 |
| simdjson (reflection) | 4(Loss) | true | 1889.23 | 6008.07 | 0.0833474 | 0.279292 | 752.271 | 1.30465 | 30 | 688.262ms | 11902 |
| Glaze | 5(Loss) | true | 1647.5 | 6889.6 | 0.0258488 | 0.0299879 | 126.862 | 1.49729 | 40 | 778.294ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4880.37 | 2891.1 | 0.0254569 | 0.0329785 | 173.335 | 0.502746 | 320 | 302.094ms | 14795 |
| Glaze | 2(Loss) | true | 3211.31 | 4393.73 | 0.0492671 | 0.275768 | 374.86 | 0.766285 | 80 | 434.39ms | 14795 |
| simdjson (reflection) | 3(Loss) | true | 480.017 | 29394 | 0.245808 | 0.0412883 | 835269 | 5.15308 | 160 | 2945.22ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4822.77 | 2925.62 | 0.0460325 | 0.0977955 | 72.5481 | 0.508875 | 40 | 296.658ms | 14795 |
| Glaze | 2(Loss) | true | 3675.29 | 3839.05 | 0.0567165 | 0.0412599 | 189.638 | 0.668969 | 40 | 389.107ms | 14795 |
| simdjson (reflection) | 3(Loss) | true | 478.759 | 29471.2 | 0.426049 | 0.0531309 | 1.26126e+06 | 5.16662 | 80 | 2907.66ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 27732.6 | 170.325 | 0.226465 | 0.036708 | 23.8057 | 0.0752726 | 160 | 19.9002ms | 4953 |
| Glaze | 2(Loss) | true | 14147.8 | 333.872 | 0.0872474 | 0.0159143 | 27.1528 | 0.160967 | 320 | 35.2989ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 11513.2 | 410.272 | 0.0514567 | 0.0739386 | 28.5238 | 0.201327 | 640 | 44.2065ms | 4953 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 7786.28 | 606.65 | 0.131044 | 0.206475 | 50.5595 | 0.304106 | 80 | 63.0759ms | 4953 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 7772.59 | 607.719 | 0.0790578 | 0.0483599 | 36.933 | 0.304796 | 160 | 63.1839ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 29551.2 | 159.843 | 0.0674705 | 0.0136872 | 29.7753 | 0.0703202 | 2560 | 18.72ms | 4953 |
| Glaze | 2(Loss) | true | 14560.7 | 324.403 | 0.0915051 | 0.260377 | 28.1975 | 0.156 | 320 | 35.4744ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 12021.5 | 392.925 | 0.0663982 | 0.152468 | 21.7812 | 0.191575 | 320 | 42.2191ms | 4953 |
| simdjson (reflection) | 4(Loss) | true | 7938.53 | 595.016 | 0.0590804 | 0.102518 | 39.5452 | 0.298171 | 320 | 61.5569ms | 4953 |
| simdjson (ondemand) | 5(Loss) | true | 7860.14 | 600.95 | 0.0765063 | 0.0520281 | 33.8214 | 0.300967 | 160 | 63.3605ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 35749.7 | 317.503 | 0.150976 | 0.224885 | 73.5298 | 0.0634421 | 320 | 34.6097ms | 11902 |
| Glaze | 2(Loss) | true | 18193 | 623.9 | 0.138617 | 0.0534559 | 22.4379 | 0.130334 | 30 | 65.1472ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 17959.9 | 632 | 0.116298 | 0.0686124 | 16.2069 | 0.132446 | 30 | 67.1241ms | 11902 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 11738 | 967 | 0.100043 | 0.0862515 | 37.4359 | 0.204947 | 40 | 97.7822ms | 11902 |
| simdjson (reflection) STATISTICAL TIE | 4(Tie) | true | 11710.1 | 969.3 | 0.0913629 | 0.11706 | 23.5276 | 0.205769 | 30 | 100.2ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 36403.7 | 311.799 | 0.049721 | 0.374684 | 61.5275 | 0.06225 | 2560 | 33.8996ms | 11902 |
| Glaze | 2(Loss) | true | 18342.9 | 618.803 | 0.0999423 | 0.0500207 | 244.784 | 0.129236 | 640 | 64.8554ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 17665.7 | 642.525 | 0.0649879 | 0.345095 | 13.9487 | 0.13458 | 80 | 67.3782ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 12177.6 | 932.091 | 0.0420859 | 0.137605 | 49.2425 | 0.197613 | 320 | 96.4158ms | 11902 |
| simdjson (reflection) | 5(Loss) | true | 11932.2 | 951.263 | 0.07298 | 0.0958332 | 77.1131 | 0.201647 | 160 | 96.8112ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2196.51 | 1399.35 | 0.111871 | 0.103512 | 98.0282 | 1.10554 | 40 | 142.555ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1766.22 | 1740.27 | 0.141933 | 0.074757 | 183.03 | 1.37999 | 30 | 174.191ms | 3223 |
| Glaze | 3(Loss) | true | 1384.3 | 2220.4 | 0.0473265 | 0.103692 | 176.682 | 1.76709 | 160 | 227.754ms | 3223 |
| simdjson (reflection) | 4(Loss) | true | 1343.57 | 2287.7 | 0.16753 | 0.0991789 | 587.549 | 1.82132 | 40 | 231.715ms | 3223 |
| simdjson (ondemand) | 5(Loss) | true | 1327.93 | 2314.65 | 0.125991 | 0.0367361 | 340.182 | 1.84248 | 40 | 237.024ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2619.03 | 1173.6 | 0.0890433 | 0.150761 | 43.6821 | 0.922851 | 40 | 134.129ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 2146.86 | 1431.72 | 0.046097 | 0.217142 | 139.383 | 1.1314 | 320 | 161.861ms | 3223 |
| Glaze | 3(Loss) | true | 1584.46 | 1939.9 | 0.124744 | 0.325817 | 175.679 | 1.5413 | 30 | 214.177ms | 3223 |
| simdjson (reflection) | 4(Loss) | true | 1558.93 | 1971.67 | 0.239308 | 0.121873 | 667.885 | 1.56764 | 30 | 226.344ms | 3223 |
| simdjson (ondemand) | 5(Loss) | true | 1504.28 | 2043.3 | 0.144175 | 0.039137 | 347.138 | 1.62446 | 40 | 225.022ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10204.8 | 301.2 | 0.150463 | 0.0332116 | 8.21538 | 0.221595 | 40 | 33.8009ms | 3223 |
| simdjson (reflection) | 2(Loss) | true | 9284.33 | 331.062 | 0.120178 | 0.081244 | 50.6544 | 0.245526 | 320 | 36.143ms | 3223 |
| Glaze | 3(Loss) | true | 2599.3 | 1182.51 | 0.236961 | 0.0619959 | 38394.7 | 0.930104 | 4890 | 120.394ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10873.6 | 282.675 | 0.127086 | 0.0885191 | 20.6484 | 0.20732 | 160 | 31.0983ms | 3223 |
| simdjson (reflection) | 2(Loss) | true | 9817.75 | 313.075 | 0.223688 | 0.0159681 | 39.2348 | 0.231376 | 80 | 34.0036ms | 3223 |
| Glaze | 3(Loss) | true | 2876.44 | 1068.58 | 0.145491 | 0.0444715 | 193.361 | 0.839435 | 80 | 110.151ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3018.73 | 1844.65 | 0.0736344 | 0.23796 | 147.597 | 0.808503 | 80 | 188.047ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 2837.82 | 1962.25 | 0.111574 | 0.036536 | 191.731 | 0.860391 | 40 | 198.45ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 2322.06 | 2398.09 | 0.239932 | 0.000309492 | 84751.1 | 1.05436 | 2560 | 241.082ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 2250.16 | 2474.71 | 0.0587569 | 0.170939 | 169.144 | 1.08776 | 80 | 251.282ms | 5839 |
| Glaze | 5(Loss) | true | 1853.37 | 3004.53 | 0.0770024 | 0.0324405 | 214.102 | 1.32403 | 40 | 302.446ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3381.63 | 1646.69 | 0.0380152 | 0.0634248 | 125.398 | 0.720399 | 320 | 193.789ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 3152.05 | 1766.63 | 0.141952 | 0.0782467 | 1006.22 | 0.773223 | 160 | 202.099ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 2700.82 | 2061.78 | 0.334451 | 0.123243 | 121728 | 0.905315 | 2560 | 226.914ms | 5839 |
| simdjson (reflection) | 4(Loss) | true | 2568.85 | 2167.7 | 0.163393 | 0.273721 | 61344.4 | 0.950841 | 4890 | 236.178ms | 5839 |
| Glaze | 5(Loss) | true | 1355.46 | 4108.2 | 0.152752 | 0.261135 | 1181.41 | 1.81449 | 30 | 285.045ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11197.5 | 590.9 | 0.112386 | 0.0845451 | 35.281 | 0.211151 | 80 | 62.979ms | 6938 |
| Glaze | 2(Loss) | true | 3995.21 | 1661.38 | 0.183331 | 0.189346 | 45364.6 | 0.609666 | 4890 | 169.614ms | 6960 |
| simdjson (reflection) | 3(Loss) | true | 549.57 | 12039.6 | 0.110818 | 0.114125 | 455705 | 4.49505 | 2560 | 1210.18ms | 6938 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12060.6 | 548.612 | 0.12548 | 0.0387191 | 37.9112 | 0.195323 | 80 | 57.9097ms | 6938 |
| Glaze | 2(Loss) | true | 4590.32 | 1445.99 | 0.0926058 | 0.186638 | 286.899 | 0.529203 | 160 | 148.147ms | 6960 |
| simdjson (reflection) | 3(Loss) | true | 542.653 | 12193 | 0.292526 | 0.0146322 | 407100 | 4.55248 | 320 | 1205.93ms | 6938 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7592.64 | 404.825 | 0.198936 | 0.0267534 | 25.9429 | 0.306485 | 40 | 43.6246ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 7109.22 | 432.353 | 0.0698915 | 0.0238463 | 29.2197 | 0.326507 | 320 | 45.614ms | 3223 |
| simdjson (reflection) | 3(Loss) | true | 5850.19 | 525.4 | 0.122762 | 0.0190367 | 33.281 | 0.402707 | 80 | 58.1004ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 5761.73 | 533.467 | 0.039961 | 0.19986 | 29.085 | 0.409049 | 640 | 57.1381ms | 3223 |
| Glaze | 5(Loss) | true | 3760.5 | 817.362 | 0.0968503 | 0.0749923 | 50.1328 | 0.636748 | 80 | 83.0345ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7649.33 | 401.825 | 0.136567 | 0.0352434 | 12.0455 | 0.303669 | 40 | 43.4552ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 7256.17 | 423.597 | 0.0833369 | 0.0213987 | 39.8777 | 0.318561 | 320 | 45.2516ms | 3223 |
| simdjson (reflection) | 3(Loss) | true | 5969.75 | 514.878 | 0.0399724 | 0.0121373 | 27.1088 | 0.393366 | 640 | 53.876ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 5849.82 | 525.433 | 0.179902 | 0.127041 | 26.8057 | 0.401955 | 30 | 55.3506ms | 3223 |
| Glaze | 5(Loss) | true | 4259.22 | 721.656 | 0.0513029 | 0.0181906 | 43.8627 | 0.561105 | 320 | 75.0433ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11385.2 | 489.1 | 0.128417 | 0.0306592 | 31.5595 | 0.205581 | 80 | 51.6324ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 10672 | 521.788 | 0.0935966 | 0.040742 | 19.0809 | 0.220564 | 80 | 57.1157ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 8659.1 | 643.081 | 0.0497721 | 0.120368 | 32.7833 | 0.274013 | 320 | 67.5577ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 8029.22 | 693.53 | 0.0338611 | 0.166772 | 35.2949 | 0.296633 | 640 | 70.153ms | 5839 |
| Glaze | 5(Loss) | true | 5744.13 | 969.425 | 0.0877706 | 0.152384 | 57.9184 | 0.419646 | 80 | 97.7391ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11644.1 | 478.225 | 0.164291 | 0.0922702 | 24.6917 | 0.200796 | 40 | 50.6762ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 10246.6 | 543.45 | 0.101258 | 0.0597674 | 24.2253 | 0.229142 | 80 | 57.7356ms | 5839 |
| simdjson (reflection) | 3(Loss) | true | 8726.7 | 638.1 | 0.179762 | 0.015674 | 39.4724 | 0.272193 | 30 | 67.0822ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 8636.44 | 644.769 | 0.0646064 | 0.041699 | 27.7638 | 0.274561 | 160 | 67.7901ms | 5839 |
| Glaze | 5(Loss) | true | 6022.28 | 924.65 | 0.153022 | 0.0414399 | 80.0795 | 0.39994 | 40 | 95.1594ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2228.13 | 2078.88 | 0.237064 | 0.0375287 | 62177 | 1.09667 | 2560 | 210.53ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 1869.98 | 2477.03 | 0.197932 | 0.135731 | 721.137 | 1.309 | 30 | 248.894ms | 4857 |
| Glaze | 3(Loss) | true | 1697.58 | 2728.59 | 0.0916264 | 0.702607 | 500.043 | 1.44352 | 80 | 274.584ms | 4857 |
| simdjson (reflection) | 4(Loss) | true | 1607.11 | 2882.19 | 0.191876 | 0.182176 | 149553 | 1.52592 | 4890 | 291.418ms | 4857 |
| simdjson (ondemand) | 5(Loss) | true | 1387.75 | 3337.78 | 0.400767 | 0.713261 | 114519 | 1.76965 | 640 | 335.635ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2862.36 | 1618.24 | 0.0535605 | 0.0583534 | 120.198 | 0.850389 | 160 | 181.651ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 2256.79 | 2052.47 | 0.190752 | 0.492884 | 459.844 | 1.08221 | 30 | 211.256ms | 4857 |
| Glaze | 3(Loss) | true | 2205.66 | 2100.05 | 0.0987822 | 0.174108 | 344.276 | 1.1084 | 80 | 232.561ms | 4857 |
| simdjson (reflection) | 4(Loss) | true | 1880.63 | 2463.01 | 0.0599689 | 0.350135 | 349.063 | 1.30222 | 160 | 268.063ms | 4857 |
| simdjson (ondemand) | 5(Loss) | true | 1651.54 | 2804.65 | 0.0810908 | 0.0969569 | 206.9 | 1.48438 | 40 | 301.168ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9582.55 | 483.378 | 0.0885904 | 0.127197 | 58.681 | 0.244096 | 320 | 51.5573ms | 4857 |
| simdjson (reflection) | 2(Loss) | true | 7745.65 | 598.013 | 0.166358 | 0.06484 | 79.1771 | 0.305762 | 80 | 64.0239ms | 4857 |
| Glaze | 3(Loss) | true | 3916.22 | 1182.77 | 0.0795291 | 0.0907062 | 283.142 | 0.618571 | 320 | 121.788ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14444.8 | 320.668 | 0.0323009 | 0.350348 | 13.7325 | 0.157037 | 1280 | 34.3934ms | 4857 |
| simdjson (reflection) | 2(Loss) | true | 10927.4 | 423.887 | 0.196886 | 0.115139 | 55.7214 | 0.212428 | 80 | 44.9815ms | 4857 |
| Glaze | 3(Loss) | true | 4602.03 | 1006.51 | 0.0872957 | 0.048458 | 123.522 | 0.523815 | 160 | 105.81ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2485.62 | 2571.01 | 0.0679962 | 0.0647051 | 244.494 | 0.985566 | 80 | 259.264ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 2272.75 | 2811.82 | 0.111389 | 0.237713 | 784.779 | 1.07878 | 80 | 280.749ms | 6701 |
| simdjson (reflection) | 3(Loss) | true | 2261.15 | 2826.25 | 0.0715966 | 0.1648 | 163.782 | 1.08434 | 40 | 291.639ms | 6701 |
| Glaze | 4(Loss) | true | 1896 | 3370.55 | 0.143962 | 0.143109 | 941.792 | 1.29485 | 40 | 337.278ms | 6701 |
| simdjson (ondemand) | 5(Loss) | true | 1837.46 | 3477.93 | 0.0968445 | 0.249524 | 340.34 | 1.33677 | 30 | 348.377ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3093.77 | 2065.62 | 0.0276939 | 0.101561 | 104.718 | 0.789812 | 320 | 223.787ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 2794.12 | 2287.15 | 0.16647 | 0.0752074 | 70887.7 | 0.875501 | 4890 | 250.06ms | 6701 |
| simdjson (reflection) | 3(Loss) | true | 2504.85 | 2551.28 | 0.308106 | 0.138586 | 79091.2 | 0.978111 | 1280 | 301.807ms | 6701 |
| Glaze | 4(Loss) | true | 2372.41 | 2693.7 | 0.162445 | 0.0371099 | 574.424 | 1.03285 | 30 | 293.558ms | 6701 |
| simdjson (ondemand) | 5(Loss) | true | 2285.37 | 2796.3 | 0.463685 | 0.13367 | 107595 | 1.07338 | 640 | 305.495ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12888.6 | 545.775 | 0.314904 | 0.173625 | 14444.2 | 0.182657 | 4890 | 56.8689ms | 7376 |
| Glaze | 2(Loss) | true | 4097.87 | 1716.58 | 0.137935 | 0.524448 | 448.501 | 0.594736 | 80 | 175.527ms | 7376 |
| simdjson (reflection) | 3(Loss) | true | 520.956 | 13502.7 | 0.0538498 | 0.266396 | 1586.09 | 4.74234 | 30 | 1344.8ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13503.7 | 520.916 | 0.0985179 | 0.336475 | 84.2781 | 0.173777 | 320 | 54.3635ms | 7376 |
| Glaze | 2(Loss) | true | 4454.24 | 1579.24 | 0.0660603 | 0.137121 | 87.0695 | 0.546311 | 80 | 163.14ms | 7376 |
| simdjson (reflection) | 3(Loss) | true | 526.82 | 13352.4 | 0.10489 | 0.457687 | 959169 | 4.68994 | 4890 | 1370.5ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 5614.16 | 825.056 | 0.136077 | 0.0219634 | 201.676 | 0.426094 | 160 | 85.7808ms | 4857 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 5583.41 | 829.6 | 0.28866 | 0.236501 | 172.041 | 0.429133 | 30 | 84.5832ms | 4857 |
| simdjson (reflection) | 3(Loss) | true | 5017.02 | 923.256 | 0.0970546 | 0.0020309 | 128.469 | 0.478949 | 160 | 95.7027ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 4670.53 | 991.75 | 0.113526 | 0.126199 | 50.7051 | 0.514963 | 40 | 100.104ms | 4857 |
| Glaze | 5(Loss) | true | 2127.16 | 2177.55 | 0.0997754 | 0.197092 | 188.818 | 1.14956 | 40 | 222.35ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6023.11 | 769.038 | 0.0923084 | 0.0504131 | 40.315 | 0.396837 | 80 | 83.7135ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 5923.74 | 781.938 | 0.282061 | 0.0108865 | 23786.9 | 0.402768 | 4890 | 84.4294ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 5260.64 | 880.5 | 0.132396 | 0.178246 | 54.359 | 0.456192 | 40 | 93.0588ms | 4857 |
| simdjson (reflection) | 4(Loss) | true | 5204.56 | 889.987 | 0.21596 | 0.0968176 | 295.531 | 0.460953 | 80 | 95.8655ms | 4857 |
| Glaze | 5(Loss) | true | 2069.8 | 2237.9 | 0.155681 | 0.00446828 | 485.528 | 1.18035 | 40 | 215.099ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6368.12 | 1003.52 | 0.320186 | 0.0340351 | 412.974 | 0.378376 | 40 | 104.321ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 6308.56 | 1013 | 0.0558094 | 0.79602 | 25.5696 | 0.382316 | 80 | 102.75ms | 6701 |
| Jsonifier | 3(Loss) | true | 6297.84 | 1014.73 | 0.0632094 | 0.0838368 | 65.8233 | 0.382702 | 160 | 104.125ms | 6701 |
| simdjson (reflection) | 4(Loss) | true | 6205.12 | 1029.89 | 0.166177 | 0.104489 | 468.641 | 0.388479 | 160 | 106.757ms | 6701 |
| Glaze | 5(Loss) | true | 2453.89 | 2604.27 | 0.105117 | 0.0371048 | 224.823 | 0.998065 | 30 | 263.383ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6873.25 | 929.775 | 0.054465 | 0.0241935 | 41.0308 | 0.349506 | 160 | 100.554ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 6790.13 | 941.156 | 0.253673 | 0.17306 | 27872.8 | 0.35436 | 4890 | 99.2803ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 6553.8 | 975.094 | 0.0613145 | 0.117434 | 57.1924 | 0.367351 | 160 | 102.458ms | 6701 |
| simdjson (reflection) | 4(Loss) | true | 6535.33 | 977.85 | 0.123843 | 0.282983 | 234.644 | 0.368488 | 160 | 104.796ms | 6701 |
| Glaze | 5(Loss) | true | 2594.21 | 2463.4 | 0.0792668 | 0.0433193 | 114.386 | 0.943983 | 30 | 254.941ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2572.98 | 626.769 | 0.0809104 | 0.776705 | 41.1474 | 0.920365 | 160 | 67.2266ms | 1691 |
| simdjson (reflection) | 2(Loss) | true | 2019.92 | 798.378 | 0.0840277 | 0.328881 | 144.016 | 1.18548 | 320 | 82.2881ms | 1691 |
| Glaze | 3(Loss) | true | 1940.1 | 831.225 | 0.102569 | 0.186125 | 58.1513 | 1.23501 | 80 | 86.6551ms | 1691 |
| Jsonifier (two-stage) | 4(Loss) | true | 1894.05 | 851.434 | 0.0711181 | 0.0421904 | 117.331 | 1.26751 | 320 | 88.1505ms | 1691 |
| simdjson (ondemand) | 5(Loss) | true | 1734.54 | 929.733 | 0.164857 | 0.0716538 | 70.4782 | 1.38376 | 30 | 98.7452ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3279.42 | 491.753 | 0.0460755 | 0.342422 | 32.856 | 0.71374 | 640 | 56.0123ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 2563.42 | 629.106 | 0.0783935 | 0.205227 | 77.8319 | 0.924013 | 320 | 69.8179ms | 1691 |
| Glaze | 3(Loss) | true | 2325.27 | 693.539 | 0.0427912 | 0.0425624 | 56.3678 | 1.02223 | 640 | 77.4422ms | 1691 |
| simdjson (reflection) | 4(Loss) | true | 2291.28 | 703.825 | 0.206139 | 0.12889 | 84.1994 | 1.0412 | 40 | 78.3903ms | 1691 |
| simdjson (ondemand) | 5(Loss) | true | 2222.67 | 725.553 | 0.0588215 | 0.258186 | 58.2856 | 1.07041 | 320 | 81.8524ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14206.8 | 133.988 | 0.161612 | 0.0303108 | 30.0092 | 0.141305 | 640 | 15.6519ms | 1996 |
| simdjson (reflection) | 2(Loss) | true | 11813.8 | 161.128 | 0.136718 | 0.0485098 | 15.529 | 0.176746 | 320 | 18.7021ms | 1996 |
| Glaze | 3(Loss) | true | 6086.45 | 312.749 | 0.0875017 | 0.0752466 | 95.8597 | 0.373163 | 1280 | 34.0013ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17193.9 | 110.71 | 0.0854268 | 0.0782682 | 11.4492 | 0.111116 | 1280 | 13.4727ms | 1996 |
| simdjson (reflection) | 2(Loss) | true | 15241.9 | 124.888 | 0.112559 | 0.202465 | 25.294 | 0.129346 | 1280 | 14.8919ms | 1996 |
| Glaze | 3(Loss) | true | 6914.2 | 275.308 | 0.0789003 | 0.0618243 | 30.1977 | 0.324957 | 640 | 30.2202ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2534 | 812.167 | 0.169265 | 0.00820782 | 56.6954 | 0.946864 | 30 | 83.2819ms | 2158 |
| simdjson (reflection) | 2(Loss) | true | 2501.2 | 822.818 | 0.334277 | 0.047499 | 19366.9 | 0.958476 | 2560 | 84.8164ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 2277.65 | 903.575 | 0.0822786 | 0.0262914 | 88.4346 | 1.05552 | 160 | 96.009ms | 2158 |
| Jsonifier (two-stage) | 4(Loss) | true | 2198.25 | 936.212 | 0.138053 | 0.181254 | 267.275 | 1.09489 | 160 | 97.176ms | 2158 |
| Glaze | 5(Loss) | true | 2067.33 | 995.5 | 0.162884 | 0.167701 | 78.8793 | 1.1666 | 30 | 102.399ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3492.5 | 589.272 | 0.0451079 | 0.28826 | 45.2186 | 0.678066 | 640 | 66.476ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 2861.6 | 719.188 | 0.132998 | 0.319082 | 73.1922 | 0.833961 | 80 | 82.8136ms | 2158 |
| simdjson (reflection) | 3(Loss) | true | 2727.58 | 754.525 | 0.148064 | 1.00371 | 99.8475 | 0.876315 | 80 | 84.8361ms | 2158 |
| Jsonifier (two-stage) | 4(Loss) | true | 2698.94 | 762.533 | 0.248962 | 0.439059 | 108.12 | 0.884291 | 30 | 84.1408ms | 2158 |
| Glaze | 5(Loss) | true | 2572.28 | 800.079 | 0.253281 | 0.00402512 | 20080.7 | 0.931614 | 4890 | 87.026ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16625.2 | 164.403 | 0.172343 | 0.0247167 | 25.6896 | 0.125676 | 320 | 19.2121ms | 2866 |
| Glaze | 2(Loss) | true | 4094.88 | 667.475 | 0.250004 | 0.016233 | 111.384 | 0.580984 | 40 | 70.5949ms | 2866 |
| simdjson (reflection) | 3(Loss) | true | 611.398 | 4470.46 | 0.0584045 | 0.124273 | 545.366 | 4.02449 | 80 | 453.924ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17750.1 | 153.984 | 0.0923234 | 0.229344 | 25.8692 | 0.115581 | 1280 | 18.1757ms | 2866 |
| Glaze | 2(Loss) | true | 5262.28 | 519.4 | 0.149157 | 0.265431 | 48.0152 | 0.446973 | 80 | 54.2845ms | 2866 |
| simdjson (reflection) | 3(Loss) | true | 611.719 | 4468.11 | 0.056447 | 0.285891 | 508.886 | 4.02299 | 80 | 441ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6816.35 | 236.588 | 0.0605048 | 0.160743 | 26.2285 | 0.319484 | 1280 | 26.1699ms | 1691 |
| Jsonifier | 2(Loss) | true | 6642.3 | 242.787 | 0.0571123 | 0.0415274 | 24.6105 | 0.333288 | 1280 | 26.8609ms | 1691 |
| simdjson (reflection) | 3(Loss) | true | 5708.53 | 282.501 | 0.125205 | 0.502166 | 160.138 | 0.394386 | 1280 | 31.3634ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 5487.35 | 293.887 | 0.153748 | 0.0979223 | 32.6665 | 0.41124 | 160 | 31.8894ms | 1691 |
| Glaze | 5(Loss) | true | 3688.12 | 437.259 | 0.0881609 | 0.0435764 | 47.5532 | 0.631601 | 320 | 46.3473ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7397.86 | 217.991 | 0.109676 | 0.0759204 | 18.2914 | 0.292394 | 320 | 24.659ms | 1691 |
| Jsonifier | 2(Loss) | true | 6909.72 | 233.391 | 0.118561 | 0.0736969 | 24.5021 | 0.319262 | 320 | 26.2026ms | 1691 |
| simdjson (reflection) | 3(Loss) | true | 5997.96 | 268.869 | 0.244123 | 0.338237 | 137.864 | 0.372069 | 320 | 30.203ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 5861.03 | 275.15 | 0.0831212 | 0.368887 | 33.4767 | 0.382491 | 640 | 30.9941ms | 1691 |
| Glaze | 5(Loss) | true | 4072.38 | 396 | 0.239107 | 0.235136 | 26.8966 | 0.56781 | 30 | 42.7909ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 8043.2 | 255.872 | 0.0857801 | 0.0671272 | 30.8318 | 0.275921 | 640 | 28.1975ms | 2158 |
| Jsonifier | 2(Loss) | true | 7178.04 | 286.712 | 0.0497216 | 0.159112 | 26.013 | 0.31388 | 1280 | 31.2207ms | 2158 |
| simdjson (reflection) | 3(Loss) | true | 6761.04 | 304.395 | 0.0998893 | 0.0200152 | 59.169 | 0.333715 | 640 | 33.516ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 6569.14 | 313.288 | 0.132245 | 0.135842 | 27.464 | 0.345572 | 160 | 34.2537ms | 2158 |
| Glaze | 5(Loss) | true | 3840.14 | 535.925 | 0.15094 | 0.247849 | 52.3487 | 0.613647 | 80 | 55.2031ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 8168.81 | 251.938 | 0.094276 | 0.0471569 | 18.0525 | 0.27122 | 320 | 27.9952ms | 2158 |
| Jsonifier | 2(Loss) | true | 7365.39 | 279.419 | 0.147358 | 0.0380109 | 27.1254 | 0.305283 | 160 | 31.05ms | 2158 |
| simdjson (reflection) | 3(Loss) | true | 7331.93 | 280.694 | 0.0563636 | 0.0795258 | 64.0772 | 0.306548 | 2560 | 31.2348ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 6946.6 | 296.264 | 0.0736983 | 0.0174012 | 30.5108 | 0.32508 | 640 | 32.7957ms | 2158 |
| Glaze | 5(Loss) | true | 4144.16 | 496.609 | 0.0836984 | 0.0094399 | 55.2858 | 0.56654 | 320 | 53.0685ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2543.68 | 1645.89 | 0.0360331 | 0.0307489 | 112.553 | 0.958178 | 320 | 168.757ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2138.37 | 1957.86 | 0.0492359 | 0.0392803 | 148.677 | 1.14289 | 160 | 199.909ms | 4390 |
| Glaze | 3(Loss) | true | 1808.79 | 2314.61 | 0.252084 | 0.033832 | 87153.9 | 1.35304 | 2560 | 235.641ms | 4390 |
| simdjson (reflection) | 4(Loss) | true | 1547.09 | 2706.13 | 0.0324059 | 0.118621 | 123.046 | 1.58536 | 160 | 273.636ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 1360.13 | 3078.1 | 0.147854 | 0.144236 | 828.503 | 1.80442 | 40 | 306.917ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2833.59 | 1477.5 | 0.0906753 | 0.176283 | 71.7949 | 0.858149 | 40 | 164.311ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2316.51 | 1807.3 | 0.0865588 | 0.011065 | 195.782 | 1.05316 | 80 | 198.231ms | 4390 |
| Glaze | 3(Loss) | true | 1898.2 | 2205.57 | 0.226605 | 0.695861 | 999.174 | 1.28755 | 40 | 235.824ms | 4390 |
| simdjson (reflection) | 4(Loss) | true | 1547.54 | 2705.35 | 0.0638252 | 0.0153992 | 119.259 | 1.58339 | 40 | 295.209ms | 4390 |
| simdjson (ondemand) | 5(Loss) | true | 1492.82 | 2804.51 | 0.150186 | 0.0579395 | 86752.7 | 1.6431 | 4890 | 294.634ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13890.1 | 301.412 | 0.0443741 | 0.044821 | 22.8976 | 0.163169 | 1280 | 32.7125ms | 4390 |
| simdjson (reflection) | 2(Loss) | true | 12279.1 | 340.956 | 0.0958436 | 0.0860806 | 17.0861 | 0.186449 | 160 | 37.8146ms | 4390 |
| Glaze | 3(Loss) | true | 3432.86 | 1219.58 | 0.0745445 | 0.126932 | 66.1209 | 0.704989 | 80 | 122.77ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14789.5 | 283.081 | 0.0715894 | 0.0132453 | 26.2845 | 0.152077 | 640 | 30.7905ms | 4390 |
| simdjson (reflection) | 2(Loss) | true | 12891.2 | 324.766 | 0.109661 | 0.108851 | 40.5875 | 0.17716 | 320 | 35.3933ms | 4390 |
| Glaze | 3(Loss) | true | 3998.31 | 1047.1 | 0.0318516 | 0.0519022 | 35.595 | 0.603888 | 320 | 108.004ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3782.03 | 2364.75 | 0.0673539 | 0.120375 | 101.474 | 0.64715 | 40 | 237.963ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 3455.08 | 2588.53 | 0.0585359 | 0.294664 | 183.67 | 0.709358 | 80 | 264.94ms | 9378 |
| simdjson (reflection) | 3(Loss) | true | 3046.66 | 2935.53 | 0.22088 | 0.113302 | 107629 | 0.805474 | 2560 | 307.748ms | 9378 |
| Glaze | 4(Loss) | true | 2694.09 | 3319.7 | 0.0934802 | 0.158398 | 288.907 | 0.911939 | 30 | 338.118ms | 9378 |
| simdjson (ondemand) | 5(Loss) | true | 2681.24 | 3335.6 | 0.183885 | 0.191502 | 1128.66 | 0.916553 | 30 | 329.888ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4239.31 | 2109.68 | 0.0708451 | 0.233201 | 89.3532 | 0.576583 | 40 | 223.907ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 3691.22 | 2422.93 | 0.0781048 | 0.292858 | 286.501 | 0.663468 | 80 | 255.781ms | 9378 |
| simdjson (reflection) | 3(Loss) | true | 3216.96 | 2780.12 | 0.051067 | 0.145166 | 80.625 | 0.761932 | 40 | 292.463ms | 9378 |
| simdjson (ondemand) STATISTICAL TIE | 4(Tie) | true | 2923.12 | 3059.6 | 0.136877 | 0.0172583 | 5612.27 | 0.839618 | 320 | 316.974ms | 9378 |
| Glaze STATISTICAL TIE | 4(Tie) | true | 2915.89 | 3067.18 | 0.0797922 | 0.389764 | 239.584 | 0.841912 | 40 | 330.12ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20545.9 | 534.767 | 0.292001 | 0.384974 | 73.1506 | 0.114406 | 30 | 54.7524ms | 11521 |
| Glaze | 2(Loss) | true | 5299.42 | 2073.3 | 0.043721 | 0.0572431 | 131.469 | 0.461409 | 160 | 213.972ms | 11521 |
| simdjson (reflection) | 3(Loss) | true | 599.372 | 18331.3 | 0.509751 | 0.0462791 | 698544 | 4.12484 | 80 | 1900.32ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 23885.7 | 459.994 | 0.0732593 | 0.0366987 | 18.1698 | 0.0979 | 160 | 48.5754ms | 11521 |
| Glaze | 2(Loss) | true | 6349.19 | 1730.5 | 0.0551193 | 0.164421 | 72.7848 | 0.383973 | 80 | 178.029ms | 11521 |
| simdjson (reflection) | 3(Loss) | true | 569.346 | 19298.1 | 0.245457 | 0.0990696 | 1.43602e+06 | 4.34238 | 640 | 1926.72ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3344.12 | 1251.94 | 0.0338892 | 0.103947 | 28.8011 | 0.724879 | 160 | 127.776ms | 4390 |
| simdjson (reflection) | 2(Loss) | true | 3078.86 | 1359.8 | 0.0500289 | 0.0929308 | 74.0478 | 0.788559 | 160 | 136.87ms | 4390 |
| simdjson (ondemand) | 3(Loss) | true | 2753.28 | 1520.6 | 0.0715279 | 0.00219207 | 35.4897 | 0.882453 | 30 | 156.912ms | 4390 |
| Jsonifier | 4(Loss) | true | 2742.07 | 1526.81 | 0.0371945 | 0.0768985 | 51.5998 | 0.886995 | 160 | 156.21ms | 4390 |
| Glaze | 5(Loss) | true | 2353.29 | 1779.05 | 0.17821 | 0.257062 | 49153.3 | 1.03629 | 4890 | 180.822ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3611.62 | 1159.21 | 0.0450213 | 0.0615019 | 21.7897 | 0.669832 | 80 | 121.076ms | 4390 |
| simdjson (reflection) | 2(Loss) | true | 3167.21 | 1321.87 | 0.418391 | 0.102055 | 39151.7 | 0.766366 | 1280 | 139.405ms | 4390 |
| simdjson (ondemand) | 3(Loss) | true | 2893.2 | 1447.06 | 0.0369638 | 0.288048 | 45.7767 | 0.84002 | 160 | 151.354ms | 4390 |
| Jsonifier | 4(Loss) | true | 2800.47 | 1494.97 | 0.085939 | 0.297992 | 66.025 | 0.868508 | 40 | 152.766ms | 4390 |
| Glaze | 5(Loss) | true | 2445.37 | 1712.06 | 0.0704132 | 0.276013 | 116.262 | 0.996734 | 80 | 178.117ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5941.38 | 1505.3 | 0.0684538 | 0.00221445 | 42.4718 | 0.409408 | 40 | 153.617ms | 9378 |
| simdjson (reflection) | 2(Loss) | true | 5559.13 | 1608.81 | 0.0307769 | 0.23139 | 39.2264 | 0.438172 | 160 | 166.175ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 4884.45 | 1831.03 | 0.0548409 | 0.151325 | 40.3327 | 0.499384 | 40 | 180.27ms | 9378 |
| Jsonifier | 4(Loss) | true | 4518.12 | 1979.49 | 0.0489324 | 0.0846895 | 150.113 | 0.540481 | 160 | 203.74ms | 9378 |
| Glaze | 5(Loss) | true | 3318.36 | 2695.18 | 0.0240258 | 0.223117 | 67.0887 | 0.738912 | 160 | 276.481ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6100.81 | 1465.96 | 0.0172253 | 0.0888132 | 40.8092 | 0.398638 | 640 | 153.273ms | 9378 |
| simdjson (reflection) | 2(Loss) | true | 5546.13 | 1612.58 | 0.0390768 | 0.0681674 | 31.7665 | 0.438868 | 80 | 166.693ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 5361.85 | 1668 | 0.0643988 | 0.0139869 | 46.1538 | 0.454324 | 40 | 174.264ms | 9378 |
| Jsonifier | 4(Loss) | true | 4411.51 | 2027.33 | 0.0918977 | 0.0710612 | 138.84 | 0.5533 | 40 | 205.643ms | 9378 |
| Glaze | 5(Loss) | true | 3403.39 | 2627.84 | 0.0414682 | 0.0423173 | 94.9986 | 0.719854 | 80 | 270.986ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2492.65 | 1786.33 | 0.130345 | 0.130792 | 162.644 | 0.978397 | 30 | 180.301ms | 4669 |
| Jsonifier | 2(Loss) | true | 1897.37 | 2346.78 | 0.126236 | 0.0956125 | 351.051 | 1.28955 | 40 | 156.512ms | 4669 |
| Glaze | 3(Loss) | true | 1644.79 | 2707.16 | 0.0544314 | 0.00415582 | 173.707 | 1.4909 | 80 | 276.929ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 1622.84 | 2743.77 | 0.133891 | 0.0851136 | 404.875 | 1.51133 | 30 | 283.622ms | 4669 |
| simdjson (ondemand) | 5(Loss) | true | 1304.31 | 3413.85 | 0.0716407 | 0.197135 | 239.259 | 1.88288 | 40 | 341.062ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3110.73 | 1431.4 | 0.0692228 | 0.10957 | 39.2718 | 0.780976 | 40 | 149.607ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 2662.28 | 1672.52 | 0.0302849 | 0.52007 | 82.1 | 0.914843 | 320 | 179.599ms | 4669 |
| Glaze | 3(Loss) | true | 1755.94 | 2535.8 | 0.132008 | 0 | 336.166 | 1.39456 | 30 | 259.393ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 1643.57 | 2709.18 | 0.070326 | 0.00461374 | 290.399 | 1.49106 | 80 | 283.966ms | 4669 |
| simdjson (ondemand) | 5(Loss) | true | 1376.45 | 3234.93 | 0.0833553 | 0.19694 | 290.84 | 1.78454 | 40 | 323.857ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16390.9 | 271.658 | 0.0759779 | 0.0706962 | 27.2646 | 0.136842 | 640 | 29.724ms | 4669 |
| simdjson (reflection) | 2(Loss) | true | 10706.5 | 415.887 | 0.141154 | 0.00300571 | 27.5695 | 0.215975 | 80 | 44.0012ms | 4669 |
| Glaze | 3(Loss) | true | 1932.35 | 2304.3 | 0.141277 | 0.0422943 | 847.833 | 1.26594 | 80 | 230.218ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16680.7 | 266.938 | 0.0597684 | 0.0494369 | 32.5818 | 0.133301 | 1280 | 29.1576ms | 4669 |
| simdjson (reflection) | 2(Loss) | true | 12748.5 | 349.273 | 0.0723531 | 0.226297 | 40.8719 | 0.179378 | 640 | 38.296ms | 4669 |
| Glaze | 3(Loss) | true | 2196.63 | 2027.06 | 0.154797 | 0.262767 | 787.68 | 1.11306 | 80 | 213.796ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3988.59 | 1896.54 | 0.0302901 | 0.0827847 | 105.603 | 0.612464 | 320 | 193.89ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 3854.39 | 1962.58 | 0.0404577 | 0.110383 | 100.874 | 0.633841 | 160 | 198.524ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 2685.73 | 2816.57 | 0.116015 | 0.0236639 | 320.323 | 0.913313 | 30 | 286.048ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 2219.38 | 3408.4 | 0.0740728 | 0.295451 | 254.964 | 1.10707 | 40 | 366.38ms | 7932 |
| Glaze | 5(Loss) | true | 2128.92 | 3553.22 | 0.243936 | 0.116271 | 192325 | 1.15409 | 2560 | 356.543ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3987.85 | 1896.9 | 0.0936702 | 0.0720993 | 94.7138 | 0.611964 | 30 | 193.234ms | 7932 |
| Jsonifier | 2(Loss) | true | 3935.26 | 1922.25 | 0.0468466 | 0.636092 | 64.8734 | 0.620394 | 80 | 191.973ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 2769.71 | 2731.17 | 0.0438176 | 0.121662 | 229.147 | 0.885299 | 160 | 288.395ms | 7932 |
| Glaze | 4(Loss) | true | 2389.03 | 3166.36 | 0.0484476 | 0.027232 | 188.259 | 1.02775 | 80 | 324.678ms | 7932 |
| simdjson (ondemand) | 5(Loss) | true | 2347.89 | 3221.85 | 0.0745059 | 0.000517304 | 230.49 | 1.04618 | 40 | 320.21ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14082.9 | 626.328 | 0.0754737 | 0.217562 | 71.5064 | 0.168563 | 320 | 64.9253ms | 9249 |
| Glaze | 2(Loss) | true | 3422.26 | 2577.4 | 0.217366 | 0.0465369 | 1255.48 | 0.716394 | 40 | 264.529ms | 9249 |
| simdjson (reflection) | 3(Loss) | true | 527.366 | 16725.7 | 0.424665 | 0.279092 | 807197 | 4.68691 | 160 | 1583.2ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16125.7 | 546.987 | 0.105152 | 0.202974 | 52.9307 | 0.146458 | 160 | 57.4415ms | 9249 |
| Glaze | 2(Loss) | true | 3795.41 | 2324 | 0.22675 | 0.0925818 | 71089.3 | 0.645116 | 2560 | 234.147ms | 9249 |
| simdjson (reflection) | 3(Loss) | true | 521.039 | 16928.7 | 0.052734 | 0.367935 | 3187.79 | 4.74382 | 40 | 1611.08ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8455.88 | 526.581 | 0.0641156 | 0.018994 | 36.4761 | 0.279121 | 320 | 54.121ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 7631.36 | 583.475 | 0.128666 | 0.150189 | 45.088 | 0.310211 | 80 | 61.1677ms | 4669 |
| simdjson (reflection) | 3(Loss) | true | 5848.19 | 761.381 | 0.0651605 | 0.159815 | 78.7633 | 0.409252 | 320 | 78.4592ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 5747.65 | 774.7 | 0.124894 | 0.0644995 | 37.4462 | 0.416647 | 40 | 80.1503ms | 4669 |
| Glaze | 5(Loss) | true | 3347.9 | 1330 | 0.116257 | 0 | 71.7241 | 0.724459 | 30 | 135.766ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8960.18 | 496.944 | 0.0937905 | 0.0616647 | 34.7578 | 0.261797 | 160 | 53.2989ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 7760.62 | 573.756 | 0.066447 | 0.1899 | 46.5109 | 0.304545 | 320 | 60.5565ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 6152.93 | 723.672 | 0.0451142 | 0.0504981 | 34.1083 | 0.387987 | 320 | 75.9718ms | 4669 |
| simdjson (reflection) | 4(Loss) | true | 6032.66 | 738.1 | 0.0883176 | 0.0983217 | 67.9899 | 0.396343 | 160 | 77.0775ms | 4669 |
| Glaze | 5(Loss) | true | 3531.56 | 1260.83 | 0.111965 | 0.0739146 | 318.858 | 0.686831 | 160 | 129.758ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10592.3 | 714.156 | 0.0682348 | 0.273176 | 37.9943 | 0.224946 | 160 | 74.7117ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 9814.05 | 770.788 | 0.0716831 | 0.0145976 | 24.4226 | 0.242927 | 80 | 80.3583ms | 7932 |
| simdjson (reflection) | 3(Loss) | true | 8259.98 | 915.806 | 0.062231 | 0.0471118 | 51.9685 | 0.291308 | 160 | 94.3493ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 8082.78 | 935.884 | 0.037028 | 0.0437229 | 38.4286 | 0.297767 | 320 | 99.3501ms | 7932 |
| Glaze | 5(Loss) | true | 4516.75 | 1674.78 | 0.0890906 | 0.0651404 | 89.0506 | 0.539917 | 40 | 172.422ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10983.1 | 688.747 | 0.0491219 | 0.0521509 | 36.6285 | 0.216803 | 320 | 72.3024ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 9775.13 | 773.856 | 0.0638023 | 0.00726826 | 39.0044 | 0.244294 | 160 | 78.6802ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 8480.43 | 892 | 0.143225 | 0.115979 | 48.9655 | 0.28298 | 30 | 91.0776ms | 7932 |
| simdjson (reflection) | 4(Loss) | true | 8352.77 | 905.633 | 0.148095 | 0.00736079 | 53.9644 | 0.287662 | 30 | 95.4586ms | 7932 |
| Glaze | 5(Loss) | true | 4624.51 | 1635.75 | 0.0472082 | 0.0458295 | 95.4088 | 0.527017 | 160 | 166.923ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1036.21 | 4237.3 | 0.186445 | 0.00876625 | 159779 | 2.37333 | 2560 | 428.965ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 898.393 | 4887.3 | 0.124103 | 0.157116 | 1471.5 | 2.74047 | 40 | 483.489ms | 4604 |
| Glaze | 3(Loss) | true | 690.379 | 6359.87 | 0.128751 | 0.0209604 | 2011.5 | 3.57148 | 30 | 643.554ms | 4604 |
| simdjson (reflection) | 4(Loss) | true | 681.886 | 6439.08 | 0.154187 | 0.15252 | 482008 | 3.61533 | 4890 | 659.524ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 588.56 | 7460.1 | 0.102072 | 0.0992675 | 283538 | 4.19109 | 4890 | 744.259ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1245.5 | 3525.28 | 0.591099 | 0.298561 | 138949 | 1.97328 | 320 | 438.051ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 1101.13 | 3987.47 | 0.084651 | 0.00480649 | 455.743 | 2.23319 | 40 | 475.049ms | 4604 |
| Glaze | 3(Loss) | true | 788.683 | 5567.15 | 0.104369 | 0.013674 | 165090 | 3.12463 | 4890 | 629.105ms | 4604 |
| simdjson (reflection) | 4(Loss) | true | 748.82 | 5863.51 | 0.162055 | 0.0731146 | 441521 | 3.2903 | 4890 | 665.908ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 619.967 | 7082.18 | 0.109488 | 0.100504 | 2405.07 | 3.97777 | 40 | 791.906ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2571.22 | 1824.1 | 0.0736611 | 0.0969453 | 54.1621 | 0.948414 | 30 | 186.35ms | 4918 |
| simdjson (reflection) | 2(Loss) | true | 1482.93 | 3162.77 | 0.0380106 | 0 | 43.3575 | 1.65471 | 30 | 324.219ms | 4918 |
| Glaze | 3(Loss) | true | 1001.02 | 4386.26 | 0.129725 | 0.00184415 | 158324 | 2.45794 | 4890 | 442.007ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2708.79 | 1731.46 | 0.0310811 | 0.0122744 | 46.3382 | 0.899446 | 160 | 176.843ms | 4918 |
| simdjson (reflection) | 2(Loss) | true | 1492.53 | 3142.43 | 0.0335906 | 0.0127306 | 33.4264 | 1.6445 | 30 | 318.728ms | 4918 |
| Glaze | 3(Loss) | true | 1073.81 | 4088.9 | 0.0637193 | 0.00244571 | 271.528 | 2.28968 | 40 | 416.692ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2989.61 | 5820.09 | 0.234516 | 0.0595814 | 238460 | 0.824278 | 1280 | 585.049ms | 18245 |
| Jsonifier | 2(Loss) | true | 2748.08 | 6331.61 | 0.0619489 | 0.104545 | 1230.8 | 0.897098 | 80 | 637.489ms | 18245 |
| simdjson (reflection) | 3(Loss) | true | 2434.52 | 7147.1 | 0.0962041 | 0.13076 | 1418.3 | 1.01315 | 30 | 718.857ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 2139.79 | 8131.53 | 0.0718284 | 0.036907 | 1023.43 | 1.15329 | 30 | 821.912ms | 18245 |
| Glaze | 5(Loss) | true | 1837.35 | 9470.03 | 0.151536 | 0.0899087 | 1.00703e+06 | 1.34362 | 4890 | 951.274ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3479.65 | 5000.44 | 0.23141 | 0.0854874 | 171392 | 0.707522 | 1280 | 578.894ms | 18245 |
| Jsonifier | 2(Loss) | true | 3124.68 | 5568.5 | 0.0921491 | 0.00239448 | 789.914 | 0.78843 | 30 | 632.224ms | 18245 |
| simdjson (reflection) | 3(Loss) | true | 2692.86 | 6461.45 | 0.115726 | 0.21437 | 273420 | 0.915519 | 4890 | 729.033ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 2239.62 | 7769.08 | 0.0925382 | 0.0807425 | 252749 | 1.10162 | 4890 | 869.654ms | 18245 |
| Glaze | 5(Loss) | true | 1983.59 | 8771.87 | 0.0713166 | 0.27015 | 1174.05 | 1.24439 | 30 | 954.113ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8260.85 | 2873.78 | 0.0398511 | 0.054836 | 209.848 | 0.29686 | 160 | 292.917ms | 24893 |
| Glaze | 2(Loss) | true | 3414.44 | 6865.07 | 0.0615166 | 0.246415 | 713.404 | 0.722323 | 40 | 721.957ms | 24579 |
| simdjson (reflection) | 3(Loss) | true | 544.562 | 43594.3 | 0.0738669 | 0.114932 | 2.6546e+06 | 4.54364 | 2560 | 4371.53ms | 24893 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8348.8 | 2843.5 | 0.0776232 | 0.0737981 | 194.872 | 0.293781 | 40 | 288.974ms | 24893 |
| Glaze | 2(Loss) | true | 3878.68 | 6043.38 | 0.143889 | 0.110438 | 193579 | 0.635465 | 2560 | 607.682ms | 24579 |
| simdjson (reflection) | 3(Loss) | true | 550.574 | 43118.3 | 0.0840047 | 0.22086 | 1.67934e+06 | 4.49401 | 1280 | 4354.63ms | 24893 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13562.1 | 323.75 | 0.23166 | 0.118264 | 22.5 | 0.16742 | 40 | 35.1786ms | 4604 |
| Glaze | 2(Loss) | true | 6369.05 | 689.383 | 0.0373623 | 0.0459892 | 42.4589 | 0.37359 | 640 | 72.3095ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 6052.54 | 725.433 | 0.128276 | 0.0505701 | 25.9782 | 0.393962 | 30 | 76.0287ms | 4604 |
| simdjson (reflection) | 4(Loss) | true | 4773.85 | 919.744 | 0.235357 | 0.343319 | 22913.8 | 0.503304 | 4890 | 95.047ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 4722.72 | 929.7 | 0.14679 | 0.0716563 | 55.8724 | 0.508427 | 30 | 96.7983ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14472.9 | 303.375 | 0.063715 | 0.00926985 | 23.9124 | 0.155851 | 640 | 33.5735ms | 4604 |
| Glaze | 2(Loss) | true | 6498.51 | 675.65 | 0.0983769 | 0.0962963 | 35.3443 | 0.365356 | 80 | 71.1871ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 6160.19 | 712.756 | 0.0600311 | 0.0991855 | 29.2924 | 0.386295 | 160 | 74.3622ms | 4604 |
| simdjson (reflection) | 4(Loss) | true | 4800.14 | 914.706 | 0.160924 | 0.269169 | 693.355 | 0.500471 | 320 | 94.2331ms | 4604 |
| simdjson (ondemand) | 5(Loss) | true | 4782.35 | 918.109 | 0.0737739 | 0.0425648 | 146.806 | 0.502289 | 320 | 95.0665ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 24280 | 716.63 | 0.678626 | 0.0217253 | 115654 | 0.0981532 | 4890 | 74.1293ms | 18245 |
| Jsonifier (two-stage) | 2(Loss) | true | 14147.7 | 1229.87 | 0.143967 | 0.0542358 | 94.0506 | 0.171092 | 30 | 126.569ms | 18245 |
| Glaze | 3(Loss) | true | 12487.3 | 1393.4 | 0.0829835 | 0.193396 | 40.1103 | 0.19451 | 30 | 167.658ms | 18245 |
| simdjson (reflection) | 4(Loss) | true | 10718.2 | 1623.38 | 0.136537 | 0.00192503 | 786.074 | 0.227193 | 160 | 166.386ms | 18245 |
| simdjson (ondemand) | 5(Loss) | true | 10652.4 | 1633.41 | 0.0930939 | 0.20391 | 184.98 | 0.228553 | 80 | 172.478ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 25074.9 | 693.913 | 0.121121 | 0.12445 | 56.5112 | 0.0948657 | 80 | 101.912ms | 18245 |
| Jsonifier (two-stage) | 2(Loss) | true | 14238.5 | 1222.03 | 0.0428203 | 0.0460514 | 43.8107 | 0.170057 | 160 | 125.337ms | 18245 |
| Glaze | 3(Loss) | true | 12668.7 | 1373.45 | 0.057763 | 0.173222 | 50.3519 | 0.19152 | 80 | 140.814ms | 18245 |
| simdjson (reflection) | 4(Loss) | true | 10877.8 | 1599.58 | 0.0894734 | 0.181627 | 655.461 | 0.22382 | 320 | 164.199ms | 18245 |
| simdjson (ondemand) | 5(Loss) | true | 10664.9 | 1631.5 | 0.114716 | 0.0408455 | 105.086 | 0.228189 | 30 | 166.242ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1324.23 | 877.894 | 0.0562752 | 0.022065 | 39.0515 | 1.81102 | 160 | 91.0944ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1217.65 | 954.733 | 0.101306 | 0.0349016 | 28.0644 | 1.97222 | 30 | 97.9849ms | 1219 |
| Glaze | 3(Loss) | true | 840.239 | 1383.57 | 0.0785364 | 0.208682 | 188.913 | 2.88905 | 160 | 143.113ms | 1219 |
| simdjson (reflection) | 4(Loss) | true | 798.636 | 1455.64 | 0.0737871 | 0.107886 | 184.583 | 3.04356 | 160 | 154.992ms | 1219 |
| simdjson (ondemand) | 5(Loss) | true | 796.875 | 1458.86 | 0.0490404 | 0.00749786 | 163.789 | 3.04966 | 320 | 150.292ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1487.11 | 781.737 | 0.0610845 | 0.121377 | 36.4841 | 1.60702 | 160 | 87.8519ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1375.77 | 845 | 0.0635068 | 0.296736 | 23.038 | 1.73959 | 80 | 92.6377ms | 1219 |
| Glaze | 3(Loss) | true | 1084.62 | 1071.83 | 0.0708543 | 0.216804 | 92.2795 | 2.22588 | 160 | 119.629ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 1045.25 | 1112.2 | 0.0612521 | 0.0311785 | 148.51 | 2.31243 | 320 | 126.858ms | 1219 |
| simdjson (reflection) | 5(Loss) | true | 920.542 | 1262.88 | 0.173326 | 0.210056 | 191.651 | 2.63142 | 40 | 149.847ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1750.06 | 681.719 | 0.0835965 | 0.0449434 | 51.9644 | 1.3589 | 160 | 71.0098ms | 1251 |
| simdjson (reflection) | 2(Loss) | true | 1323.66 | 901.325 | 0.0808676 | 0.00462261 | 21.2506 | 1.81427 | 40 | 92.1825ms | 1251 |
| Glaze | 3(Loss) | true | 1027.14 | 1096.53 | 0.0395714 | 0.0108308 | 30.1248 | 2.35075 | 160 | 113.157ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1800.15 | 662.747 | 0.0496357 | 0.0843313 | 34.6285 | 1.32007 | 320 | 69.6629ms | 1251 |
| simdjson (reflection) | 2(Loss) | true | 1365.09 | 873.967 | 0.107292 | 0.0763388 | 26.3782 | 1.75683 | 30 | 91.6714ms | 1251 |
| Glaze | 3(Loss) | true | 1077.86 | 1044.93 | 0.0842246 | 0.0031901 | 23.2368 | 2.23449 | 30 | 108.164ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2047.86 | 1004.5 | 0.0458657 | 0.312609 | 33.9623 | 1.17545 | 160 | 103.366ms | 2157 |
| Jsonifier | 2(Loss) | true | 1694.69 | 1213.83 | 0.0453088 | 0.732098 | 96.7907 | 1.42872 | 320 | 125.035ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1377.21 | 1493.66 | 0.0506649 | 0.152287 | 183.26 | 1.76519 | 320 | 152.708ms | 2157 |
| simdjson (reflection) | 4(Loss) | true | 1328.99 | 1547.85 | 0.106323 | 0.333755 | 108.336 | 1.82974 | 40 | 156.881ms | 2157 |
| Glaze | 5(Loss) | true | 1289.56 | 1595.17 | 0.138129 | 0.0558665 | 194.199 | 1.88755 | 40 | 163.922ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2293.65 | 896.856 | 0.0553531 | 0.0271857 | 39.432 | 1.04764 | 160 | 98.2872ms | 2157 |
| Jsonifier | 2(Loss) | true | 1964.86 | 1046.93 | 0.112266 | 0.168463 | 41.4437 | 1.22661 | 30 | 117.04ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1739.26 | 1182.73 | 0.149825 | 0.205316 | 94.2023 | 1.39057 | 30 | 132.915ms | 2157 |
| Glaze | 4(Loss) | true | 1582.08 | 1300.23 | 0.117463 | 0.466956 | 69.9782 | 1.5336 | 30 | 145.436ms | 2157 |
| simdjson (reflection) | 5(Loss) | true | 1527.83 | 1346.4 | 0.201149 | 0.250676 | 220.041 | 1.58628 | 30 | 149.265ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3254.81 | 751.85 | 0.148135 | 0.0332403 | 49.6179 | 0.733544 | 40 | 79.2869ms | 2566 |
| Glaze | 2(Loss) | true | 1838.06 | 1300.75 | 0.0787652 | 0.0448258 | 41.9872 | 1.31966 | 40 | 133.797ms | 2507 |
| simdjson (reflection) | 3(Loss) | true | 296.055 | 8265.79 | 0.187295 | 0.166426 | 306782 | 8.33529 | 1280 | 832.622ms | 2566 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3337.03 | 733.325 | 0.142636 | 0.295717 | 43.7635 | 0.714302 | 40 | 75.9964ms | 2566 |
| Glaze | 2(Loss) | true | 1967.87 | 1214.95 | 0.101325 | 0.0906208 | 121.238 | 1.2307 | 80 | 124.195ms | 2507 |
| simdjson (reflection) | 3(Loss) | true | 304.905 | 8025.88 | 0.301902 | 0.30205 | 187874 | 8.09256 | 320 | 803.733ms | 2566 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3613.21 | 321.744 | 0.0811086 | 0.04081 | 10.8962 | 0.629086 | 160 | 35.0029ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 3351.53 | 346.866 | 0.0973655 | 0.00991116 | 36.4991 | 0.681447 | 320 | 37.3539ms | 1219 |
| Glaze | 3(Loss) | true | 3068.78 | 378.825 | 0.187586 | 0.156429 | 20.1994 | 0.747539 | 40 | 40.155ms | 1219 |
| simdjson (reflection) | 4(Loss) | true | 2828.6 | 410.991 | 0.0712078 | 0.0601044 | 27.4074 | 0.817153 | 320 | 45.1429ms | 1219 |
| simdjson (ondemand) | 5(Loss) | true | 2606.76 | 445.967 | 0.205535 | 0.156716 | 25.2057 | 0.892234 | 30 | 47.4323ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3689.38 | 315.102 | 0.0767334 | 0.216227 | 37.4153 | 0.614019 | 640 | 34.4542ms | 1219 |
| Glaze | 2(Loss) | true | 3611.92 | 321.859 | 0.083362 | 0.00097093 | 23.0366 | 0.627259 | 320 | 34.7181ms | 1219 |
| Jsonifier (two-stage) | 3(Loss) | true | 3461.62 | 335.833 | 0.280888 | 0.00992457 | 26.6954 | 0.65901 | 30 | 36.473ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 2795.76 | 415.819 | 0.115261 | 0.220463 | 36.7531 | 0.827497 | 160 | 43.2784ms | 1219 |
| simdjson (reflection) | 5(Loss) | true | 2780.84 | 418.05 | 0.117302 | 0.623997 | 19.238 | 0.831245 | 80 | 43.7966ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 5291.94 | 388.719 | 0.118877 | 0.155718 | 34.1657 | 0.435993 | 160 | 41.5663ms | 2157 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 5287.86 | 389.019 | 0.100375 | 0.0176758 | 24.3959 | 0.434127 | 160 | 41.5296ms | 2157 |
| simdjson (reflection) | 3(Loss) | true | 4627.32 | 444.55 | 0.1252 | 0.0844262 | 24.7823 | 0.502915 | 80 | 48.7585ms | 2157 |
| Glaze | 4(Loss) | true | 4516.42 | 455.466 | 0.0535621 | 0.0356651 | 38.0896 | 0.515632 | 640 | 48.5787ms | 2157 |
| simdjson (ondemand) | 5(Loss) | true | 4267.79 | 482 | 0.160397 | 0.13157 | 17.931 | 0.547211 | 30 | 51.1251ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5419.06 | 379.6 | 0.190134 | 0.0087804 | 15.6276 | 0.423459 | 30 | 40.8124ms | 2157 |
| Jsonifier | 2(Loss) | true | 5392.34 | 381.481 | 0.0803961 | 0.00983107 | 30.1 | 0.426537 | 320 | 41.2084ms | 2157 |
| Glaze | 3(Loss) | true | 4964.06 | 414.394 | 0.0500141 | 0.0339236 | 27.491 | 0.466519 | 640 | 44.2272ms | 2157 |
| simdjson (reflection) | 4(Loss) | true | 4678.63 | 439.675 | 0.136607 | 0.161364 | 14.4301 | 0.495677 | 40 | 48.0215ms | 2157 |
| simdjson (ondemand) | 5(Loss) | true | 4410.07 | 466.45 | 0.133421 | 0.381987 | 30.9848 | 0.528831 | 80 | 48.1234ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3188.73 | 1031.81 | 0.090829 | 0.105286 | 140.531 | 0.755679 | 160 | 106.106ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 2579.67 | 1275.42 | 0.129148 | 0.137398 | 217.058 | 0.940388 | 80 | 135.918ms | 3450 |
| simdjson (reflection) | 3(Loss) | true | 2305.98 | 1426.8 | 0.283679 | 0.114344 | 491.476 | 1.05329 | 30 | 146.368ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 2095.04 | 1570.46 | 0.197756 | 0.00716298 | 771.619 | 1.16167 | 80 | 200.51ms | 3450 |
| Glaze | 5(Loss) | true | 1793.04 | 1834.97 | 0.251737 | 0.03371 | 54624.9 | 1.36058 | 2560 | 186.653ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3597.05 | 914.688 | 0.0641157 | 0.355412 | 110.059 | 0.668106 | 320 | 103.019ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 2877.4 | 1143.46 | 0.0742617 | 0.0224152 | 230.738 | 0.839083 | 320 | 127.058ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 2554.04 | 1288.23 | 0.205268 | 0.220703 | 34192.9 | 0.94907 | 4890 | 140.994ms | 3450 |
| simdjson (reflection) | 4(Loss) | true | 2537.37 | 1296.69 | 0.111454 | 0.233703 | 334.178 | 0.955522 | 160 | 145.042ms | 3450 |
| Glaze | 5(Loss) | true | 2059.1 | 1597.87 | 0.207956 | 0.211684 | 53992.9 | 1.18201 | 4890 | 171.614ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17887.9 | 183.933 | 0.665574 | 1.63934 | 44.9609 | 0.118551 | 30 | 29.1777ms | 3450 |
| simdjson (reflection) | 2(Loss) | true | 15215 | 216.245 | 0.0607745 | 0.321944 | 44.2157 | 0.142589 | 2560 | 24.3893ms | 3450 |
| Glaze | 3(Loss) | true | 6117.13 | 537.862 | 0.129156 | 0.0348724 | 77.2137 | 0.384989 | 160 | 57.1471ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19261.2 | 170.819 | 0.22536 | 0.18695 | 47.4216 | 0.108582 | 320 | 19.6498ms | 3450 |
| simdjson (reflection) | 2(Loss) | true | 17050.8 | 192.963 | 0.0839428 | 0.301726 | 33.5835 | 0.125053 | 1280 | 21.8955ms | 3450 |
| Glaze | 3(Loss) | true | 7376.77 | 446.019 | 0.0777125 | 0.190939 | 38.4448 | 0.31518 | 320 | 47.8902ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3326.29 | 1238.87 | 0.146594 | 0.134351 | 98.9471 | 0.728635 | 30 | 126.983ms | 4321 |
| simdjson (reflection) | 2(Loss) | true | 2793.25 | 1475.28 | 0.0974789 | 0.492804 | 330.895 | 0.870289 | 160 | 151.436ms | 4321 |
| Jsonifier (two-stage) | 3(Loss) | true | 2728.51 | 1510.28 | 0.389846 | 0.0566232 | 44372.6 | 0.89101 | 1280 | 153.523ms | 4321 |
| simdjson (ondemand) | 4(Loss) | true | 2626.4 | 1569 | 0.260555 | 0.486258 | 501.379 | 0.92602 | 30 | 159.659ms | 4321 |
| Glaze | 5(Loss) | true | 1997.14 | 2063.37 | 0.180632 | 0.248066 | 67928.2 | 1.2235 | 4890 | 209.388ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3776.16 | 1091.28 | 0.123212 | 0.0595279 | 144.632 | 0.638246 | 80 | 122.5ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 3166.61 | 1301.34 | 0.200099 | 0.000960559 | 1084.9 | 0.765546 | 160 | 142.207ms | 4321 |
| simdjson (reflection) STATISTICAL TIE | 3(Tie) | true | 3041.99 | 1354.65 | 0.130133 | 0.0849649 | 248.61 | 0.79711 | 80 | 146.988ms | 4321 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 3015.02 | 1366.77 | 0.519502 | 0.00487793 | 1512.46 | 0.804667 | 30 | 147.322ms | 4321 |
| Glaze | 5(Loss) | true | 2269.07 | 1816.09 | 0.0730407 | 0.157868 | 140.764 | 1.07494 | 80 | 194.13ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14716.8 | 301.587 | 0.16867 | 0.359296 | 20.7011 | 0.152501 | 80 | 34.3757ms | 4654 |
| Glaze | 2(Loss) | true | 5101.35 | 870.044 | 0.096797 | 0.069729 | 226.964 | 0.47028 | 320 | 90.2866ms | 4654 |
| simdjson (reflection) | 3(Loss) | true | 600.582 | 7390.17 | 0.0703628 | 0.363055 | 811.178 | 4.10723 | 30 | 752.669ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17250.4 | 257.293 | 0.0581249 | 0.113387 | 28.6279 | 0.128527 | 1280 | 28.2964ms | 4654 |
| Glaze | 2(Loss) | true | 5720.42 | 775.888 | 0.0650079 | 0.0209394 | 81.4105 | 0.417735 | 320 | 81.7145ms | 4654 |
| simdjson (reflection) | 3(Loss) | true | 613.219 | 7237.87 | 0.0974363 | 0.217362 | 1492.05 | 4.02269 | 30 | 737.915ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 8138.63 | 404.267 | 0.328234 | 0.413976 | 52.823 | 0.283585 | 30 | 43.9516ms | 3450 |
| Jsonifier | 2(Loss) | true | 7611.52 | 432.262 | 0.132125 | 0.0839315 | 26.0948 | 0.304989 | 80 | 51.9466ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 6749.43 | 487.475 | 0.125567 | 0.0563813 | 29.9741 | 0.345888 | 80 | 51.7829ms | 3450 |
| simdjson (reflection) | 4(Loss) | true | 6263.57 | 525.288 | 0.120834 | 0.129859 | 128.92 | 0.37501 | 320 | 56.5783ms | 3450 |
| Glaze | 5(Loss) | true | 3388.85 | 970.883 | 0.0256772 | 0.0879546 | 39.775 | 0.71076 | 640 | 101.017ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 8661.4 | 379.867 | 0.214101 | 0.511554 | 19.8437 | 0.264763 | 30 | 41.4961ms | 3450 |
| Jsonifier | 2(Loss) | true | 7856.9 | 418.762 | 0.0953619 | 0.0567469 | 25.5156 | 0.294685 | 160 | 45.5871ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 6899.9 | 476.844 | 0.125164 | 0.0393365 | 113.988 | 0.338515 | 320 | 54.5164ms | 3450 |
| simdjson (reflection) | 4(Loss) | true | 6425.07 | 512.084 | 0.124777 | 0.519568 | 130.648 | 0.364289 | 320 | 54.7739ms | 3450 |
| Glaze | 5(Loss) | true | 3414.37 | 963.625 | 0.0670552 | 0.0649013 | 33.4019 | 0.704612 | 80 | 100.526ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9048.81 | 455.4 | 0.203501 | 0.211818 | 25.7655 | 0.257911 | 30 | 48.6901ms | 4321 |
| Jsonifier | 2(Loss) | true | 8143.32 | 506.038 | 0.131226 | 0.150454 | 35.2771 | 0.287668 | 80 | 53.474ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 7818.66 | 527.05 | 0.114654 | 0 | 29.2127 | 0.300093 | 80 | 54.9976ms | 4321 |
| simdjson (reflection) | 4(Loss) | true | 7439.28 | 553.928 | 0.0512577 | 0.0389417 | 25.7973 | 0.316364 | 320 | 58.3276ms | 4321 |
| Glaze | 5(Loss) | true | 3627.28 | 1136.07 | 0.1004 | 0.0293496 | 39.0299 | 0.666273 | 30 | 114.664ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9356.05 | 440.445 | 0.04211 | 0.0209261 | 22.0158 | 0.248346 | 640 | 48.4387ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 8600.96 | 479.113 | 0.107483 | 0.0756035 | 21.215 | 0.271936 | 80 | 51.8307ms | 4321 |
| Jsonifier | 3(Loss) | true | 8451.35 | 487.594 | 0.0646613 | 0.117787 | 31.8094 | 0.27685 | 320 | 54.9279ms | 4321 |
| simdjson (reflection) | 4(Loss) | true | 7890.9 | 522.225 | 0.0501005 | 0.275699 | 21.9053 | 0.297211 | 320 | 56.1805ms | 4321 |
| Glaze | 5(Loss) | true | 3813.34 | 1080.63 | 0.0928021 | 0 | 30.1713 | 0.633588 | 30 | 112.477ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2742.63 | 1004.57 | 0.0663534 | 0.0590701 | 71.0896 | 0.878226 | 160 | 103.894ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 2209.42 | 1247.01 | 0.0669822 | 0.480338 | 111.629 | 1.09574 | 160 | 129.671ms | 2889 |
| simdjson (reflection) | 3(Loss) | true | 1998.42 | 1378.67 | 0.0941638 | 0.260666 | 539.312 | 1.21446 | 320 | 142.22ms | 2889 |
| Glaze | 4(Loss) | true | 1956.08 | 1408.51 | 0.0610816 | 0.0966398 | 59.215 | 1.24157 | 80 | 142.812ms | 2889 |
| simdjson (ondemand) | 5(Loss) | true | 1745.95 | 1578.03 | 0.121134 | 0.0253416 | 109.62 | 1.39371 | 30 | 161.477ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3015.5 | 913.667 | 0.165808 | 0.146145 | 68.8506 | 0.797312 | 30 | 97.9525ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 2348.31 | 1173.26 | 0.0518612 | 0.328661 | 118.473 | 1.02964 | 320 | 127.517ms | 2889 |
| Glaze | 3(Loss) | true | 2163.51 | 1273.47 | 0.0510926 | 0.171969 | 67.7349 | 1.12035 | 160 | 137.654ms | 2889 |
| simdjson (reflection) | 4(Loss) | true | 2080.57 | 1324.23 | 0.0677794 | 0.0498177 | 515.591 | 1.16453 | 640 | 139.011ms | 2889 |
| simdjson (ondemand) | 5(Loss) | true | 1868.26 | 1474.72 | 0.118846 | 0.0107376 | 122.871 | 1.30131 | 40 | 157.772ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11177.5 | 252.806 | 0.0972488 | 0.188154 | 77.3667 | 0.197948 | 1280 | 27.5943ms | 2963 |
| simdjson (reflection) | 2(Loss) | true | 10280.6 | 274.861 | 0.0831444 | 0.19879 | 33.4251 | 0.217434 | 640 | 29.7753ms | 2963 |
| Glaze | 3(Loss) | true | 5300.39 | 533.119 | 0.216178 | 0.179691 | 425.033 | 0.443515 | 320 | 55.5659ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13352.2 | 211.631 | 0.228426 | 0.150843 | 37.3915 | 0.161644 | 160 | 23.9023ms | 2963 |
| simdjson (reflection) | 2(Loss) | true | 12431.1 | 227.312 | 0.228643 | 0.224953 | 21.61 | 0.175797 | 80 | 25.8702ms | 2963 |
| Glaze | 3(Loss) | true | 6444.37 | 438.481 | 0.226702 | 0.275856 | 158.1 | 0.361099 | 160 | 47.0903ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3004.48 | 1208.72 | 0.0974791 | 0.0062045 | 111.063 | 0.806237 | 80 | 125.442ms | 3808 |
| simdjson (reflection) | 2(Loss) | true | 2549.38 | 1424.5 | 0.287158 | 0.0233945 | 501.983 | 0.95246 | 30 | 149.626ms | 3808 |
| Jsonifier (two-stage) | 3(Loss) | true | 2496.82 | 1454.49 | 0.196947 | 0.141575 | 40126.1 | 0.972213 | 4890 | 146.998ms | 3808 |
| simdjson (ondemand) | 4(Loss) | true | 2238.55 | 1622.3 | 0.0335369 | 0.173086 | 94.7235 | 1.08743 | 320 | 166.529ms | 3808 |
| Glaze | 5(Loss) | true | 2114.36 | 1717.59 | 0.0637167 | 0.0589837 | 95.815 | 1.1525 | 80 | 175.493ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3327.37 | 1091.43 | 0.0529273 | 0.0934279 | 53.3915 | 0.725537 | 160 | 120.577ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 2751.74 | 1319.74 | 0.202056 | 0.143646 | 34772.3 | 0.880996 | 4890 | 138.919ms | 3808 |
| simdjson (reflection) | 3(Loss) | true | 2648.02 | 1371.44 | 0.41854 | 0.160788 | 42173.1 | 0.916184 | 1280 | 144.018ms | 3808 |
| simdjson (ondemand) | 4(Loss) | true | 2360.82 | 1538.28 | 0.051802 | 0.0528468 | 101.597 | 1.03011 | 160 | 162.234ms | 3808 |
| Glaze | 5(Loss) | true | 2229.75 | 1628.7 | 0.0451711 | 0.327407 | 86.6013 | 1.09173 | 160 | 171.387ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9879.88 | 415.066 | 0.0630625 | 0.0150556 | 43.8486 | 0.234508 | 640 | 44.5055ms | 4300 |
| Glaze | 2(Loss) | true | 3763.93 | 1089.5 | 0.0917126 | 0.338456 | 79.8734 | 0.640398 | 80 | 111.88ms | 4300 |
| simdjson (reflection) | 3(Loss) | true | 567.392 | 7227.45 | 0.152795 | 0.573831 | 312197 | 4.34701 | 2560 | 759.38ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11104.3 | 369.3 | 0.0939915 | 0.0710299 | 38.5555 | 0.206821 | 320 | 39.8124ms | 4300 |
| Glaze | 2(Loss) | true | 4414.11 | 929.021 | 0.277733 | 0.0302777 | 32554.8 | 0.543912 | 4890 | 95.6645ms | 4300 |
| simdjson (reflection) | 3(Loss) | true | 570.931 | 7182.66 | 0.199981 | 0.310058 | 264094 | 4.32001 | 1280 | 718.541ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 8004.4 | 344.206 | 0.117935 | 0.0635924 | 26.366 | 0.2849 | 160 | 37.4335ms | 2889 |
| Jsonifier | 2(Loss) | true | 7932.31 | 347.334 | 0.0808661 | 0.146438 | 25.2452 | 0.288112 | 320 | 37.4465ms | 2889 |
| simdjson (reflection) | 3(Loss) | true | 6689.53 | 411.863 | 0.12635 | 0.0576316 | 21.6644 | 0.346223 | 80 | 44.4947ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 6551.73 | 420.525 | 0.0576989 | 0.322953 | 18.8395 | 0.354144 | 320 | 44.6753ms | 2889 |
| Glaze | 5(Loss) | true | 2588.59 | 1064.35 | 0.055071 | 0.154784 | 54.9711 | 0.932109 | 160 | 110.421ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 8226.37 | 334.919 | 0.118778 | 0.202995 | 25.3204 | 0.27582 | 160 | 36.7271ms | 2889 |
| Jsonifier | 2(Loss) | true | 8032.26 | 343.012 | 0.17568 | 0.0691916 | 29.0505 | 0.283896 | 80 | 37.4116ms | 2889 |
| simdjson (reflection) | 3(Loss) | true | 6884.79 | 400.181 | 0.0718869 | 0.0359341 | 52.9655 | 0.335194 | 640 | 54.6471ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 6691.15 | 411.762 | 0.136703 | 0.148972 | 25.3479 | 0.346777 | 80 | 44.1191ms | 2889 |
| Glaze | 5(Loss) | true | 2627.55 | 1048.57 | 0.138669 | 0.0954593 | 63.4264 | 0.917307 | 30 | 107.116ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9221.33 | 393.825 | 0.143395 | 0.0126944 | 25.5133 | 0.250135 | 80 | 42.3019ms | 3808 |
| Jsonifier | 2(Loss) | true | 8959.7 | 405.325 | 0.218963 | 0.223599 | 31.5071 | 0.258062 | 40 | 43.2912ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 7955.85 | 456.468 | 0.0322466 | 0.273045 | 27.7331 | 0.29279 | 1280 | 48.3871ms | 3808 |
| simdjson (reflection) | 4(Loss) | true | 7921.62 | 458.441 | 0.0562281 | 0.0811832 | 21.2629 | 0.293911 | 320 | 48.9079ms | 3808 |
| Glaze | 5(Loss) | true | 3019.56 | 1202.69 | 0.0585028 | 0.15773 | 79.2099 | 0.80083 | 160 | 124.074ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9501.5 | 382.212 | 0.0971937 | 0.00327054 | 22.0803 | 0.241974 | 160 | 41.3575ms | 3808 |
| Jsonifier | 2(Loss) | true | 9046.61 | 401.431 | 0.120485 | 0.101098 | 37.4292 | 0.254866 | 160 | 43.2696ms | 3808 |
| simdjson (reflection) | 3(Loss) | true | 8357.13 | 434.55 | 0.128081 | 0.0402878 | 24.7823 | 0.278036 | 80 | 46.1205ms | 3808 |
| simdjson (ondemand) | 4(Loss) | true | 8066.62 | 450.2 | 0.125975 | 0 | 25.7316 | 0.288206 | 80 | 48.2207ms | 3808 |
| Glaze | 5(Loss) | true | 3136.77 | 1157.75 | 0.0639608 | 0.00215941 | 87.7358 | 0.771253 | 160 | 120.024ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3946.61 | 1101.17 | 0.387069 | 0.149816 | 46507.9 | 0.611494 | 2560 | 112.7ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 2728.74 | 1592.64 | 0.133145 | 0.298141 | 359.728 | 0.891691 | 80 | 164.22ms | 4557 |
| simdjson (reflection) | 3(Loss) | true | 2662.97 | 1631.97 | 0.160471 | 0.0291143 | 274.333 | 0.913309 | 40 | 168.481ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 2650.31 | 1639.77 | 0.162055 | 0.306015 | 211.84 | 0.91915 | 30 | 170.189ms | 4557 |
| Glaze | 5(Loss) | true | 2269.87 | 1914.6 | 0.103937 | 0.293367 | 118.8 | 1.07454 | 30 | 192ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5238.38 | 829.625 | 0.103822 | 0.166013 | 59.3513 | 0.457486 | 80 | 97.8624ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 3291.03 | 1320.53 | 0.250089 | 0.293038 | 436.256 | 0.735846 | 40 | 142.148ms | 4557 |
| simdjson (reflection) | 3(Loss) | true | 3122.41 | 1391.84 | 0.123798 | 0.215079 | 475.03 | 0.776935 | 160 | 156.099ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 2888.92 | 1504.33 | 0.28906 | 0.0477755 | 48406.5 | 0.84135 | 2560 | 164.347ms | 4557 |
| Glaze | 5(Loss) | true | 2649.56 | 1640.23 | 0.109049 | 0.178517 | 95.9782 | 0.919157 | 30 | 177.131ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 1(Win) | true | 19464.9 | 232.381 | 0.148264 | 0.331912 | 37.9859 | 0.112322 | 320 | 25.9048ms | 4743 |
| Jsonifier | 2(Loss) | true | 19169.5 | 235.962 | 0.075368 | 0.13228 | 40.4825 | 0.114532 | 1280 | 26.3464ms | 4743 |
| Glaze | 3(Loss) | true | 7024.51 | 643.928 | 0.081071 | 0.115149 | 87.208 | 0.337812 | 320 | 67.2557ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21392.3 | 211.444 | 0.183684 | 0.0679388 | 24.1352 | 0.101011 | 160 | 23.3996ms | 4743 |
| simdjson (reflection) | 2(Loss) | true | 20680.7 | 218.719 | 0.516743 | 0.162381 | 6246.45 | 0.104966 | 4890 | 24.2933ms | 4743 |
| Glaze | 3(Loss) | true | 8757.34 | 516.513 | 0.0889998 | 0.103955 | 33.8112 | 0.268144 | 160 | 54.7774ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3979.75 | 1272.92 | 0.175312 | 0.0779653 | 199.199 | 0.609003 | 40 | 132.403ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 3074.02 | 1647.98 | 0.645039 | 0.271281 | 72319.5 | 0.791791 | 640 | 167.794ms | 5312 |
| simdjson (reflection) | 3(Loss) | true | 3013.32 | 1681.17 | 0.161846 | 0.389572 | 592.273 | 0.807902 | 80 | 170.227ms | 5312 |
| Jsonifier (two-stage) | 4(Loss) | true | 2777.32 | 1824.03 | 0.188242 | 0.21427 | 353.689 | 0.877905 | 30 | 185.838ms | 5312 |
| Glaze | 5(Loss) | true | 2317.09 | 2186.32 | 0.0283135 | 0.0559987 | 122.621 | 1.05449 | 320 | 216.558ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5023.28 | 1008.49 | 0.11829 | 0.247266 | 113.848 | 0.479942 | 80 | 115.813ms | 5312 |
| simdjson (reflection) | 2(Loss) | true | 3625.59 | 1397.27 | 0.100164 | 0.199446 | 313.405 | 0.669599 | 160 | 158.266ms | 5312 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3365.77 | 1505.13 | 0.045543 | 0.257102 | 300.727 | 0.722294 | 640 | 166.897ms | 5312 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 3361.46 | 1507.06 | 0.264817 | 0.0833233 | 40775 | 0.723851 | 2560 | 168.921ms | 5312 |
| Glaze | 5(Loss) | true | 2722.85 | 1860.52 | 0.312991 | 0.134568 | 86810.7 | 0.895944 | 2560 | 199.38ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19066.6 | 293.356 | 0.154094 | 0.305856 | 65.3899 | 0.118253 | 320 | 31.9144ms | 5865 |
| Glaze | 2(Loss) | true | 5000.49 | 1118.55 | 0.384541 | 0.0322088 | 23681.3 | 0.483082 | 1280 | 115.321ms | 5865 |
| simdjson (reflection) | 3(Loss) | true | 749.009 | 7467.6 | 0.250932 | 0.148901 | 224728 | 3.29008 | 640 | 807.08ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 23434.2 | 238.681 | 0.14861 | 0.388648 | 20.1305 | 0.0937084 | 160 | 26.3466ms | 5865 |
| Glaze | 2(Loss) | true | 7298.18 | 766.397 | 0.070696 | 0.164055 | 93.9392 | 0.327525 | 320 | 79.9043ms | 5865 |
| simdjson (reflection) | 3(Loss) | true | 759.884 | 7360.73 | 0.0956884 | 0.200563 | 1488.27 | 3.24618 | 30 | 766.411ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 10429.5 | 416.694 | 0.105666 | 0.260158 | 31.0188 | 0.22259 | 160 | 44.5502ms | 4557 |
| simdjson (reflection) | 2(Loss) | true | 9336.03 | 465.497 | 0.0454307 | 0.0630648 | 28.6228 | 0.250328 | 640 | 49.5184ms | 4557 |
| Jsonifier | 3(Loss) | true | 8987.71 | 483.538 | 0.0775131 | 0.0387918 | 22.4766 | 0.260366 | 160 | 50.9912ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 8337.45 | 521.25 | 0.154175 | 0.0415495 | 25.8333 | 0.281408 | 40 | 53.7931ms | 4557 |
| Glaze | 5(Loss) | true | 5712.46 | 760.775 | 0.0679305 | 0.0525503 | 21.3665 | 0.418197 | 80 | 78.6224ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 10589.2 | 410.406 | 0.0453946 | 0.0958496 | 22.2134 | 0.217645 | 640 | 44.5828ms | 4557 |
| simdjson (reflection) | 2(Loss) | true | 9656.75 | 450.037 | 0.0278272 | 0.107341 | 20.0745 | 0.240979 | 1280 | 48.3409ms | 4557 |
| Jsonifier | 3(Loss) | true | 9311.09 | 466.744 | 0.0860373 | 0.0978474 | 25.8018 | 0.250206 | 160 | 50.0459ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 8917.17 | 487.363 | 0.142365 | 0.0795729 | 38.5125 | 0.261869 | 80 | 53.0427ms | 4557 |
| Glaze | 5(Loss) | true | 5885.02 | 738.467 | 0.143095 | 0.00451406 | 33.4989 | 0.405435 | 30 | 77.3817ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 10200.4 | 496.637 | 0.113736 | 0.133575 | 25.5252 | 0.229659 | 80 | 51.7316ms | 5312 |
| simdjson (reflection) | 2(Loss) | true | 10023.4 | 505.409 | 0.0555192 | 0.601503 | 25.1955 | 0.233883 | 320 | 70.5171ms | 5312 |
| Jsonifier | 3(Loss) | true | 9830.29 | 515.337 | 0.0768079 | 0.130811 | 25.0678 | 0.239678 | 160 | 54.4855ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 9625.71 | 526.29 | 0.370864 | 0.0449151 | 18629 | 0.244754 | 4890 | 55.1801ms | 5312 |
| Glaze | 5(Loss) | true | 5392 | 939.525 | 0.0816366 | 0.0399297 | 47.0627 | 0.445873 | 80 | 95.3854ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 1(Tie) | true | 10577.7 | 478.925 | 0.147718 | 0.0400362 | 20.0199 | 0.220971 | 40 | 51.7572ms | 5312 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 10562.2 | 479.628 | 0.0628864 | 0.281607 | 29.1121 | 0.221412 | 320 | 51.9512ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 10441.7 | 485.163 | 0.0943605 | 0.11091 | 33.5332 | 0.224816 | 160 | 52.2776ms | 5312 |
| Jsonifier | 4(Loss) | true | 9652.64 | 524.822 | 0.0406197 | 0.0642662 | 29.0856 | 0.243211 | 640 | 56.2874ms | 5312 |
| Glaze | 5(Loss) | true | 5677.93 | 892.212 | 0.0483734 | 0.0841314 | 29.8036 | 0.42326 | 160 | 94.5151ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 26134.5 | 17037.9 | 0.0947411 | 0.0985271 | 1.27414e+06 | 0.0945745 | 4890 | 1717.37ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 16963.9 | 26248.4 | 0.0865724 | 0.480912 | 1.32192e+06 | 0.14579 | 2560 | 2663.44ms | 466906 |
| Glaze | 3(Loss) | true | 2539.35 | 175350 | 0.239778 | 0.156818 | 7.07115e+06 | 0.974794 | 40 | 8982.7ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 26351.4 | 16897.6 | 0.0890691 | 0.383533 | 1.10768e+06 | 0.0937988 | 4890 | 1698.53ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 17021.6 | 26159.5 | 0.135257 | 0.355676 | 1.60245e+06 | 0.145291 | 1280 | 2619.33ms | 466906 |
| Glaze | 3(Loss) | true | 2540.18 | 175293 | 0.0655484 | 0.154652 | 3.37981e+07 | 0.974496 | 2560 | 8917.28ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5121.9 | 130226 | 0.120773 | 0.188687 | 7.91568e+06 | 0.483265 | 320 | 6713.45ms | 699405 |
| Glaze | 2(Loss) | true | 3354.91 | 198815 | 0.130071 | 0.0172493 | 8.55985e+07 | 0.737859 | 1280 | 5011.39ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 2782.91 | 262945 | 0.0791441 | 0.152409 | 5.54339e+07 | 0.889488 | 1280 | 6684.69ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5022.47 | 132804 | 0.0959157 | 0.0267065 | 1.03844e+07 | 0.492836 | 640 | 6806.31ms | 699405 |
| Glaze | 2(Loss) | true | 3459.76 | 192789 | 0.18912 | 0.0107813 | 1.06349e+07 | 0.715503 | 80 | 5036.86ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 2801.31 | 261217 | 0.166026 | 0.0437034 | 2.40751e+08 | 0.883673 | 1280 | 6577.92ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5530.31 | 108901 | 0.0711882 | 0.121775 | 3.84648e+06 | 0.44757 | 640 | 5651.18ms | 631514 |
| Glaze | 2(Loss) | true | 2350.71 | 256203 | 0.163288 | 0.370763 | 7.00062e+06 | 1.05312 | 40 | 6560.95ms | 631514 |
