# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26300 using the MSVC 19.52.37032.0 compiler).  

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

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1978.16 | 230312 | 0.284062 | 1.10622 | 2.73929e+08 | 1.5354 | 640 | 5999.65ms | 477723 |
| Glaze | 2(Loss) | true | 1022.63 | 445510 | 0.233778 | 0.941369 | 1.73557e+08 | 2.97106 | 160 | 5785.69ms | 477723 |
| simdjson (ondemand) | 3(Loss) | true | 433.455 | 1.05107e+06 | 0.510676 | 0.279328 | 1.15243e+09 | 7.01009 | 40 | 6754.1ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 556.528 | 818632 | 0.375324 | 1.38502 | 3.77616e+08 | 5.45996 | 40 | 5165.26ms | 477723 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 88.9716 | 5.12064e+06 | 0.596576 | 6.47423 | 3.73285e+10 | 34.1553 | 40 | 5592.14ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2344.21 | 194348 | 0.0888446 | 0.00410008 | 3.81621e+07 | 1.29606 | 1280 | 6519.36ms | 477723 |
| Glaze | 2(Loss) | true | 384.759 | 1.1841e+06 | 0.302701 | 0.202224 | 4.11106e+09 | 7.89483 | 320 | 9783.13ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 746.752 | 1.82253e+06 | 0.390448 | 1.45521 | 8.10208e+09 | 4.06941 | 160 | 5619.92ms | 1427089 |
| Glaze | 2(Loss) | true | 615.295 | 2.21191e+06 | 0.442202 | 0.0390158 | 2.87012e+09 | 4.93891 | 30 | 6892.56ms | 1427089 |
| simdjson (ondemand) | 3(Loss) | true | 400.511 | 3.39811e+06 | 0.17065 | 0.349703 | 2.69014e+09 | 7.5882 | 80 | 5111.56ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 323.368 | 3.98394e+06 | 0.288847 | 1.00742 | 3.97268e+09 | 9.39847 | 30 | 6029.89ms | 1350860 |
| Glaze | 2(Loss) | true | 185.141 | 6.95799e+06 | 0.504438 | 1.28683 | 9.8554e+10 | 16.415 | 80 | 10532.6ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 876.596 | 1.46964e+06 | 0.174594 | 0.0192828 | 2.63353e+08 | 3.46677 | 40 | 5472.66ms | 1350860 |
| Glaze | 2(Loss) | true | 539.532 | 2.38764e+06 | 0.399635 | 0.238354 | 1.45675e+10 | 5.63176 | 160 | 8628.16ms | 1350784 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 714.721 | 669364 | 0.314426 | 0.101765 | 7.08734e+08 | 4.2509 | 160 | 8517.91ms | 501648 |
| Glaze | 2(Loss) | true | 319.15 | 1.49901e+06 | 0.219668 | 0.43555 | 1.73486e+09 | 9.52149 | 160 | 9485.69ms | 501648 |
| simdjson (ondemand) | 3(Loss) | true | 251.96 | 1.89875e+06 | 0.129 | 0.277306 | 4.79963e+08 | 12.061 | 80 | 5958.82ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 336.4 | 1.42214e+06 | 0.113364 | 0.1188 | 8.31738e+08 | 9.03317 | 320 | 8985.65ms | 501648 |
| Glaze | 2(Loss) | true | 90.1159 | 5.30882e+06 | 0.537624 | 0.739293 | 2.44385e+10 | 33.7226 | 30 | 8181.33ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 660.525 | 724286 | 0.102029 | 0.144748 | 8.73743e+07 | 4.60106 | 160 | 10023.1ms | 501648 |
| Glaze | 2(Loss) | true | 335.423 | 1.42629e+06 | 0.279467 | 0.249989 | 4.76645e+08 | 9.05835 | 30 | 5557.49ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1086.51 | 5.37799e+06 | 0.469249 | 0.514631 | 2.54746e+10 | 2.79712 | 40 | 8163.55ms | 6127099 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 892.907 | 6.54408e+06 | 0.311647 | 0.823476 | 3.32746e+10 | 3.40373 | 80 | 9743.79ms | 6127099 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 892.199 | 6.54927e+06 | 0.508317 | 0.124558 | 8.86634e+10 | 3.4064 | 80 | 9850.99ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2935.29 | 1.99069e+06 | 0.961295 | 2.02755 | 1.46481e+10 | 1.03514 | 40 | 6242.68ms | 6127099 |
| Glaze | 2(Loss) | true | 1886.77 | 3.09696e+06 | 0.29085 | 1.068 | 6.49084e+09 | 1.61066 | 80 | 9616.24ms | 6127099 |
| simdjson (ondemand) | 3(Loss) | true | 1110.43 | 5.26213e+06 | 0.3159 | 1.08469 | 2.21062e+10 | 2.73691 | 80 | 7968.58ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 863.406 | 6.76768e+06 | 1.25622 | 4.14173 | 5.78226e+11 | 3.51982 | 80 | 10384.2ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 745.384 | 7.83925e+06 | 3.11605 | 2.9034 | 2.38681e+12 | 4.0772 | 40 | 5626.47ms | 6127095 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4361.25 | 1.33981e+06 | 0.515991 | 0.328905 | 3.82351e+09 | 0.696574 | 80 | 5090.45ms | 6127099 |
| Glaze | 2(Loss) | true | 2279 | 2.56396e+06 | 0.506323 | 0.665983 | 5.05589e+09 | 1.33305 | 30 | 9289.39ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 740.485 | 646493 | 0.467527 | 0.122347 | 2.7407e+08 | 4.10276 | 30 | 8319.04ms | 501973 |
| Glaze | 2(Loss) | true | 330.429 | 1.44878e+06 | 0.252681 | 0.0424891 | 4.28844e+09 | 9.19624 | 320 | 9147.19ms | 501973 |
| simdjson (ondemand) | 3(Loss) | true | 255.353 | 1.87473e+06 | 0.249201 | 1.05524 | 1.74609e+09 | 11.9002 | 80 | 5818.41ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 349.476 | 1.36982e+06 | 0.275194 | 0.141242 | 1.13683e+09 | 8.69517 | 80 | 8585.36ms | 501973 |
| Glaze | 2(Loss) | true | 82.0389 | 5.83527e+06 | 0.408847 | 0.145986 | 4.55338e+10 | 37.0433 | 80 | 8891.32ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 720.157 | 664742 | 0.282697 | 0.00288341 | 1.41257e+08 | 4.22007 | 40 | 9253.76ms | 501973 |
| Glaze | 2(Loss) | true | 350.405 | 1.36619e+06 | 0.22568 | 0.0156482 | 7.60496e+08 | 8.6702 | 80 | 5337.47ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1073.15 | 84114.9 | 0.0660387 | 0.0156525 | 7.8992e+06 | 2.83125 | 2560 | 8429.82ms | 94653 |
| Glaze | 2(Loss) | true | 901.949 | 100081 | 0.116746 | 0.0390156 | 8.73708e+06 | 3.36878 | 640 | 5141.29ms | 94653 |
| Jsonifier (two-stage) | 3(Loss) | true | 883.006 | 102228 | 0.0731064 | 0.377416 | 1.42986e+07 | 3.44117 | 2560 | 5222.47ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 782.868 | 115304 | 0.138096 | 0.198603 | 6.49077e+07 | 3.88136 | 2560 | 5905.95ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1778.2 | 50763.7 | 0.0948477 | 0.0756218 | 5.93471e+06 | 1.7084 | 2560 | 6779.12ms | 94653 |
| Glaze | 2(Loss) | true | 1394.65 | 64724.5 | 0.233745 | 0.206346 | 2.92976e+07 | 2.17838 | 1280 | 8156.02ms | 94653 |
| Jsonifier (two-stage) | 3(Loss) | true | 1313.4 | 68728.6 | 0.0842502 | 0.0177359 | 4.29168e+06 | 2.31337 | 1280 | 8596.24ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1129.74 | 79901.9 | 0.129163 | 0.298691 | 3.40834e+06 | 2.68946 | 320 | 9720.95ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12448.8 | 7251.15 | 0.0945029 | 0.0993917 | 229621 | 0.243301 | 4890 | 727.659ms | 94653 |
| Glaze | 2(Loss) | true | 4387.71 | 20573 | 0.29517 | 0.0197507 | 4.72007e+06 | 0.691847 | 1280 | 2065.61ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13177.8 | 6850 | 0.15255 | 0.339476 | 3275.86 | 0.229777 | 30 | 714.875ms | 94653 |
| Glaze | 2(Loss) | true | 5003.08 | 18042.5 | 0.448558 | 0.254677 | 261994 | 0.606202 | 40 | 1813.33ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1314 | 90430 | 0.145017 | 0.193895 | 1.3758e+06 | 2.31221 | 80 | 9185.75ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1087.39 | 109275 | 0.179223 | 0.384393 | 1.53423e+06 | 2.7945 | 40 | 5678.69ms | 124597 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1085.1 | 109506 | 0.208677 | 0.475372 | 1.33679e+08 | 2.8004 | 2560 | 5642.52ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 1006.13 | 118101 | 0.0574982 | 0.181717 | 1.18046e+07 | 3.02015 | 2560 | 6076.45ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2059.57 | 57694.1 | 0.191966 | 0.113161 | 5.99817e+07 | 1.47511 | 4890 | 7469.08ms | 124597 |
| Glaze | 2(Loss) | true | 1600.63 | 74236.2 | 0.14421 | 0.22445 | 1.83377e+06 | 1.89825 | 160 | 9145.07ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 1554.62 | 76433.5 | 0.0713985 | 0.155913 | 7.62404e+06 | 1.95441 | 2560 | 9406.93ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 1435.13 | 82797.5 | 0.235564 | 0 | 3.04328e+06 | 2.11716 | 80 | 5101.97ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11113.8 | 11673.3 | 0.173937 | 0.0285633 | 12367.8 | 0.272731 | 30 | 1191.3ms | 136037 |
| Glaze | 2(Loss) | true | 4722.32 | 27480.6 | 0.324199 | 0.0341033 | 5.07991e+06 | 0.642956 | 640 | 2759.03ms | 136076 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11568.9 | 11214.2 | 0.0969462 | 0.315282 | 577967 | 0.261699 | 4890 | 1122.96ms | 136037 |
| Glaze | 2(Loss) | true | 5234.73 | 24790.6 | 0.112421 | 0.266526 | 1.98842e+06 | 0.579756 | 2560 | 2495.31ms | 136076 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1649.49 | 54724.8 | 0.0720388 | 0.451004 | 3.97871e+06 | 1.84143 | 2560 | 5503.22ms | 94653 |
| Glaze | 2(Loss) | true | 1461.89 | 61747.5 | 0.234328 | 0.0418196 | 837429 | 2.0785 | 40 | 6251.04ms | 94653 |
| Jsonifier (two-stage) | 3(Loss) | true | 1386.57 | 65101.9 | 0.115642 | 0.104753 | 906852 | 2.19122 | 160 | 6563.88ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1216.94 | 74176.6 | 0.117263 | 0.0286862 | 3.69968e+07 | 2.49677 | 4890 | 7426.69ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2471.15 | 36528.8 | 0.231404 | 0.0959068 | 2.28644e+06 | 1.2292 | 320 | 4462.18ms | 94653 |
| Glaze | 2(Loss) | true | 2132.15 | 42336.7 | 0.0832157 | 0.172488 | 6.06952e+06 | 1.4245 | 4890 | 5061.5ms | 94653 |
| Jsonifier (two-stage) | 3(Loss) | true | 1918.28 | 47056.9 | 0.11286 | 0.330946 | 1.80512e+06 | 1.58353 | 640 | 5551.06ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1665.12 | 54211.1 | 0.0752278 | 0.100561 | 4.25769e+06 | 1.82447 | 2560 | 6197.86ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1936.42 | 61363.3 | 0.179283 | 0.130201 | 363092 | 1.56874 | 30 | 6228.13ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 1697.18 | 70013.1 | 0.0941923 | 0.0249891 | 2.78336e+06 | 1.79017 | 640 | 7011.71ms | 124597 |
| Glaze | 3(Loss) | true | 1659.85 | 71587.7 | 0.0907909 | 0.0917549 | 5.40718e+06 | 1.83052 | 1280 | 7183.99ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 1600.43 | 74245.5 | 0.120531 | 0.0646501 | 5.12527e+06 | 1.89855 | 640 | 7447.03ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2688.51 | 44197.4 | 0.0678972 | 0.416086 | 4.40359e+06 | 1.12986 | 4890 | 5245.41ms | 124597 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 2293.48 | 51810 | 0.235359 | 0.374556 | 594769 | 1.32482 | 40 | 6037.98ms | 124597 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2290.8 | 51870.5 | 0.0955666 | 0.0400798 | 3.1453e+06 | 1.32612 | 1280 | 5998.02ms | 124597 |
| simdjson (ondemand) | 4(Loss) | true | 2188.75 | 54288.9 | 0.0490988 | 0.0177167 | 3.47434e+06 | 1.38805 | 4890 | 6191.53ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 668.762 | 3.21003e+06 | 0.148471 | 0.0950269 | 1.81715e+09 | 4.5445 | 80 | 10018.3ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 650.802 | 3.29862e+06 | 0.162652 | 0.0947604 | 2.30289e+09 | 4.66966 | 80 | 10199.9ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 444.087 | 4.83406e+06 | 0.153013 | 0.305672 | 2.18847e+09 | 6.84382 | 40 | 7282.18ms | 2251027 |
| Glaze | 4(Loss) | true | 405.496 | 5.29412e+06 | 0.244365 | 0.126053 | 1.33893e+10 | 7.49513 | 80 | 7933.89ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 799.124 | 2.68637e+06 | 0.159095 | 0.46291 | 5.47981e+08 | 3.80314 | 30 | 10038.3ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 786.172 | 2.73063e+06 | 0.11778 | 0.0703858 | 1.65497e+09 | 3.86568 | 160 | 10108.8ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 495.926 | 4.32876e+06 | 0.264232 | 0.381988 | 1.04661e+10 | 6.1285 | 80 | 7247.67ms | 2251027 |
| Glaze | 4(Loss) | true | 452.892 | 4.74008e+06 | 0.181034 | 0.175304 | 2.94545e+09 | 6.71024 | 40 | 7846.53ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1285.94 | 1.55022e+06 | 0.192578 | 0.236512 | 2.85202e+09 | 2.36313 | 320 | 9738.62ms | 2090326 |
| Glaze | 2(Loss) | true | 856.48 | 2.32744e+06 | 0.128285 | 0.0690198 | 7.13179e+08 | 3.54823 | 80 | 7221.63ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1603.28 | 1.24338e+06 | 0.119075 | 0.0483291 | 3.5073e+08 | 1.89552 | 160 | 7874.29ms | 2090326 |
| Glaze | 2(Loss) | true | 1154.73 | 1.72629e+06 | 0.269679 | 0.862354 | 3.4677e+09 | 2.63188 | 160 | 5400.49ms | 2090234 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1488.12 | 3.44348e+06 | 0.169145 | 0.00476769 | 1.35698e+09 | 2.04229 | 40 | 5209.12ms | 5373214 |
| Jsonifier | 2(Loss) | true | 1475.12 | 3.47382e+06 | 0.163174 | 0.0133601 | 1.28522e+09 | 2.0603 | 40 | 5259.9ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 1019.54 | 5.02611e+06 | 0.138845 | 0.185377 | 1.46099e+09 | 2.98103 | 30 | 7575.64ms | 5373214 |
| Glaze | 4(Loss) | true | 881.897 | 5.81054e+06 | 0.319078 | 0.136979 | 1.37495e+10 | 3.44624 | 40 | 8699.22ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1755.78 | 2.91852e+06 | 0.268449 | 1.08288 | 1.8415e+09 | 1.73093 | 30 | 5190.96ms | 5373214 |
| Jsonifier | 2(Loss) | true | 1709.32 | 2.99785e+06 | 0.281174 | 0.87043 | 2.13154e+09 | 1.77795 | 30 | 5301.04ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 1138.19 | 4.50216e+06 | 0.140722 | 1.85051 | 3.21112e+09 | 2.67016 | 80 | 7548.4ms | 5373214 |
| Glaze | 4(Loss) | true | 968.336 | 5.29186e+06 | 0.314831 | 0.263929 | 2.22055e+10 | 3.13867 | 80 | 8678.36ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2706.74 | 2.34724e+06 | 0.39981 | 0.122741 | 1.40909e+10 | 1.12278 | 160 | 7334.93ms | 6661989 |
| Glaze | 2(Loss) | true | 1463.66 | 4.34068e+06 | 0.188444 | 0.611892 | 5.35266e+09 | 2.07645 | 80 | 6572.8ms | 6661897 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4284.28 | 1.48295e+06 | 0.132472 | 0.0220795 | 3.08738e+08 | 0.709283 | 80 | 9473.46ms | 6661989 |
| Glaze | 2(Loss) | true | 3162.59 | 2.00888e+06 | 0.183059 | 0.118209 | 5.40946e+08 | 0.960901 | 40 | 6255.78ms | 6661897 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 32591.4 | 65868.6 | 0.0448065 | 0.0598733 | 2.22986e+06 | 0.0932032 | 2560 | 6766.22ms | 2251027 |
| Glaze | 2(Loss) | true | 18909.2 | 113529 | 0.153315 | 0.6517 | 3.87787e+07 | 0.160676 | 1280 | 5893.22ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 9415.27 | 228007 | 0.22372 | 0.700681 | 3.33055e+08 | 0.322735 | 1280 | 5824.13ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 7094.84 | 302579 | 0.117512 | 0.0638672 | 1.61827e+08 | 0.428328 | 1280 | 7749.31ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 30749.3 | 69814.5 | 0.33719 | 0.4444 | 7.09335e+07 | 0.0987426 | 1280 | 6875.25ms | 2251027 |
| Glaze | 2(Loss) | true | 19127.8 | 112232 | 0.0632193 | 0.373247 | 1.28875e+07 | 0.158783 | 2560 | 5826.16ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 9320.45 | 230326 | 0.317091 | 0.224583 | 6.82756e+08 | 0.325918 | 1280 | 5839.34ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 7155.01 | 300034 | 0.144928 | 0.104774 | 6.0506e+07 | 0.424679 | 320 | 7718.44ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 30742.8 | 166683 | 0.599968 | 0.727482 | 1.28011e+09 | 0.098823 | 1280 | 8352.5ms | 5373214 |
| Glaze | 2(Loss) | true | 19230.3 | 266469 | 0.424871 | 1.00905 | 1.64066e+09 | 0.158012 | 1280 | 6751.64ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 11961.3 | 428405 | 0.148283 | 0.154298 | 6.45673e+07 | 0.254025 | 160 | 5488.94ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 9583.7 | 534689 | 0.374012 | 0.00210407 | 3.19936e+08 | 0.317094 | 80 | 6829.31ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 31730.9 | 161492 | 0.282505 | 0.0102065 | 2.6642e+08 | 0.0957343 | 1280 | 8315.32ms | 5373214 |
| Glaze | 2(Loss) | true | 19403.4 | 264093 | 0.401243 | 0.36037 | 7.18638e+08 | 0.156585 | 640 | 6729.22ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 11996.8 | 427139 | 0.237812 | 0.223788 | 8.25459e+07 | 0.253229 | 80 | 5446.26ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 9562.41 | 535879 | 0.121975 | 0.187192 | 1.36717e+08 | 0.317734 | 320 | 6835.33ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1607.05 | 296893 | 0.0878791 | 0.436638 | 8.71326e+07 | 1.89107 | 1280 | 7587.78ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1199.18 | 397875 | 0.0552459 | 0.0492703 | 3.09224e+07 | 2.53431 | 640 | 5065.57ms | 500299 |
| Glaze | 3(Loss) | true | 871.994 | 547162 | 0.207648 | 0.0138613 | 5.16352e+07 | 3.48535 | 40 | 6970.63ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 621.372 | 767852 | 0.174959 | 0.136279 | 1.44384e+08 | 4.89103 | 80 | 9760.99ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1935.53 | 246508 | 0.238971 | 0.247052 | 1.38807e+07 | 1.5701 | 40 | 7306.89ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1373.96 | 347260 | 0.0943764 | 0.151045 | 3.43706e+07 | 2.21193 | 320 | 9907.83ms | 500299 |
| Glaze | 3(Loss) | true | 965.455 | 494194 | 0.0770604 | 0.349597 | 9.28193e+07 | 3.14788 | 640 | 6763.83ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 696.351 | 685175 | 0.15932 | 0.141233 | 3.81322e+08 | 4.3642 | 320 | 9180.55ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9457.58 | 50448.7 | 0.0538541 | 0.0891241 | 944814 | 0.321209 | 1280 | 5046.05ms | 500299 |
| Glaze | 2(Loss) | true | 4233.02 | 112714 | 0.0580416 | 0.0752605 | 1.09566e+07 | 0.717842 | 2560 | 5758.19ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9682.33 | 49277.7 | 0.143613 | 0.157973 | 3.20531e+06 | 0.313741 | 640 | 4967.55ms | 500299 |
| Glaze | 2(Loss) | true | 4630.46 | 103040 | 0.200412 | 0.0151663 | 1.36462e+07 | 0.656121 | 320 | 5234.66ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2693.33 | 407880 | 0.273289 | 0.000817227 | 3.72761e+07 | 1.12835 | 30 | 5173.55ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 2523.91 | 435259 | 0.097859 | 0.157265 | 1.16112e+08 | 1.20406 | 640 | 5525.45ms | 1151920 |
| Glaze | 3(Loss) | true | 1574.7 | 697631 | 0.13177 | 0.0354898 | 2.7042e+08 | 1.92998 | 320 | 8862.48ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 1354.87 | 810823 | 0.336471 | 0.0969267 | 2.2329e+08 | 2.24316 | 30 | 5135.92ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3101.85 | 354162 | 0.0656651 | 0.408254 | 3.46141e+07 | 0.979725 | 640 | 5003.46ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 2876.72 | 381878 | 0.0882024 | 0.0157143 | 3.63045e+07 | 1.05632 | 320 | 5387.73ms | 1151920 |
| Glaze | 3(Loss) | true | 1715.62 | 640325 | 0.198481 | 0.132652 | 1.03375e+09 | 1.77144 | 640 | 8666.28ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 1497.59 | 733551 | 0.0985122 | 0.0192732 | 3.34212e+08 | 2.02931 | 640 | 9836.13ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4068.99 | 337399 | 0.112662 | 0.1615 | 9.24751e+07 | 0.746324 | 640 | 8661.47ms | 1439562 |
| Glaze | 2(Loss) | true | 1904.25 | 720963 | 0.502831 | 0.0518673 | 8.41104e+09 | 1.59547 | 640 | 9100.25ms | 1439584 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11626 | 118087 | 0.318278 | 0.0564239 | 4.23775e+06 | 0.261242 | 30 | 6151.61ms | 1439562 |
| Glaze | 2(Loss) | true | 7340.61 | 187027 | 0.737185 | 0.223897 | 1.21658e+09 | 0.413841 | 640 | 9481.94ms | 1439584 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8137.33 | 58633.8 | 0.0967023 | 0.0752052 | 2.05754e+06 | 0.373344 | 640 | 5886.47ms | 500299 |
| Glaze | 2(Loss) | true | 6159.78 | 77457.7 | 0.955454 | 0.464701 | 7.01065e+08 | 0.493219 | 1280 | 7575.39ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 5131.23 | 92983.9 | 0.0660103 | 0.138734 | 9.6445e+06 | 0.592166 | 2560 | 9396.23ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4370.28 | 109174 | 0.0929342 | 0.207094 | 1.31765e+07 | 0.695312 | 1280 | 5624.88ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8462.52 | 56380.6 | 0.322318 | 1.09716 | 5.28384e+06 | 0.358879 | 160 | 5723.57ms | 500299 |
| Glaze | 2(Loss) | true | 6631.85 | 71944.1 | 0.0742533 | 0.0182021 | 1.3955e+07 | 0.458114 | 4890 | 7218.2ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 5188.18 | 91963.3 | 0.489459 | 0.786855 | 2.59341e+08 | 0.585542 | 1280 | 9239.31ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4487.66 | 106319 | 0.565263 | 0.25214 | 2.88942e+07 | 0.677035 | 80 | 5492.22ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16862.2 | 65149.2 | 0.0662825 | 0.246436 | 1.19343e+06 | 0.180191 | 640 | 6551.1ms | 1151920 |
| Glaze | 2(Loss) | true | 10472.6 | 104898 | 0.296971 | 0.615244 | 1.55269e+07 | 0.29016 | 160 | 5540.82ms | 1151920 |
| Jsonifier (two-stage) | 3(Loss) | true | 8766.24 | 125317 | 0.288834 | 0.334031 | 3.9304e+06 | 0.346616 | 30 | 6467.95ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 7298.29 | 150522 | 0.118517 | 0.191784 | 1.01838e+07 | 0.416356 | 320 | 7770.83ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17171.7 | 63974.8 | 0.187967 | 0.12594 | 1.85095e+07 | 0.176873 | 1280 | 6464.52ms | 1151920 |
| Glaze | 2(Loss) | true | 10395.8 | 105673 | 0.457381 | 0.185762 | 7.00823e+06 | 0.292225 | 30 | 5355.18ms | 1151920 |
| Jsonifier (two-stage) | 3(Loss) | true | 8971.08 | 122455 | 0.0828636 | 0.00280707 | 3.29483e+06 | 0.338683 | 320 | 6355.05ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 7362.34 | 149213 | 0.357456 | 0.0875184 | 7.28278e+08 | 0.412723 | 2560 | 7574.53ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1417.24 | 37931.2 | 0.043137 | 0.124454 | 685385 | 2.14312 | 2560 | 3829.37ms | 56369 |
| Glaze | 2(Loss) | true | 1145.87 | 46914.4 | 0.311276 | 0.0745021 | 1.04283e+08 | 2.65081 | 4890 | 4710.76ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 1073.27 | 50087.8 | 0.0514341 | 0.166 | 1.69905e+06 | 2.83037 | 2560 | 5025.87ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 753.788 | 71316.7 | 0.290733 | 0.0654787 | 1.28971e+06 | 4.0306 | 30 | 7099.16ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2290.29 | 23472 | 0.0864675 | 0.522253 | 2.01426e+06 | 1.32566 | 4890 | 2825.69ms | 56369 |
| Glaze | 2(Loss) | true | 1943.69 | 27657.5 | 0.316204 | 0.360263 | 1.22372e+06 | 1.56224 | 160 | 3271.01ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 1511.35 | 35569.4 | 0.106418 | 0.10181 | 458495 | 2.00962 | 320 | 4096.42ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1031.75 | 52103.3 | 0.146798 | 0.452172 | 175506 | 2.94489 | 30 | 5827.61ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10990.6 | 4891.25 | 0.229432 | 0.179211 | 40299.4 | 0.27549 | 320 | 503.618ms | 56369 |
| Glaze | 2(Loss) | true | 4167.92 | 12898 | 0.0839559 | 0.176164 | 573393 | 0.727798 | 4890 | 1302.26ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11390.8 | 4719.38 | 0.140443 | 0.082702 | 56231 | 0.264491 | 1280 | 477.32ms | 56369 |
| Glaze | 2(Loss) | true | 4685.47 | 11473.3 | 0.0921055 | 0.0591952 | 546078 | 0.646516 | 4890 | 1167.48ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1707.96 | 46879.7 | 0.373589 | 0.286134 | 1.49992e+08 | 1.77856 | 4890 | 4723.09ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 1481.98 | 54028.1 | 0.1228 | 0.368057 | 704298 | 2.04987 | 160 | 5494.34ms | 83958 |
| Glaze | 3(Loss) | true | 1463.08 | 54726.1 | 0.0900443 | 0.639149 | 1.55411e+06 | 2.07633 | 640 | 5524.16ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 1113.52 | 71905.6 | 0.117681 | 0.020865 | 2.29132e+06 | 2.72841 | 320 | 7250.35ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2542.67 | 31490 | 0.265189 | 0.337588 | 209207 | 1.19495 | 30 | 3734.71ms | 83958 |
| Glaze | 2(Loss) | true | 2208.18 | 36260 | 0.320945 | 0.0137912 | 1.08344e+06 | 1.37524 | 80 | 4158.59ms | 83958 |
| Jsonifier (two-stage) | 3(Loss) | true | 2012.28 | 39790 | 0.06473 | 0.0734864 | 3.2439e+06 | 1.50949 | 4890 | 4467.29ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 1488.63 | 53786.7 | 0.260308 | 0.0434001 | 588092 | 2.04079 | 30 | 5986.95ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10909.4 | 8249.57 | 0.164847 | 0.212586 | 904345 | 0.277738 | 4890 | 829.213ms | 94370 |
| Glaze | 2(Loss) | true | 4150.42 | 21684.1 | 0.0840338 | 0.105314 | 850026 | 0.731457 | 2560 | 2181.42ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11612.7 | 7750 | 0.134834 | 0.129199 | 3275.86 | 0.260567 | 30 | 796.988ms | 94370 |
| Glaze | 2(Loss) | true | 4773.65 | 18853.1 | 0.267116 | 0.241418 | 405776 | 0.635486 | 160 | 1919.33ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2085.25 | 25780 | 0.100526 | 0.263737 | 429834 | 1.45621 | 640 | 2582.23ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1734.84 | 30987.2 | 0.0946753 | 0.053421 | 275415 | 1.75077 | 320 | 3112.34ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 1401.23 | 38364.6 | 0.0807901 | 0.202413 | 2.45933e+06 | 2.16751 | 2560 | 3869.26ms | 56369 |
| Glaze | 4(Loss) | true | 1239.96 | 43354.2 | 0.157807 | 0.0738281 | 2.99566e+06 | 2.44953 | 640 | 4378.61ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2766.34 | 19432.8 | 0.0464586 | 0.0539079 | 398575 | 1.09731 | 4890 | 2365.89ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2180.44 | 24654.5 | 0.154959 | 0.288876 | 1.86825e+06 | 1.39246 | 1280 | 2885.78ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 1859.02 | 28917.3 | 0.0706818 | 0.14487 | 534737 | 1.63345 | 1280 | 3282.66ms | 56369 |
| Glaze | 4(Loss) | true | 1594.66 | 33711.1 | 0.169807 | 0.812347 | 4.19437e+06 | 1.90453 | 1280 | 3798.23ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2704.98 | 29600.5 | 0.0939277 | 0.0743734 | 494726 | 1.12259 | 640 | 2976.48ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2352.71 | 34032.5 | 0.0477499 | 0.393875 | 1.29134e+06 | 1.29088 | 4890 | 3409.81ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 1984.26 | 40351.8 | 0.0622746 | 0.0857525 | 3.08785e+06 | 1.53078 | 4890 | 4038.26ms | 83958 |
| Glaze | 4(Loss) | true | 1582.78 | 50587.3 | 0.119416 | 0.152658 | 2.33554e+06 | 1.91934 | 640 | 5080.24ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3386.59 | 23642.8 | 0.229279 | 0.0383162 | 940324 | 0.896529 | 320 | 2833.17ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2899.39 | 27615.7 | 0.106975 | 0.110737 | 2.23417e+06 | 1.04726 | 2560 | 3166.52ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 2616.03 | 30606.9 | 0.119717 | 0.0710108 | 1.71855e+06 | 1.16084 | 1280 | 3446.99ms | 83958 |
| Glaze | 4(Loss) | true | 1964.58 | 40756.1 | 0.147042 | 0.202778 | 4.59705e+06 | 1.54605 | 1280 | 4497.95ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1151.59 | 44165.5 | 0.0849456 | 8.84458e-05 | 3.6032e+06 | 2.63777 | 2560 | 4423.42ms | 53331 |
| Glaze | 2(Loss) | true | 1022.54 | 49739.4 | 0.0526505 | 0.0437448 | 3.35362e+06 | 2.97086 | 4890 | 4973.31ms | 53331 |
| Jsonifier (two-stage) | 3(Loss) | true | 990.634 | 51341.2 | 0.159468 | 0.26364 | 1.0725e+06 | 3.06632 | 160 | 5147.68ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 712.817 | 71351.3 | 0.0575136 | 0.184618 | 4.31107e+06 | 4.26238 | 2560 | 7123.4ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1849.31 | 27502.4 | 0.0776101 | 0.104711 | 583161 | 1.64185 | 1280 | 3449.59ms | 53331 |
| Glaze | 2(Loss) | true | 1568.54 | 32425.4 | 0.152534 | 0.39908 | 3.13122e+06 | 1.93551 | 1280 | 3978.87ms | 53331 |
| Jsonifier (two-stage) | 3(Loss) | true | 1458.91 | 34862 | 0.124224 | 0.0320358 | 2.40062e+06 | 2.0817 | 1280 | 4167.46ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 948.937 | 53597.3 | 0.0697489 | 0.0908929 | 1.78884e+06 | 3.2014 | 1280 | 6007.95ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11070.9 | 5046.33 | 0.146702 | 0.100529 | 70150.7 | 0.273323 | 1280 | 503.764ms | 58581 |
| Glaze | 2(Loss) | true | 5319.83 | 10501.7 | 0.0805052 | 0.40951 | 349523 | 0.56995 | 4890 | 1038.96ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11823.7 | 4725 | 0.165157 | 0.0352609 | 2435.9 | 0.255009 | 40 | 477.175ms | 58581 |
| Glaze | 2(Loss) | true | 6249.78 | 8939.06 | 0.140518 | 0.197999 | 403913 | 0.483804 | 2560 | 884.516ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1272.64 | 48785.9 | 0.0932863 | 0.0427387 | 5.3023e+06 | 2.38705 | 2560 | 4887.13ms | 65103 |
| Glaze | 2(Loss) | true | 1142.71 | 54333.4 | 0.073458 | 0.140653 | 7.7897e+06 | 2.65858 | 4890 | 5468.67ms | 65103 |
| Jsonifier (two-stage) | 3(Loss) | true | 1139.38 | 54492 | 0.0749115 | 0.139531 | 8.1484e+06 | 2.6663 | 4890 | 5462.36ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 858.792 | 72295.8 | 0.0888686 | 0.251988 | 2.64181e+06 | 3.53782 | 640 | 7171.9ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1945.42 | 31914.5 | 0.0770977 | 0.177649 | 1.54989e+06 | 1.56077 | 2560 | 3898.57ms | 65103 |
| Glaze | 2(Loss) | true | 1665.37 | 37281.3 | 0.0416465 | 0.0322132 | 1.17882e+06 | 1.82379 | 4890 | 4445.73ms | 65103 |
| Jsonifier (two-stage) | 3(Loss) | true | 1638.7 | 37888.1 | 0.0487859 | 0.152734 | 1.67072e+06 | 1.85324 | 4890 | 4514.29ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 1156.9 | 53666.7 | 0.0547499 | 0.137806 | 4.22167e+06 | 2.62601 | 4890 | 6016.7ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9642.92 | 7791.05 | 0.0589878 | 0.117962 | 54070 | 0.314226 | 2560 | 779.613ms | 78778 |
| Glaze | 2(Loss) | true | 3264.15 | 23016.2 | 0.685724 | 0.266826 | 7.97108e+06 | 0.930033 | 320 | 2254.4ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10172.9 | 7385.13 | 0.0844496 | 0.466239 | 190204 | 0.297168 | 4890 | 743.033ms | 78778 |
| Glaze | 2(Loss) | true | 3853.6 | 19495.7 | 0.19189 | 0.693644 | 6.84372e+06 | 0.786619 | 4890 | 1973.09ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9060.98 | 5613.12 | 0.114986 | 0.0250466 | 53322.5 | 0.334301 | 1280 | 562.452ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 7155.23 | 7108.14 | 0.0761522 | 0.245346 | 143280 | 0.423519 | 4890 | 714.423ms | 53331 |
| Glaze | 3(Loss) | true | 5713.5 | 8901.8 | 0.0806638 | 0.537714 | 131994 | 0.530707 | 2560 | 898.483ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 4953.95 | 10266.6 | 0.071812 | 0.650922 | 139152 | 0.612259 | 2560 | 1035.27ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9816.69 | 5181.02 | 0.107294 | 0.0648822 | 79108 | 0.308186 | 2560 | 558.337ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 7587.12 | 6703.52 | 0.0744675 | 0.130358 | 63793.8 | 0.398869 | 2560 | 710.129ms | 53331 |
| Glaze | 3(Loss) | true | 7071.31 | 7192.5 | 0.107168 | 0 | 4753.16 | 0.428551 | 80 | 768.67ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 5797.09 | 8773.44 | 0.0931139 | 0.207937 | 85423.7 | 0.522895 | 1280 | 929.891ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9184.48 | 6760 | 0.138121 | 0.049334 | 3487.18 | 0.330048 | 40 | 670.832ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 7334.43 | 8465.15 | 0.0473936 | 0.303666 | 78707.7 | 0.413354 | 4890 | 849.501ms | 65103 |
| Glaze | 3(Loss) | true | 5922.26 | 10483.7 | 0.0704207 | 0.226773 | 139530 | 0.512265 | 2560 | 1056.83ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 5611.07 | 11065.1 | 0.0969058 | 0.116406 | 562236 | 0.540611 | 4890 | 1107.11ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9967.44 | 6228.98 | 0.0831523 | 0.119009 | 68678.9 | 0.303793 | 2560 | 667.906ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 7738.89 | 8022.73 | 0.13744 | 0.0477387 | 311253 | 0.391543 | 2560 | 845.187ms | 65103 |
| Glaze | 3(Loss) | true | 6956.29 | 8925.31 | 0.163482 | 0.291453 | 136260 | 0.435863 | 640 | 924.185ms | 65103 |
| simdjson (ondemand) | 4(Loss) | true | 6563.28 | 9459.77 | 0.102879 | 0.232608 | 121234 | 0.461929 | 1280 | 1001.75ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1647.62 | 6837.03 | 0.102193 | 0.165963 | 124974 | 1.83966 | 2560 | 689.117ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1167.63 | 9647.54 | 0.100428 | 0.0822615 | 240314 | 2.59663 | 2560 | 968.112ms | 11812 |
| Glaze | 3(Loss) | true | 904.712 | 12451.2 | 0.273951 | 0.160369 | 186162 | 3.35448 | 160 | 1248.06ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 556.274 | 20250.5 | 0.143187 | 0.0717061 | 1.07618e+06 | 5.45715 | 1280 | 2025.26ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1943.28 | 5796.81 | 0.0787789 | 0.120315 | 101978 | 1.559 | 4890 | 673.68ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1313.39 | 8576.89 | 0.0579836 | 0.0197815 | 120943 | 2.30834 | 4890 | 954.331ms | 11812 |
| Glaze | 3(Loss) | true | 1056.72 | 10660.1 | 0.0652371 | 0.197584 | 236495 | 2.86975 | 4890 | 1158.67ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 605.047 | 18618.1 | 0.111103 | 0.0410501 | 2.09231e+06 | 5.0167 | 4890 | 1955.71ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9481.54 | 1188.08 | 0.107303 | 0.39541 | 7947.42 | 0.315182 | 4890 | 122.023ms | 11812 |
| Glaze | 2(Loss) | true | 3505.15 | 3213.79 | 0.245163 | 0.0546661 | 158923 | 0.861082 | 2560 | 325.479ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10805.6 | 1042.5 | 0.265495 | 1.06762 | 2451.41 | 0.275149 | 320 | 108.353ms | 11812 |
| Glaze | 2(Loss) | true | 3838.09 | 2935 | 0.35672 | 0.513699 | 4384.62 | 0.779783 | 40 | 281.605ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2656.2 | 9115.23 | 0.297699 | 0.0402666 | 942543 | 1.1414 | 1280 | 909.14ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 2191.57 | 11047.7 | 0.171435 | 0.253805 | 918299 | 1.38384 | 2560 | 1112.62ms | 25388 |
| Glaze | 3(Loss) | true | 1515.1 | 15980.4 | 0.0847225 | 0.497636 | 896363 | 2.00291 | 4890 | 1598.46ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 1130.09 | 21424.8 | 0.0949926 | 0.134011 | 1.06036e+06 | 2.68635 | 2560 | 2152.25ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3133.21 | 7727.5 | 0.122483 | 0.204477 | 3583.33 | 0.968395 | 40 | 895.907ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 2433.2 | 9950.62 | 0.205731 | 0.498674 | 134106 | 1.24596 | 320 | 1102.6ms | 25388 |
| Glaze | 3(Loss) | true | 1726.55 | 14023.3 | 0.0690351 | 0.257489 | 239927 | 1.7574 | 2560 | 1509.88ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 1270.8 | 19052.5 | 0.453764 | 0.491818 | 298968 | 2.38998 | 40 | 2056.07ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12457.5 | 2391.17 | 0.135595 | 0.198904 | 13456 | 0.241099 | 1280 | 241.006ms | 31235 |
| Glaze | 2(Loss) | true | 5019.84 | 5934.06 | 0.192525 | 0.267857 | 83532.8 | 0.602952 | 640 | 619.506ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14028.9 | 2123.33 | 0.369892 | 0.46875 | 1850.57 | 0.21322 | 30 | 224.577ms | 31235 |
| Glaze | 2(Loss) | true | 6181.69 | 4818.75 | 0.230821 | 0.181253 | 9897.15 | 0.487886 | 80 | 508.914ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2593.34 | 4343.75 | 0.169828 | 0.222525 | 34827.9 | 1.16794 | 640 | 437.548ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 2255.97 | 4993.33 | 0.858477 | 1.01146 | 55126.4 | 1.33807 | 30 | 521.383ms | 11812 |
| Glaze | 3(Loss) | true | 1601.27 | 7034.93 | 0.269246 | 0.47655 | 1.75439e+06 | 1.89305 | 4890 | 709.379ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1181.73 | 9532.5 | 0.0692621 | 0.0524246 | 3487.34 | 2.56783 | 80 | 982.725ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2725.61 | 4132.94 | 0.156508 | 1.02491 | 204599 | 1.10951 | 4890 | 440.386ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 2307.47 | 4881.88 | 0.0809635 | 0.0384221 | 2499.61 | 1.31207 | 160 | 512.067ms | 11812 |
| Glaze | 3(Loss) | true | 1753.17 | 6425.39 | 0.399921 | 0.0838254 | 1.69039e+06 | 1.72649 | 2560 | 663.694ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1192.03 | 9450.08 | 0.236283 | 1.10415 | 638186 | 2.54333 | 1280 | 975.994ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4185.29 | 5785 | 0.145813 | 0.143843 | 2846.15 | 0.724056 | 40 | 603.102ms | 25388 |
| Jsonifier | 2(Loss) | true | 3926 | 6167.06 | 0.0641676 | 0.2054 | 76576.5 | 0.771808 | 4890 | 617.713ms | 25388 |
| Glaze | 3(Loss) | true | 2652.48 | 9128.02 | 0.856225 | 0.451476 | 2.98701e+07 | 1.14319 | 4890 | 914.127ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 2331.43 | 10385 | 0.219707 | 0.347847 | 83295.6 | 1.30069 | 160 | 1066.14ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4212.96 | 5746.99 | 0.169705 | 0.103451 | 465134 | 0.718228 | 4890 | 592.361ms | 25388 |
| Jsonifier | 2(Loss) | true | 4085.75 | 5925.94 | 0.350008 | 0.888487 | 137664 | 0.740955 | 320 | 620.514ms | 25388 |
| Glaze | 3(Loss) | true | 2857.49 | 8473.12 | 0.219682 | 0.0516605 | 55436.7 | 1.06051 | 160 | 865.742ms | 25388 |
| simdjson (ondemand) | 4(Loss) | true | 2384.62 | 10153.3 | 0.139552 | 0.229283 | 6022.99 | 1.27091 | 30 | 1051.21ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2263.26 | 45640 | 0.184547 | 0.102145 | 212828 | 1.34197 | 30 | 4702.18ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 1437.15 | 71875.2 | 0.526922 | 0.311742 | 1.83595e+08 | 2.11395 | 1280 | 7182.46ms | 108313 |
| Glaze | 3(Loss) | true | 1363.25 | 75771.1 | 0.459688 | 0.0922 | 5.93256e+08 | 2.22837 | 4890 | 7516.42ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 866.862 | 119160 | 0.787718 | 0.239387 | 5.63875e+08 | 3.50508 | 640 | 6062.46ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2912.19 | 35470 | 0.238057 | 0.0375763 | 213897 | 1.04331 | 30 | 3885.89ms | 108313 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1734.94 | 59538.1 | 0.374318 | 0.454498 | 7.94678e+06 | 1.75086 | 160 | 6327.83ms | 108313 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1731.91 | 59642.5 | 0.159953 | 0.452042 | 364045 | 1.75404 | 40 | 6302.18ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 1001.39 | 103152 | 0.268869 | 0.802544 | 9.84571e+07 | 3.03422 | 1280 | 5466.11ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13908.3 | 7426.88 | 0.285957 | 0.393965 | 72166.3 | 0.217964 | 160 | 768.193ms | 108313 |
| Glaze | 2(Loss) | true | 4158.22 | 24841.2 | 0.507568 | 0.365988 | 1.27182e+06 | 0.730359 | 80 | 2672.07ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14218.2 | 7265 | 0.168047 | 0.920559 | 11924.1 | 0.213249 | 80 | 753.052ms | 108313 |
| Glaze | 2(Loss) | true | 4835.64 | 21361.2 | 0.368451 | 0.0526932 | 495568 | 0.627342 | 80 | 2299.74ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2780 | 63010 | 0.393362 | 0.400443 | 1.843e+06 | 1.09268 | 30 | 6282.11ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 2306.93 | 75931.2 | 0.158353 | 0.212815 | 1.15661e+06 | 1.31707 | 80 | 7754.5ms | 183677 |
| Glaze | 3(Loss) | true | 1791.07 | 97800.6 | 0.393401 | 0.136093 | 1.89481e+08 | 1.6964 | 1280 | 5088.1ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 1435.5 | 122026 | 0.295481 | 0.859832 | 3.32815e+08 | 2.11674 | 2560 | 6266.22ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3516.96 | 49806.7 | 0.211987 | 0.0735638 | 334437 | 0.863786 | 30 | 5387.68ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 2646.78 | 66181.6 | 0.772167 | 0.504823 | 3.34278e+08 | 1.14768 | 1280 | 6891.36ms | 183677 |
| Glaze | 3(Loss) | true | 2050.66 | 85420.2 | 1.22593 | 0.204739 | 7.01826e+08 | 1.48161 | 640 | 8751.77ms | 183677 |
| simdjson (ondemand) | 4(Loss) | true | 1638.48 | 106909 | 0.364781 | 0.307725 | 2.43339e+07 | 1.85458 | 160 | 5641.13ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13689 | 14906.2 | 0.114598 | 0.0251636 | 93377.7 | 0.221607 | 320 | 1521.24ms | 213963 |
| Glaze | 2(Loss) | true | 3948.91 | 51672.8 | 0.411344 | 0.0846922 | 2.20924e+08 | 0.768293 | 4890 | 5149.42ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13979.8 | 14596.1 | 0.0941205 | 0.173511 | 922893 | 0.216802 | 4890 | 1469.82ms | 213963 |
| Glaze | 2(Loss) | true | 4577.46 | 44577.3 | 0.664133 | 0.299004 | 2.24377e+08 | 0.663366 | 2560 | 4506.68ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6014.09 | 17175.5 | 0.423683 | 1.02242 | 6.77817e+06 | 0.50471 | 1280 | 1731.49ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 3717.67 | 27785 | 0.232004 | 0.343084 | 332430 | 0.816845 | 80 | 2846.03ms | 108313 |
| Glaze | 3(Loss) | true | 3526.34 | 29292.5 | 0.189022 | 0.0597066 | 245259 | 0.860933 | 80 | 3008.65ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 3232.46 | 31955.6 | 0.189831 | 0.406504 | 588773 | 0.939606 | 160 | 3280.33ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6716.26 | 15379.9 | 0.738656 | 0.333928 | 6.31104e+07 | 0.451281 | 4890 | 1567.24ms | 108313 |
| Glaze | 2(Loss) | true | 4019.86 | 25696.2 | 0.282606 | 0.440721 | 421884 | 0.755122 | 80 | 2678.78ms | 108313 |
| Jsonifier (two-stage) | 3(Loss) | true | 3926.8 | 26305.2 | 0.494165 | 0.282192 | 8.26298e+07 | 0.773126 | 4890 | 2643.21ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 3587.75 | 28791.1 | 0.097648 | 0.176068 | 505852 | 0.846347 | 640 | 2952.86ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7546.76 | 23211 | 0.17458 | 0.100066 | 2.10178e+06 | 0.402366 | 1280 | 2322.32ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 5435.59 | 32226.2 | 0.0651949 | 0.0274378 | 2.1585e+06 | 0.558713 | 4890 | 3236.66ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 4795.81 | 36525.2 | 0.0981786 | 0.141397 | 3.292e+06 | 0.633284 | 2560 | 3688.94ms | 183677 |
| Glaze | 4(Loss) | true | 4603.22 | 38053.3 | 0.0949034 | 0.1755 | 39126.4 | 0.65963 | 30 | 3946.64ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8203.6 | 21352.6 | 0.169221 | 0.358748 | 1.67117e+06 | 0.36972 | 1280 | 2168ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 5739.57 | 30519.4 | 0.473802 | 0.512238 | 1.02248e+08 | 0.529022 | 4890 | 3093.14ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 5294.19 | 33086.9 | 0.236952 | 0.163129 | 3.93379e+06 | 0.573664 | 640 | 3375.1ms | 183677 |
| Glaze | 4(Loss) | true | 5057.54 | 34635 | 0.147177 | 0.108155 | 207873 | 0.600507 | 80 | 3594.23ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 687.409 | 2.54467e+06 | 0.356228 | 0.353378 | 1.31473e+10 | 4.42106 | 160 | 7887.23ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 590.086 | 2.96436e+06 | 0.240829 | 0.189268 | 1.52898e+09 | 5.15029 | 30 | 9237.97ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 373.048 | 4.68901e+06 | 0.42873 | 1.08297 | 1.21241e+10 | 8.14636 | 30 | 6959.87ms | 1834197 |
| Glaze | 4(Loss) | true | 316.175 | 5.53246e+06 | 0.244052 | 0.000293722 | 1.45845e+10 | 9.61252 | 80 | 8319.52ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 783.253 | 2.23328e+06 | 0.193582 | 0.665629 | 1.49524e+09 | 3.88005 | 80 | 7867.68ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 647.592 | 2.70113e+06 | 0.406914 | 0.248894 | 9.66463e+09 | 4.69296 | 80 | 9256.14ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 405.223 | 4.3167e+06 | 0.151141 | 0.31444 | 3.40533e+09 | 7.49994 | 80 | 6903.14ms | 1834197 |
| Glaze | 4(Loss) | true | 335.681 | 5.21097e+06 | 0.116236 | 0.958607 | 2.93498e+09 | 9.0537 | 80 | 8325.46ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1498.8 | 1.2231e+06 | 0.154456 | 0.064495 | 1.42756e+08 | 2.02745 | 40 | 7707.41ms | 1922245 |
| Glaze | 2(Loss) | true | 582.212 | 3.00344e+06 | 0.639758 | 0.322834 | 2.95364e+10 | 5.21996 | 80 | 9247.6ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1923.98 | 952814 | 0.122647 | 0.266066 | 4.36997e+08 | 1.5795 | 320 | 6002.06ms | 1922245 |
| Glaze | 2(Loss) | true | 714.408 | 2.44767e+06 | 1.14704 | 0.507808 | 2.36476e+10 | 4.25412 | 30 | 7407.81ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2064.75 | 3.39568e+06 | 0.14713 | 0.597538 | 1.99687e+09 | 1.47162 | 80 | 5073.58ms | 7351818 |
| Jsonifier | 2(Loss) | true | 1867.65 | 3.75404e+06 | 0.269753 | 0.64149 | 4.10195e+09 | 1.62726 | 40 | 5652.78ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 1334.18 | 5.2551e+06 | 0.148041 | 0.475088 | 2.42094e+09 | 2.27761 | 40 | 7919.4ms | 7351818 |
| Glaze | 4(Loss) | true | 1115.33 | 6.28624e+06 | 0.22481 | 0.0683831 | 7.98865e+09 | 2.72479 | 40 | 9343.72ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2262.49 | 3.0989e+06 | 0.24113 | 1.1221 | 4.46694e+09 | 1.34302 | 80 | 5104.88ms | 7351818 |
| Jsonifier | 2(Loss) | true | 1999.21 | 3.507e+06 | 0.158336 | 0.622092 | 1.23337e+09 | 1.51991 | 40 | 5795.2ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 1416.75 | 4.9488e+06 | 0.174394 | 0.163878 | 2.23452e+09 | 2.14483 | 30 | 7890.62ms | 7351818 |
| Glaze | 4(Loss) | true | 1188.93 | 5.89708e+06 | 0.16474 | 0.0435786 | 7.55024e+09 | 2.55617 | 80 | 9302.22ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3355.29 | 2.84768e+06 | 0.908313 | 0.182058 | 5.35231e+10 | 0.905763 | 80 | 8867.89ms | 10018896 |
| Glaze | 2(Loss) | true | 1254.55 | 7.54871e+06 | 0.187947 | 0.130096 | 6.03861e+09 | 2.42243 | 30 | 5349.58ms | 9930228 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6590.27 | 1.44983e+06 | 0.373226 | 0.276207 | 9.36971e+09 | 0.461082 | 320 | 9089.54ms | 10018896 |
| Glaze | 2(Loss) | true | 3276.81 | 2.89007e+06 | 0.263742 | 0.0813549 | 9.29593e+09 | 0.92737 | 160 | 9028.53ms | 9930228 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 28921.8 | 60481.3 | 0.321243 | 0.754394 | 1.84594e+08 | 0.10504 | 4890 | 6025.79ms | 1834197 |
| Glaze | 2(Loss) | true | 15889.2 | 110089 | 0.399271 | 0.00904726 | 4.94611e+08 | 0.191232 | 2560 | 5632.21ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 4825.85 | 362470 | 0.889866 | 0.369205 | 4.16153e+08 | 0.629638 | 40 | 9323.43ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 4118.35 | 424740 | 0.153568 | 0.043575 | 3.40358e+07 | 0.737927 | 80 | 5394.41ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 29630.3 | 59035 | 0.346189 | 0.0275185 | 6.68292e+06 | 0.102524 | 160 | 6014.94ms | 1834197 |
| Glaze | 2(Loss) | true | 16378.5 | 106800 | 0.259763 | 1.01946 | 2.30897e+06 | 0.185489 | 30 | 5663.64ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 4829.04 | 362231 | 0.318783 | 0.222858 | 8.53376e+08 | 0.62924 | 640 | 9233.68ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 4072.69 | 429501 | 0.108294 | 0.0119339 | 6.92284e+07 | 0.746158 | 320 | 5448.03ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 27382.7 | 256047 | 0.120883 | 0.632184 | 1.22625e+08 | 0.110963 | 1280 | 6542.44ms | 7351818 |
| Glaze | 2(Loss) | true | 17443.7 | 401935 | 0.22245 | 0.655108 | 5.11631e+08 | 0.174195 | 640 | 5146.04ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 10156.7 | 690307 | 0.256186 | 0.0444444 | 9.38248e+07 | 0.29919 | 30 | 8823.44ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 8519.25 | 822988 | 0.559344 | 0.0896929 | 8.47627e+08 | 0.356677 | 40 | 5188.42ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 27560.5 | 254394 | 0.0892299 | 0.364069 | 3.29774e+07 | 0.110247 | 640 | 6474.53ms | 7351818 |
| Glaze | 2(Loss) | true | 17759.3 | 394792 | 0.670346 | 0.291495 | 2.80153e+08 | 0.171107 | 40 | 5050.75ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 9908.77 | 707579 | 0.88104 | 0.107258 | 6.21815e+09 | 0.306653 | 160 | 8806.72ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 8636.19 | 811844 | 0.0992207 | 0.212777 | 2.07635e+08 | 0.351846 | 320 | 5139.24ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1264.78 | 490546 | 0.151432 | 0.0406906 | 1.76581e+08 | 2.40284 | 320 | 6229.6ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1074.77 | 577270 | 0.391888 | 0.276185 | 3.27538e+09 | 2.82752 | 640 | 7310.12ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 894.202 | 693842 | 0.190359 | 0.194134 | 2.79119e+08 | 3.39839 | 160 | 8859.86ms | 650573 |
| Glaze | 4(Loss) | true | 678.378 | 914586 | 0.123145 | 0.0473692 | 4.0591e+08 | 4.47984 | 320 | 5759ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1353.5 | 458394 | 0.195474 | 0.189743 | 2.56926e+08 | 2.24511 | 320 | 6229.02ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1159.5 | 535089 | 0.157376 | 0.77564 | 4.53847e+08 | 2.62065 | 640 | 7277.32ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 1039.32 | 596960 | 0.393003 | 0.0418964 | 1.65121e+08 | 2.92415 | 30 | 8077.91ms | 650573 |
| Glaze | 4(Loss) | true | 763.12 | 813024 | 0.126933 | 0.308385 | 1.70403e+08 | 3.98278 | 160 | 5328.96ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1412.77 | 444023 | 0.222213 | 0.0788869 | 2.9206e+07 | 2.1507 | 30 | 5631.83ms | 657773 |
| Glaze | 2(Loss) | true | 843.915 | 726280 | 0.239972 | 0.201435 | 9.72031e+08 | 3.60012 | 320 | 9295.91ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1762.45 | 355925 | 0.356447 | 0.11206 | 2.06024e+09 | 1.72429 | 1280 | 9030.82ms | 657773 |
| Glaze | 2(Loss) | true | 1132.46 | 541225 | 0.374712 | 0.301062 | 2.63228e+09 | 2.68357 | 640 | 6857.5ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1715.11 | 592835 | 0.18556 | 0.25546 | 4.84059e+07 | 1.77196 | 40 | 7669.71ms | 1066167 |
| Jsonifier | 2(Loss) | true | 1440.39 | 705904 | 0.732927 | 0.377355 | 8.5657e+09 | 2.10985 | 320 | 8830.03ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 1401.78 | 725348 | 0.416815 | 0.0308808 | 2.92502e+09 | 2.16787 | 320 | 9243.47ms | 1066167 |
| Glaze | 4(Loss) | true | 987.257 | 1.0299e+06 | 0.541451 | 1.51687 | 9.95082e+09 | 3.07823 | 320 | 6486.1ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1795.12 | 566411 | 0.370531 | 0.321553 | 2.81898e+09 | 1.69272 | 640 | 7628.35ms | 1066167 |
| simdjson (ondemand) | 2(Loss) | true | 1617.25 | 628707 | 0.31486 | 0.807106 | 2.50791e+09 | 1.87901 | 640 | 8385.48ms | 1066167 |
| Jsonifier | 3(Loss) | true | 1572.03 | 646793 | 0.361786 | 0.0170099 | 1.64269e+08 | 1.9331 | 30 | 8784.53ms | 1066167 |
| Glaze | 4(Loss) | true | 1099.73 | 924568 | 0.573614 | 0.559043 | 9.00052e+09 | 2.76348 | 320 | 6021.84ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2032.93 | 582187 | 0.645207 | 0.618375 | 4.51516e+09 | 1.4944 | 320 | 7450.65ms | 1241040 |
| Glaze | 2(Loss) | true | 1390.59 | 840778 | 0.427348 | 0.0943469 | 4.1312e+09 | 2.18496 | 320 | 5294.24ms | 1225970 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2823.92 | 419115 | 0.449697 | 0.986321 | 2.27346e+09 | 1.07605 | 640 | 5340.45ms | 1241040 |
| Glaze | 2(Loss) | true | 1950.26 | 599497 | 0.601912 | 0.566573 | 4.16668e+09 | 1.55825 | 320 | 7599ms | 1225970 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3376.33 | 183760 | 0.37121 | 0.0673192 | 1.19119e+09 | 0.899995 | 2560 | 9359.01ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 2615.64 | 237202 | 0.173337 | 0.143808 | 1.08193e+08 | 1.16182 | 640 | 6125.04ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 2091.94 | 296584 | 0.345876 | 0.284102 | 1.68366e+08 | 1.45259 | 160 | 7723.81ms | 650573 |
| Glaze | 4(Loss) | true | 1971.31 | 314731 | 0.358198 | 0.733567 | 1.62681e+09 | 1.54157 | 1280 | 8035.7ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3453.12 | 179674 | 0.281823 | 0.22027 | 6.56389e+08 | 0.879695 | 2560 | 9184.26ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 2609.93 | 237721 | 0.764985 | 0.093116 | 1.05826e+09 | 1.16412 | 320 | 6082.46ms | 650573 |
| simdjson (ondemand) | 3(Loss) | true | 2242.91 | 276620 | 0.583878 | 0.740201 | 2.0869e+08 | 1.35486 | 80 | 7153.34ms | 650573 |
| Glaze | 4(Loss) | true | 2081.85 | 298020 | 0.659817 | 0.193681 | 2.47468e+09 | 1.45968 | 640 | 7525.07ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3911.18 | 259966 | 0.508565 | 0.469502 | 2.23736e+09 | 0.776949 | 1280 | 6610.1ms | 1066167 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3907.07 | 260240 | 0.199064 | 0.0551077 | 1.07348e+07 | 0.777748 | 40 | 6808.12ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 3086.31 | 329447 | 0.396171 | 0.204352 | 2.18045e+09 | 0.984557 | 1280 | 8391.11ms | 1066167 |
| Glaze | 4(Loss) | true | 2707 | 375609 | 0.425629 | 0.562109 | 3.27148e+09 | 1.12257 | 1280 | 9538.5ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3945.26 | 257721 | 0.444961 | 0.260292 | 1.68327e+09 | 0.769957 | 1280 | 6580.74ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 3843.96 | 264512 | 0.820779 | 1.45299 | 7.54163e+08 | 0.790174 | 160 | 6823.48ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 3344.91 | 303978 | 0.507816 | 0.0467538 | 1.52502e+09 | 0.908374 | 640 | 7792.81ms | 1066167 |
| Glaze | 4(Loss) | true | 2820.77 | 360461 | 0.440556 | 0.689105 | 3.22796e+09 | 1.07735 | 1280 | 9164.24ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 898.906 | 9.11162e+06 | 0.558709 | 0.60494 | 1.03663e+11 | 3.38101 | 40 | 6438.37ms | 8588350 |
| Glaze | 2(Loss) | true | 780.997 | 1.04872e+07 | 0.726796 | 0.175271 | 2.32384e+11 | 3.89149 | 40 | 7451.52ms | 8588350 |
| Jsonifier (two-stage) | 3(Loss) | true | 757.763 | 1.08088e+07 | 0.550865 | 0.981367 | 1.41809e+11 | 4.01081 | 40 | 7604.16ms | 8588350 |
| simdjson (ondemand) | 4(Loss) | true | 682.767 | 1.1996e+07 | 0.673295 | 1.134 | 2.60943e+11 | 4.45137 | 40 | 8398.3ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1508.06 | 5.43115e+06 | 0.577501 | 4.58275 | 2.95128e+10 | 2.01534 | 30 | 5038.61ms | 8588350 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1196.1 | 6.84766e+06 | 1.42437 | 1.20429 | 3.8053e+11 | 2.54098 | 40 | 5957.18ms | 8588350 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1181.65 | 6.93142e+06 | 0.49272 | 2.22285 | 4.66557e+10 | 2.57198 | 40 | 6198.91ms | 8588350 |
| simdjson (ondemand) | 4(Loss) | true | 995.424 | 8.22814e+06 | 0.683198 | 0.91461 | 1.26403e+11 | 3.05317 | 40 | 6867.06ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3900.87 | 2.09971e+06 | 1.6129 | 0.76367 | 4.58769e+10 | 0.779058 | 40 | 6436.3ms | 8588566 |
| Glaze | 2(Loss) | true | 1528.71 | 5.35792e+06 | 0.908747 | 0.856922 | 7.11212e+10 | 1.9881 | 30 | 8017.88ms | 8588562 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8950.99 | 915061 | 0.648097 | 1.28317 | 5.6273e+09 | 0.339396 | 160 | 5884.62ms | 8588566 |
| Glaze | 2(Loss) | true | 4661.8 | 1.75698e+06 | 0.685693 | 0.463414 | 2.32227e+10 | 0.651835 | 160 | 5459.51ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 978.897 | 1.01105e+07 | 0.67068 | 2.36445 | 1.83923e+11 | 3.10472 | 40 | 7086.92ms | 10377903 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 889.6 | 1.11254e+07 | 0.475196 | 0.00196993 | 1.11798e+11 | 3.41647 | 40 | 7905.91ms | 10377903 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 883.604 | 1.12009e+07 | 0.469969 | 0.19376 | 1.10841e+11 | 3.43961 | 40 | 7987.03ms | 10377903 |
| simdjson (ondemand) | 4(Loss) | true | 806.595 | 1.22703e+07 | 0.773235 | 0.132473 | 2.70055e+11 | 3.76799 | 30 | 8553.9ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1627.77 | 6.0802e+06 | 0.827425 | 0.178382 | 7.59301e+10 | 1.86708 | 30 | 5483.66ms | 10377903 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1315.8 | 7.52174e+06 | 0.502987 | 0.107604 | 5.72545e+10 | 2.30975 | 40 | 6577.53ms | 10377903 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1308.71 | 7.56251e+06 | 0.288681 | 0.387517 | 1.42984e+10 | 2.32225 | 30 | 6630.95ms | 10377903 |
| simdjson (ondemand) | 4(Loss) | true | 1200.39 | 8.2449e+06 | 0.488153 | 0.177934 | 4.85965e+10 | 2.53179 | 30 | 6979.46ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2511.52 | 4.20674e+06 | 0.580181 | 0.940469 | 4.76551e+10 | 1.21005 | 80 | 6304.03ms | 11078530 |
| Glaze | 2(Loss) | true | 1595.3 | 6.62277e+06 | 0.830118 | 0.0434549 | 9.06734e+10 | 1.90509 | 30 | 9880.99ms | 11078526 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7503.37 | 1.40808e+06 | 0.764627 | 0.455236 | 3.70937e+10 | 0.404873 | 320 | 8836.67ms | 11078530 |
| Glaze | 2(Loss) | true | 4627.86 | 2.28298e+06 | 0.947506 | 1.26235 | 3.74333e+10 | 0.656602 | 80 | 7112.21ms | 11078526 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5525.15 | 1.4824e+06 | 0.353488 | 0.324367 | 8.78678e+09 | 0.550003 | 320 | 9382.96ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 4457.2 | 1.83759e+06 | 1.28191 | 0.00344643 | 1.66469e+10 | 0.681809 | 30 | 5673.85ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 3848.93 | 2.12799e+06 | 0.453776 | 0.0658036 | 1.49191e+10 | 0.789543 | 160 | 6583.14ms | 8588350 |
| Glaze | 4(Loss) | true | 3382.08 | 2.42173e+06 | 1.24017 | 0.467267 | 2.70604e+10 | 0.898589 | 30 | 7476.06ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6468.94 | 1.26612e+06 | 0.392772 | 0.22653 | 9.89224e+08 | 0.46976 | 40 | 8782.81ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 5097.3 | 1.60683e+06 | 0.463748 | 1.21724 | 1.66581e+09 | 0.596155 | 30 | 5406.72ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 4317.44 | 1.89707e+06 | 0.443398 | 0.675858 | 1.13207e+10 | 0.703874 | 160 | 6219.1ms | 8588350 |
| Glaze | 4(Loss) | true | 3725.53 | 2.19847e+06 | 0.453448 | 0.644371 | 1.59007e+10 | 0.815732 | 160 | 7161.28ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6150.48 | 1.60916e+06 | 0.701714 | 0.276087 | 5.10013e+09 | 0.494078 | 40 | 5079.3ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 5013.58 | 1.97407e+06 | 0.562501 | 0.170497 | 3.69906e+09 | 0.606106 | 30 | 6201.83ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 4354.65 | 2.27278e+06 | 0.808739 | 0.247978 | 2.70284e+10 | 0.697879 | 80 | 7050.2ms | 10377903 |
| Glaze | 4(Loss) | true | 3773.76 | 2.62262e+06 | 0.601644 | 0.0307993 | 1.99177e+10 | 0.805301 | 80 | 8156.02ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6954.07 | 1.42322e+06 | 0.986387 | 0.148828 | 7.88307e+09 | 0.436983 | 40 | 9765.14ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 5618.78 | 1.76144e+06 | 0.55861 | 0.113037 | 2.90452e+09 | 0.540814 | 30 | 5900.04ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 4822.84 | 2.05214e+06 | 0.800902 | 0.0206534 | 2.16104e+10 | 0.630105 | 80 | 6724.88ms | 10377903 |
| Glaze | 4(Loss) | true | 4043.68 | 2.44756e+06 | 0.51192 | 0.340062 | 2.51182e+10 | 0.751559 | 160 | 7953.47ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1464.62 | 304022 | 0.625669 | 0.148235 | 2.31567e+09 | 2.07463 | 640 | 7751.64ms | 466906 |
| Glaze | 2(Loss) | true | 1190.7 | 373962 | 0.671179 | 0.143184 | 8.06381e+09 | 2.55193 | 1280 | 9488.41ms | 466906 |
| Jsonifier (two-stage) | 3(Loss) | true | 1144 | 389226 | 0.463514 | 0.0682781 | 2.0831e+09 | 2.65596 | 640 | 9952.8ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 930.043 | 478769 | 0.252289 | 0.577311 | 2.33437e+08 | 3.26738 | 160 | 6190.46ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2304.45 | 193225 | 1.01839 | 0.372876 | 1.23909e+09 | 1.31857 | 320 | 5873.25ms | 466906 |
| Glaze | 2(Loss) | true | 1691.87 | 263186 | 0.892888 | 0.182058 | 3.53428e+09 | 1.79609 | 640 | 7662.03ms | 466906 |
| Jsonifier (two-stage) | 3(Loss) | true | 1662 | 267916 | 0.171417 | 0.0195918 | 6.74928e+07 | 1.82845 | 320 | 7850.9ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 1248.91 | 356532 | 0.756692 | 0.109268 | 2.32909e+09 | 2.43321 | 320 | 9917.87ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14766.6 | 30738.6 | 0.202449 | 0.411058 | 4.9569e+06 | 0.205605 | 1280 | 3108.15ms | 475954 |
| Glaze | 2(Loss) | true | 4767.56 | 95207 | 1.42233 | 0.334821 | 1.17359e+09 | 0.637011 | 640 | 9088.57ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15093.1 | 30073.6 | 0.306115 | 0.218324 | 4.1443e+07 | 0.201156 | 4890 | 3002.1ms | 475954 |
| Glaze | 2(Loss) | true | 5695.28 | 79698.5 | 0.766455 | 0.0410896 | 4.77621e+08 | 0.5334 | 1280 | 7933.12ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1650.32 | 364934 | 0.261338 | 0.744136 | 1.16425e+09 | 1.84129 | 1280 | 9334.47ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 1495.85 | 402621 | 0.262451 | 0.262566 | 1.78652e+08 | 2.03147 | 160 | 5200.03ms | 631514 |
| Glaze | 3(Loss) | true | 1432.58 | 420403 | 0.121379 | 0.526361 | 1.66646e+08 | 2.12119 | 640 | 5329.55ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 1199.7 | 502007 | 0.776366 | 0.00809186 | 4.86074e+09 | 2.5329 | 320 | 6360.9ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2338.85 | 257502 | 0.49575 | 0.329446 | 2.08592e+09 | 1.29921 | 1280 | 7405.9ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 2014.99 | 298890 | 0.600588 | 0.629111 | 2.06232e+09 | 1.50808 | 640 | 8585.1ms | 631514 |
| Glaze | 3(Loss) | true | 1954.69 | 308110 | 0.236095 | 0.0486602 | 1.58747e+07 | 1.55479 | 30 | 8773.7ms | 631514 |
| simdjson (ondemand) | 4(Loss) | true | 1668.32 | 360997 | 0.546466 | 0.437601 | 1.16749e+08 | 1.82155 | 30 | 5124.54ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7145.48 | 95610 | 0.268917 | 0.161694 | 3.2326e+08 | 0.425164 | 4890 | 9536.79ms | 716365 |
| Glaze | 2(Loss) | true | 1738.45 | 392982 | 0.301317 | 0.583867 | 8.97374e+08 | 1.74713 | 640 | 5005.81ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7301.14 | 93571.6 | 0.0539772 | 0.122217 | 1.24743e+07 | 0.416174 | 4890 | 9437.07ms | 716365 |
| Glaze | 2(Loss) | true | 3269.91 | 208929 | 0.308629 | 0.426177 | 5.32206e+08 | 0.92938 | 1280 | 5366.87ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9989.77 | 44573.2 | 0.4269 | 0.393541 | 9.26916e+07 | 0.30406 | 2560 | 4456.28ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 7341.43 | 60652.5 | 0.279587 | 0.0921393 | 1.15025e+06 | 0.413899 | 40 | 6099.36ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 4337.49 | 102658 | 0.395974 | 0.281697 | 1.32192e+07 | 0.700517 | 80 | 5250.55ms | 466906 |
| Glaze | 4(Loss) | true | 3091.97 | 144010 | 0.191963 | 0.231039 | 1.95642e+08 | 0.982805 | 2560 | 7406.45ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10679.4 | 41694.7 | 0.0888 | 0.146966 | 3.50936e+06 | 0.284383 | 2560 | 4325.46ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 7694.49 | 57869.5 | 0.182483 | 0.291025 | 7.13718e+06 | 0.39482 | 640 | 5969.53ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 4562.96 | 97585 | 0.198155 | 0.433629 | 1.49567e+06 | 0.665903 | 40 | 5147.73ms | 466906 |
| Glaze | 4(Loss) | true | 3214.11 | 138538 | 0.209236 | 0.446878 | 1.34441e+07 | 0.945419 | 160 | 7230.79ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11095.8 | 54278 | 0.109263 | 0.0561475 | 1.7199e+07 | 0.273796 | 4890 | 5463.62ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 8639.49 | 69710 | 0.204864 | 0.076566 | 815795 | 0.351687 | 40 | 7124.74ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 5379.5 | 111954 | 0.0910336 | 0.0279054 | 3.32381e+06 | 0.56489 | 320 | 5734.06ms | 631514 |
| Glaze | 4(Loss) | true | 3681.14 | 163607 | 0.322563 | 0.128192 | 8.35513e+06 | 0.82559 | 30 | 8509.74ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11657.7 | 51661.9 | 0.149 | 0.614404 | 1.8961e+06 | 0.260566 | 320 | 5358.33ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 8731.99 | 68971.6 | 0.314708 | 0.102956 | 1.50766e+07 | 0.347892 | 320 | 7069.62ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 5571.26 | 108101 | 0.154799 | 0.0216858 | 8.96072e+06 | 0.545381 | 320 | 5596.49ms | 631514 |
| Glaze | 4(Loss) | true | 3757.61 | 160277 | 0.113395 | 0.639062 | 4.2281e+07 | 0.80863 | 1280 | 8335.53ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 769.823 | 660242 | 0.727381 | 0.147369 | 7.38041e+09 | 3.9476 | 320 | 8395.4ms | 532959 |
| Glaze | 2(Loss) | true | 750.096 | 677605 | 0.690688 | 0.472407 | 1.40184e+10 | 4.05138 | 640 | 8618.44ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 656.378 | 774355 | 0.587239 | 0.214184 | 3.30849e+09 | 4.62989 | 160 | 9879.02ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 586.559 | 866528 | 0.641187 | 0.0279774 | 2.46959e+09 | 5.18127 | 80 | 5483.73ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1(Tie) | true | 990.328 | 513233 | 0.539972 | 0.536059 | 4.91533e+09 | 3.06864 | 640 | 8106.02ms | 532959 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 989.745 | 513536 | 0.522982 | 0.693507 | 2.30815e+09 | 3.07045 | 320 | 7995.07ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 815.065 | 623593 | 0.279624 | 0.726234 | 1.94595e+09 | 3.7285 | 640 | 9520.97ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 735.127 | 691404 | 0.311985 | 0.288612 | 3.72238e+08 | 4.13397 | 80 | 5102.52ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3581.59 | 150642 | 1.16091 | 1.02495 | 2.4467e+08 | 0.847556 | 80 | 7774.5ms | 565748 |
| Glaze | 2(Loss) | true | 1673.9 | 322326 | 0.267225 | 0.543345 | 1.18703e+08 | 1.81443 | 160 | 8049.18ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10499.8 | 51385.6 | 0.535652 | 1.39486 | 3.70474e+08 | 0.28916 | 4890 | 5099.61ms | 565748 |
| Glaze | 2(Loss) | true | 3494.14 | 154413 | 0.108579 | 0.395298 | 1.79901e+07 | 0.869521 | 640 | 8027.68ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 955.782 | 703231 | 0.337546 | 1.19982 | 3.60614e+09 | 3.17963 | 640 | 8982.69ms | 704785 |
| Glaze | 2(Loss) | true | 895.355 | 750691 | 1.19835 | 1.56273 | 5.17928e+10 | 3.39412 | 640 | 9443.07ms | 704785 |
| Jsonifier (two-stage) | 3(Loss) | true | 845.9 | 794580 | 0.443421 | 0.598807 | 3.72416e+08 | 3.59283 | 30 | 5064.69ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 775.784 | 866395 | 0.190587 | 0.227752 | 4.36254e+08 | 3.91721 | 160 | 5477.08ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1202.21 | 559084 | 0.204394 | 0.0435612 | 4.17871e+08 | 2.52767 | 320 | 8627.17ms | 704785 |
| Glaze | 2(Loss) | true | 1135.76 | 591794 | 0.585389 | 0.595251 | 3.84043e+09 | 2.67565 | 320 | 9103.42ms | 704785 |
| Jsonifier (two-stage) | 3(Loss) | true | 1019.88 | 659037 | 0.221413 | 0.0122323 | 6.81357e+08 | 2.97964 | 320 | 9856.73ms | 704785 |
| simdjson (ondemand) | 4(Loss) | true | 959.859 | 700244 | 0.25174 | 0.101112 | 2.48595e+08 | 3.16614 | 80 | 5104.52ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3637.35 | 216213 | 0.142861 | 0.467322 | 6.10622e+07 | 0.835312 | 640 | 5545.48ms | 824646 |
| Glaze | 2(Loss) | true | 2003.94 | 392449 | 0.152865 | 0.142977 | 2.30335e+08 | 1.51572 | 640 | 9955.88ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 3851.95 | 204168 | 0.451833 | 0.0931475 | 1.3616e+08 | 0.788732 | 160 | 5258.51ms | 824646 |
| Jsonifier | 2(Loss) | true | 3466.19 | 226890 | 1.09202 | 0.288585 | 2.45555e+08 | 0.876632 | 40 | 5875.03ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3391.52 | 149865 | 0.127939 | 0.211306 | 2.35282e+07 | 0.896026 | 640 | 7698.4ms | 532959 |
| Jsonifier (two-stage) | 2(Loss) | true | 3195.63 | 159051 | 0.071058 | 0.101304 | 3.26994e+07 | 0.950961 | 2560 | 8129ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 2959.12 | 171764 | 0.0736465 | 0.159858 | 4.09645e+07 | 1.02698 | 2560 | 8768.47ms | 532959 |
| Glaze | 4(Loss) | true | 2602.63 | 195290 | 0.0764282 | 0.0252965 | 5.70308e+07 | 1.16767 | 2560 | 10002.2ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3917.84 | 129732 | 0.0828079 | 0.191717 | 2.95446e+07 | 0.775592 | 2560 | 7312.14ms | 532959 |
| Jsonifier (two-stage) | 2(Loss) | true | 3814.6 | 133243 | 0.14102 | 0.162561 | 2.25961e+07 | 0.796599 | 640 | 7478.87ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 3476.03 | 146221 | 0.121918 | 0.00683942 | 2.03392e+07 | 0.87423 | 640 | 8132.22ms | 532959 |
| Glaze | 4(Loss) | true | 2913.53 | 174451 | 0.173862 | 0.1058 | 5.88762e+07 | 1.04301 | 640 | 9651.54ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4049.83 | 165966 | 0.0719285 | 0.158321 | 1.82411e+07 | 0.750391 | 1280 | 8483.7ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 3690.91 | 182105 | 0.199869 | 0.0761643 | 8.47842e+07 | 0.82337 | 640 | 9315.16ms | 704785 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 3684.21 | 182437 | 0.101882 | 0.0481135 | 4.42213e+07 | 0.824857 | 1280 | 9369.93ms | 704785 |
| Glaze | 4(Loss) | true | 2906.6 | 231244 | 0.100206 | 0.0703238 | 6.87295e+07 | 1.04558 | 1280 | 5903.2ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4664.1 | 144108 | 0.0941218 | 0.0893681 | 2.35488e+07 | 0.651497 | 1280 | 8061.33ms | 704785 |
| Jsonifier (two-stage) | 2(Loss) | true | 4360.66 | 154136 | 0.185265 | 0.0559883 | 6.52361e+06 | 0.696927 | 80 | 8669.3ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 4237.79 | 158605 | 0.0678845 | 0.113115 | 1.48384e+07 | 0.717087 | 1280 | 8768.22ms | 704785 |
| Glaze | 4(Loss) | true | 3205.93 | 209654 | 0.124898 | 0.0733143 | 8.77669e+07 | 0.947917 | 1280 | 5688.91ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1659.55 | 1512.5 | 0.183047 | 0.665557 | 1226.42 | 1.81276 | 160 | 155.258ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1307.12 | 1920.31 | 0.320138 | 0.469712 | 12093.9 | 2.30576 | 320 | 202.807ms | 2632 |
| Glaze | 3(Loss) | true | 1054.65 | 2380 | 0.46814 | 0.140252 | 3724.14 | 2.85509 | 30 | 241.594ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 899.667 | 2790 | 0.28117 | 0.119617 | 2461.54 | 3.36283 | 40 | 292.995ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2308.11 | 1087.5 | 0.587826 | 0.229358 | 1634.62 | 1.28989 | 40 | 138.537ms | 2632 |
| Glaze | 2(Loss) | true | 1807.84 | 1388.44 | 0.160095 | 0.537273 | 6324.37 | 1.65605 | 1280 | 166.333ms | 2632 |
| Jsonifier (two-stage) | 3(Loss) | true | 1702.1 | 1474.69 | 0.178203 | 0.0635324 | 2209.93 | 1.76393 | 320 | 182.149ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1302.8 | 1926.67 | 0.365238 | 0.0351304 | 242144 | 2.311 | 4890 | 224.002ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9744.89 | 257.578 | 0.536512 | 0.512975 | 2444.48 | 0.289849 | 1280 | 28.6378ms | 2632 |
| Glaze | 2(Loss) | true | 3637.78 | 690 | 0.807371 | 0 | 931.034 | 0.818883 | 30 | 70.9771ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11237.8 | 223.359 | 0.529689 | 0.59817 | 1791.68 | 0.247417 | 1280 | 24.8253ms | 2632 |
| Glaze | 2(Loss) | true | 4348.41 | 577.239 | 0.181206 | 0.144519 | 5350.12 | 0.675855 | 4890 | 60.5578ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1788.75 | 1796.72 | 0.46465 | 0.0608378 | 44605.8 | 1.68144 | 640 | 182.015ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 1551.93 | 2070.9 | 0.0845235 | 0.448727 | 14982.4 | 1.94096 | 4890 | 212.33ms | 3370 |
| Glaze | 3(Loss) | true | 1243.28 | 2585 | 0.218704 | 0.289296 | 2556.96 | 2.42806 | 80 | 270.408ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 1133.08 | 2836.41 | 0.17626 | 0.323962 | 15996.5 | 2.66444 | 640 | 294.817ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2377.63 | 1351.72 | 0.279518 | 0.104143 | 9136.32 | 1.26294 | 640 | 168.174ms | 3370 |
| Glaze | 2(Loss) | true | 1988.48 | 1616.25 | 0.256801 | 0.858034 | 1378.16 | 1.51574 | 80 | 189.184ms | 3370 |
| Jsonifier (two-stage) | 3(Loss) | true | 1937.53 | 1658.75 | 0.333904 | 0.673653 | 2454.11 | 1.54785 | 80 | 196.863ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 1634.57 | 1966.2 | 0.12135 | 0.295884 | 27838.5 | 1.84182 | 4890 | 225.361ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9629.32 | 360.798 | 0.251309 | 0.00630965 | 4020.23 | 0.300193 | 4890 | 39.825ms | 3643 |
| Glaze | 2(Loss) | true | 4019.52 | 873.594 | 0.189613 | 1.53455 | 7024.2 | 0.741291 | 2560 | 91.3879ms | 3682 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11085.1 | 313.415 | 0.213854 | 0.657727 | 2196.76 | 0.258189 | 4890 | 34.7853ms | 3643 |
| Glaze | 2(Loss) | true | 4724.23 | 743.281 | 0.343837 | 0.528318 | 4180.14 | 0.626331 | 640 | 81.0673ms | 3682 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2785.58 | 901.094 | 1.2381 | 0.2508 | 318631 | 1.06873 | 2560 | 91.3029ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2497.58 | 1005 | 0.347255 | 0.165563 | 487.179 | 1.19724 | 40 | 110.5ms | 2632 |
| Glaze | 3(Loss) | true | 1632.4 | 1537.66 | 0.317746 | 1.25426 | 15277.8 | 1.83442 | 640 | 161.45ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1375.77 | 1824.48 | 0.415691 | 0.769827 | 281272 | 2.18728 | 4890 | 187.667ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3391.99 | 740 | 0.744835 | 0.680272 | 2430.38 | 0.871799 | 80 | 86.4149ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2901.82 | 865 | 0.620385 | 0.289855 | 2303.8 | 1.03125 | 80 | 102.098ms | 2632 |
| Glaze | 3(Loss) | true | 2820.3 | 890 | 0.302176 | 0.140647 | 1157.23 | 1.05196 | 160 | 101.804ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 2399.83 | 1045.94 | 0.459191 | 0.510511 | 7381.56 | 1.245 | 320 | 117.118ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2870.34 | 1119.69 | 0.212451 | 0.237795 | 7243.06 | 1.04145 | 1280 | 117.315ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 2792.78 | 1150.78 | 0.269708 | 0.367948 | 6165.27 | 1.06919 | 640 | 122.698ms | 3370 |
| Glaze | 3(Loss) | true | 1827.41 | 1758.71 | 0.747893 | 0.457661 | 442902 | 1.64721 | 2560 | 183.331ms | 3370 |
| simdjson (ondemand) | 4(Loss) | true | 1778 | 1807.58 | 0.290937 | 0.788465 | 35399.9 | 1.69275 | 1280 | 186.95ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3343.44 | 961.25 | 0.570215 | 0.12987 | 2403.48 | 0.891907 | 80 | 111.499ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 3239.32 | 992.147 | 0.106313 | 1.47419 | 5440.47 | 0.921543 | 4890 | 111.832ms | 3370 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 3044.89 | 1055.5 | 0.139937 | 0.000643293 | 10668.2 | 0.980797 | 4890 | 117.207ms | 3370 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 3031.96 | 1060 | 0.519979 | 0 | 2430.38 | 0.983446 | 80 | 122.939ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 632.071 | 7473.12 | 0.31001 | 0.573757 | 85877 | 4.80086 | 160 | 782.16ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 620.652 | 7610.62 | 0.133647 | 0.302931 | 16553.1 | 4.88402 | 160 | 782.925ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 380.114 | 12426.7 | 0.211095 | 0.267523 | 20643.7 | 7.98732 | 30 | 1292.42ms | 4953 |
| Glaze | 4(Loss) | true | 354.421 | 13327.5 | 0.279658 | 0.0750892 | 111133 | 8.56294 | 80 | 1375.61ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 771.979 | 6118.75 | 0.273485 | 0.823893 | 44803.5 | 3.92567 | 160 | 769.396ms | 4953 |
| Jsonifier | 2(Loss) | true | 752.335 | 6278.52 | 0.173133 | 0.357147 | 302493 | 4.02598 | 2560 | 779.777ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 422.902 | 11169.4 | 0.170627 | 0.557056 | 58112.8 | 7.17207 | 160 | 1274.83ms | 4953 |
| Glaze | 4(Loss) | true | 391.691 | 12059.4 | 0.224496 | 0.704593 | 117270 | 7.74654 | 160 | 1362.08ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1727.55 | 2555.94 | 0.21138 | 0.652227 | 18681.4 | 1.74745 | 640 | 266.218ms | 4630 |
| Glaze | 2(Loss) | true | 1160.77 | 3803.95 | 0.1503 | 0.0728165 | 159843 | 2.60479 | 4890 | 390.67ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1755.45 | 2515.31 | 0.236587 | 0.11194 | 11332.2 | 1.71233 | 320 | 258.586ms | 4630 |
| Glaze | 2(Loss) | true | 1266.1 | 3487.5 | 0.1833 | 2.07317 | 1634.62 | 2.3789 | 40 | 366.866ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1360.57 | 8342.54 | 0.158117 | 0.109217 | 445446 | 2.22851 | 2560 | 850.605ms | 11902 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1359.87 | 8346.83 | 1.41175 | 0.596414 | 6.78993e+07 | 2.22918 | 4890 | 829.651ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 867.863 | 13078.8 | 0.17607 | 0.0710329 | 678762 | 3.49619 | 1280 | 1342.68ms | 11902 |
| Glaze | 4(Loss) | true | 757.045 | 14993.3 | 0.696171 | 0.133215 | 326851 | 4.01046 | 30 | 1566.31ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1689.71 | 6717.5 | 0.308295 | 0.111773 | 68622.6 | 1.79332 | 160 | 822.122ms | 11902 |
| Jsonifier | 2(Loss) | true | 1631.72 | 6956.25 | 0.422035 | 0.256722 | 551604 | 1.85727 | 640 | 851.073ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 988.758 | 11479.7 | 0.123767 | 0.174525 | 129196 | 3.06707 | 640 | 1325.22ms | 11902 |
| Glaze | 4(Loss) | true | 833.788 | 13613.3 | 0.178665 | 0.849721 | 17747.1 | 3.63802 | 30 | 1560.93ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4103.12 | 3438.75 | 0.194777 | 0.0545554 | 14355.8 | 0.736153 | 320 | 344.63ms | 14795 |
| Glaze | 2(Loss) | true | 3010.85 | 4686.25 | 0.280308 | 0.133191 | 27608.5 | 1.00596 | 160 | 486.329ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4352.19 | 3241.95 | 0.181716 | 0.07476 | 44423.1 | 0.693213 | 1280 | 329.973ms | 14795 |
| Glaze | 2(Loss) | true | 3338.24 | 4226.67 | 0.224977 | 0.0788022 | 2712.64 | 0.905941 | 30 | 437.852ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17360.5 | 272.086 | 0.657015 | 0.685151 | 15626.9 | 0.162954 | 4890 | 29.3397ms | 4953 |
| Glaze | 2(Loss) | true | 12207 | 386.953 | 0.385063 | 0.201491 | 5683.56 | 0.236532 | 2560 | 40.1204ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 8197.05 | 576.25 | 0.886355 | 0.21645 | 2087.03 | 0.36034 | 80 | 61.2596ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 6206.01 | 761.125 | 0.152098 | 0.525169 | 6553.45 | 0.477973 | 4890 | 77.7871ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 22360 | 211.25 | 1.68287 | 0.588235 | 1011.08 | 0.134913 | 80 | 25.5402ms | 4953 |
| Glaze | 2(Loss) | true | 13479.3 | 350.43 | 0.494094 | 0.609351 | 7674.69 | 0.211115 | 2560 | 37.3381ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 8582.18 | 550.391 | 0.526738 | 0.0425653 | 10758.3 | 0.341239 | 1280 | 57.0778ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 6673.45 | 707.812 | 0.246103 | 0.0882223 | 1942 | 0.444056 | 640 | 73.4356ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 23054.3 | 492.344 | 0.231763 | 0.158932 | 833.309 | 0.12709 | 640 | 52.4103ms | 11902 |
| Glaze | 2(Loss) | true | 16215.2 | 700 | 0 | 0 | 0 | 0.183025 | 30 | 72.9209ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 12405.1 | 915 | 0.309482 | 0.136799 | 1283.02 | 0.24037 | 160 | 95.4885ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 9816.76 | 1156.25 | 0.340251 | 0 | 2476.42 | 0.304947 | 160 | 119.194ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 24895.1 | 455.938 | 0.609657 | 0.47749 | 2472.47 | 0.116976 | 320 | 47.7037ms | 11902 |
| Glaze | 2(Loss) | true | 16633.8 | 682.383 | 0.166292 | 0.0171703 | 3296.39 | 0.176725 | 2560 | 70.1951ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 12682.3 | 895 | 0.193119 | 0.13986 | 477.987 | 0.233666 | 160 | 91.6816ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 10234.4 | 1109.06 | 0.144925 | 0.0844595 | 826.705 | 0.292791 | 320 | 114.573ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 915.865 | 3356.05 | 0.0847503 | 0.156931 | 39559.4 | 3.29992 | 4890 | 338.833ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 743.877 | 4131.99 | 0.103515 | 0.142547 | 46834.6 | 4.06648 | 2560 | 417.288ms | 3223 |
| Glaze | 3(Loss) | true | 635.471 | 4836.88 | 0.108142 | 0.00807533 | 70042.6 | 4.76352 | 2560 | 486.844ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 542.119 | 5669.78 | 0.186154 | 0.0845044 | 544736 | 5.589 | 4890 | 570.83ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1287.75 | 2386.88 | 0.14962 | 0.0654193 | 16324.9 | 2.34212 | 1280 | 305.912ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 973.506 | 3157.34 | 0.201876 | 0.143721 | 52002.3 | 3.10238 | 1280 | 386.596ms | 3223 |
| Glaze | 3(Loss) | true | 824.046 | 3730 | 0.318775 | 0.44484 | 4241.38 | 3.664 | 30 | 438.382ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 695.774 | 4417.66 | 0.149887 | 0.194154 | 28060.2 | 4.35043 | 640 | 505.286ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7922.81 | 387.955 | 0.190372 | 0.137611 | 2667.32 | 0.365531 | 4890 | 40.8826ms | 3223 |
| Glaze | 2(Loss) | true | 3410.48 | 901.25 | 0.50299 | 0.138504 | 1643.99 | 0.860472 | 80 | 95.3239ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9190.2 | 334.453 | 0.296479 | 0.418702 | 2517.09 | 0.312211 | 2560 | 36.4282ms | 3223 |
| Glaze | 2(Loss) | true | 4331.53 | 709.609 | 0.204561 | 0.121252 | 5394.14 | 0.682545 | 2560 | 75.3448ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1371.04 | 4061.52 | 0.118059 | 0.123915 | 58859 | 2.20612 | 2560 | 412.317ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1307.16 | 4260 | 0.289146 | 0.0781861 | 4551.72 | 2.31582 | 30 | 441.346ms | 5839 |
| Glaze | 3(Loss) | true | 1012.28 | 5500.94 | 0.234937 | 0.0625284 | 53447.4 | 2.99201 | 320 | 563.016ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 953.731 | 5838.65 | 0.0910485 | 0.161127 | 138191 | 3.17615 | 4890 | 592.025ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1806.49 | 3082.5 | 0.256799 | 0.134989 | 2506.41 | 1.671 | 40 | 380.369ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1656.83 | 3360.94 | 0.144263 | 0.264293 | 30091.4 | 1.82425 | 1280 | 406.854ms | 5839 |
| Glaze | 3(Loss) | true | 1234.38 | 4511.17 | 0.204889 | 0.443571 | 218703 | 2.45185 | 2560 | 520.798ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 1211.13 | 4597.77 | 0.105328 | 0.0517985 | 60038 | 2.49913 | 2560 | 517.198ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7810.53 | 847.137 | 0.133865 | 0.0704655 | 6288.59 | 0.380813 | 4890 | 85.7278ms | 6938 |
| Glaze | 2(Loss) | true | 4386.95 | 1513.03 | 0.155877 | 0.0709982 | 27199.9 | 0.683071 | 4890 | 153.086ms | 6960 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8554.35 | 773.477 | 0.161237 | 0.105943 | 3981.66 | 0.346798 | 2560 | 78.8851ms | 6938 |
| Glaze | 2(Loss) | true | 5390.58 | 1231.33 | 0.269394 | 0.24806 | 14084.2 | 0.554987 | 1280 | 127.904ms | 6960 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6201.65 | 495.625 | 0.237421 | 0.522897 | 3544.74 | 0.472252 | 2560 | 52.3567ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 4238.44 | 725.194 | 0.138495 | 0.291575 | 4932.72 | 0.699657 | 4890 | 74.4496ms | 3223 |
| Glaze | 3(Loss) | true | 3861.73 | 795.938 | 0.202322 | 0.894942 | 829.839 | 0.767827 | 320 | 82.9479ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 3299.23 | 931.641 | 0.252627 | 0.00838504 | 7090.35 | 0.902229 | 1280 | 95.8064ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6753.05 | 455.156 | 0.502931 | 0.512295 | 3353.65 | 0.425354 | 640 | 48.1722ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 4543.23 | 676.544 | 0.167606 | 0.356505 | 6287.5 | 0.647922 | 4890 | 69.8881ms | 3223 |
| Glaze | 3(Loss) | true | 4286.69 | 717.031 | 0.222013 | 0.857143 | 3243.72 | 0.683216 | 1280 | 75.3569ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 3842.12 | 800 | 0 | 0 | 0 | 0.777614 | 40 | 84.4123ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9521.35 | 584.844 | 0.414181 | 1.60152 | 7510.53 | 0.309882 | 1280 | 62.0257ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 6956.55 | 800.469 | 1.20184 | 0.0585938 | 59233 | 0.424804 | 640 | 83.9535ms | 5839 |
| Glaze | 3(Loss) | true | 5491.28 | 1014.06 | 0.140153 | 0.293618 | 2585.52 | 0.543592 | 1280 | 104.378ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 5136.18 | 1084.17 | 0.31038 | 0.284553 | 55372.2 | 0.581437 | 4890 | 111.519ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10708.7 | 520 | 1.42843 | 0 | 1655.17 | 0.274311 | 30 | 57.6091ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 7413.86 | 751.094 | 0.447161 | 0.0415887 | 28877.3 | 0.399782 | 2560 | 77.757ms | 5839 |
| Glaze | 3(Loss) | true | 6098.29 | 913.125 | 0.212647 | 0.205761 | 1206.5 | 0.48823 | 320 | 94.2709ms | 5839 |
| simdjson (ondemand) | 4(Loss) | true | 5908.23 | 942.5 | 0.590111 | 0.789474 | 2474.68 | 0.502428 | 80 | 100.664ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1340.22 | 3456.13 | 0.146783 | 0.39266 | 125846 | 2.25511 | 4890 | 351.362ms | 4857 |
| Glaze | 2(Loss) | true | 1077.21 | 4300 | 0.203967 | 0 | 3076.92 | 2.80821 | 40 | 450.471ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 1035.19 | 4474.53 | 0.140724 | 0.70685 | 25375.4 | 2.92243 | 640 | 451.585ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 733.727 | 6312.97 | 0.0937056 | 0.43502 | 89585.6 | 4.12909 | 2560 | 636.561ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2100.6 | 2205.08 | 0.177195 | 0.497074 | 39083.2 | 1.43496 | 2560 | 276.175ms | 4857 |
| Glaze | 2(Loss) | true | 1801.4 | 2571.33 | 0.166 | 0.00911411 | 46641.5 | 1.6744 | 2560 | 302.466ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 1398.12 | 3313.01 | 0.112743 | 0.0389243 | 35715.8 | 2.16138 | 2560 | 380.517ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 1008.97 | 4590.84 | 0.176862 | 0.680748 | 322375 | 2.99876 | 4890 | 505.636ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9441.01 | 490.625 | 0.487939 | 0.383632 | 3667.84 | 0.309917 | 640 | 50.5429ms | 4857 |
| Glaze | 2(Loss) | true | 3746.81 | 1236.25 | 0.482509 | 0.101215 | 2846.52 | 0.799369 | 80 | 125.561ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10534.7 | 439.688 | 0.591247 | 0.389381 | 8650.41 | 0.275032 | 1280 | 45.9115ms | 4857 |
| Glaze | 2(Loss) | true | 4781 | 968.834 | 0.149345 | 0.417667 | 10237.3 | 0.622584 | 4890 | 99.6991ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1563.31 | 4087.85 | 0.108247 | 0.0983275 | 50125.9 | 1.93524 | 2560 | 415.547ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1353.58 | 4721.23 | 0.105686 | 0.0897777 | 121746 | 2.23642 | 4890 | 478.082ms | 6701 |
| Glaze | 3(Loss) | true | 1255.34 | 5090.7 | 0.238657 | 0.12277 | 721793 | 2.41113 | 4890 | 511.211ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 987.287 | 6472.86 | 0.128052 | 0.373309 | 335948 | 3.06821 | 4890 | 651.814ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2204.6 | 2898.75 | 0.255957 | 0.38961 | 17616 | 1.36992 | 320 | 338.668ms | 6701 |
| Glaze | 2(Loss) | true | 1920.53 | 3327.5 | 0.134938 | 0.075188 | 6451.41 | 1.56626 | 320 | 372.769ms | 6701 |
| Jsonifier (two-stage) | 3(Loss) | true | 1816.79 | 3517.5 | 0.173541 | 0.0711238 | 2981.01 | 1.66374 | 80 | 403.886ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 1390.77 | 4595 | 0.320813 | 0.108932 | 8692.31 | 2.17285 | 40 | 515.827ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7459.12 | 943.047 | 0.300166 | 0.15765 | 10256.5 | 0.40021 | 1280 | 99.304ms | 7376 |
| Glaze | 2(Loss) | true | 3719.39 | 1891.25 | 0.367322 | 1.13636 | 7721.7 | 0.808862 | 160 | 201.036ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7867.8 | 894.062 | 0.163721 | 0.104969 | 685.639 | 0.377569 | 320 | 91.1947ms | 7376 |
| Glaze | 2(Loss) | true | 3138.14 | 2241.55 | 0.388766 | 1.2274 | 371351 | 0.95612 | 4890 | 228.33ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3777.37 | 1226.25 | 0.284556 | 0.306748 | 1948.11 | 0.793146 | 160 | 127.153ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 2935.42 | 1577.97 | 0.327712 | 0.227228 | 34228.9 | 1.0248 | 1280 | 163.304ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 2424.97 | 1910.12 | 0.0959644 | 0.0166515 | 16430.5 | 1.24233 | 4890 | 194.418ms | 4857 |
| Glaze | 4(Loss) | true | 2186.19 | 2118.75 | 0.223622 | 0.176678 | 1795.89 | 1.37887 | 80 | 222.853ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4497.08 | 1030 | 0.712427 | 0.322581 | 2153.85 | 0.66103 | 40 | 121.121ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 3388.56 | 1366.95 | 0.107036 | 0.05712 | 5480.36 | 0.88448 | 2560 | 157.816ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 3310.97 | 1398.98 | 0.402966 | 0.117135 | 40679.2 | 0.905845 | 1280 | 155.137ms | 4857 |
| Glaze | 4(Loss) | true | 2755.13 | 1681.23 | 0.239435 | 0.00136839 | 79238.4 | 1.08962 | 4890 | 184.544ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4199.14 | 1521.88 | 0.157552 | 0.164541 | 1839.73 | 0.714283 | 320 | 156.026ms | 6701 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 3575.14 | 1787.5 | 0.251276 | 3.92442 | 1613.92 | 0.842783 | 80 | 186.382ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 3163.77 | 2019.92 | 0.127519 | 0.630309 | 16984.8 | 0.952843 | 2560 | 207.791ms | 6701 |
| Glaze | 4(Loss) | true | 2402.47 | 2660 | 0.146058 | 0.234412 | 2415.09 | 1.25789 | 160 | 271.573ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4914.94 | 1300.23 | 0.178007 | 0.0180288 | 6856.86 | 0.609776 | 1280 | 153.329ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 4296.18 | 1487.5 | 0.228926 | 0.833333 | 1855.35 | 0.699006 | 160 | 168.761ms | 6701 |
| Jsonifier (two-stage) | 3(Loss) | true | 4049.47 | 1578.12 | 0.222421 | 0.276461 | 1971.31 | 0.743578 | 160 | 176.104ms | 6701 |
| Glaze | 4(Loss) | true | 3017.76 | 2117.66 | 0.242563 | 0.795776 | 16886.5 | 0.999749 | 640 | 230.013ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1311.69 | 1229.45 | 0.22094 | 0.235669 | 9444.58 | 2.28217 | 1280 | 130.247ms | 1691 |
| Glaze | 2(Loss) | true | 1192.36 | 1352.5 | 0.340943 | 0.60437 | 13608.8 | 2.50674 | 640 | 138.478ms | 1691 |
| Jsonifier (two-stage) | 3(Loss) | true | 1034.95 | 1558.2 | 0.20395 | 0.235094 | 12927.2 | 2.9012 | 1280 | 165.02ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 737.639 | 2186.25 | 0.253992 | 0.171233 | 2466.77 | 4.06902 | 80 | 226.79ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1950.22 | 826.914 | 0.122076 | 0.287329 | 2608.68 | 1.52404 | 2560 | 110.57ms | 1691 |
| Glaze | 2(Loss) | true | 1708.36 | 943.984 | 0.201011 | 0.600526 | 9217.41 | 1.74524 | 2560 | 121.423ms | 1691 |
| Jsonifier (two-stage) | 3(Loss) | true | 1365.22 | 1181.25 | 0.222892 | 0.13245 | 4436.62 | 2.19319 | 640 | 144.189ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 909.824 | 1772.5 | 0.451136 | 0.79291 | 2557.69 | 3.30115 | 40 | 212.138ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9517.67 | 200 | 0 | 0 | 0 | 0.293262 | 40 | 23.2766ms | 1996 |
| Glaze | 2(Loss) | true | 4028.64 | 472.5 | 0.992077 | 0 | 3515.72 | 0.726879 | 160 | 49.5261ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12090.2 | 157.444 | 0.456578 | 0.713651 | 2526.91 | 0.223513 | 4890 | 18.7187ms | 1996 |
| Glaze | 2(Loss) | true | 5703.47 | 333.75 | 0.560477 | 0.470367 | 2239.44 | 0.491473 | 640 | 42.6856ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1397.2 | 1472.97 | 0.224258 | 0.348837 | 6983.35 | 2.14964 | 640 | 154.1ms | 2158 |
| Glaze | 2(Loss) | true | 1307.2 | 1574.38 | 0.253412 | 0.434783 | 2546.78 | 2.30263 | 160 | 165.06ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 1225.02 | 1680 | 0.436785 | 0.982318 | 2153.85 | 2.47092 | 40 | 177.438ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 942.429 | 2183.75 | 0.250337 | 0.0572082 | 2390.82 | 3.21068 | 80 | 231.984ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1987.83 | 1035.31 | 0.183867 | 0.0904704 | 2319.15 | 1.50078 | 640 | 132.425ms | 2158 |
| Glaze | 2(Loss) | true | 1722.48 | 1194.81 | 0.312995 | 0.492909 | 68387.8 | 1.73628 | 4890 | 142.07ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 1622.89 | 1268.12 | 0.299689 | 0.0492611 | 2310.93 | 1.84788 | 160 | 156.541ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 1125.28 | 1828.91 | 0.14957 | 0.315108 | 9578.16 | 2.67039 | 1280 | 215.094ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9133.81 | 299.243 | 0.226339 | 0.375129 | 2243.24 | 0.311727 | 4890 | 34.1044ms | 2866 |
| Glaze | 2(Loss) | true | 3654.57 | 747.894 | 0.291673 | 0.0204819 | 23269.2 | 0.81079 | 4890 | 78.6403ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10735 | 254.609 | 0.972292 | 0.897833 | 7844.26 | 0.263959 | 1280 | 28.6592ms | 2866 |
| Glaze | 2(Loss) | true | 4888.95 | 559.062 | 0.596104 | 0.959368 | 3553.98 | 0.593703 | 320 | 64.6997ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4574.93 | 352.5 | 1.59387 | 0.704225 | 2525.32 | 0.634905 | 80 | 39.4075ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 4057.01 | 397.5 | 0.892253 | 0 | 1006.33 | 0.718244 | 80 | 45.1596ms | 1691 |
| Glaze | 3(Loss) | true | 3510.56 | 459.375 | 0.847876 | 0.13587 | 2427.28 | 0.829986 | 160 | 50.3084ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 3123.8 | 516.25 | 0.80398 | 0.241546 | 1378.16 | 0.934913 | 80 | 56.3895ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5453.66 | 295.703 | 0.174923 | 0.0791975 | 684.929 | 0.5153 | 2560 | 35.2937ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 4746.4 | 339.766 | 0.404086 | 0.343721 | 2412.77 | 0.605691 | 1280 | 43.3689ms | 1691 |
| Glaze | 3(Loss) | true | 4343.87 | 371.25 | 0.966822 | 0 | 2061.32 | 0.650148 | 160 | 44.1609ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 3868.46 | 416.875 | 0.359349 | 0.527506 | 1436.23 | 0.750896 | 640 | 47.5368ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4935.88 | 416.953 | 0.266756 | 0.0748923 | 3166.95 | 0.587982 | 2560 | 43.645ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 4402.2 | 467.5 | 0.816858 | 0.268097 | 2333.33 | 0.660617 | 160 | 50.6315ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 3714.44 | 554.062 | 0.502449 | 0.339559 | 4960 | 0.794556 | 640 | 58.9349ms | 2158 |
| Glaze | 4(Loss) | true | 3661.26 | 562.109 | 0.241317 | 0.0416782 | 2355.2 | 0.802095 | 1280 | 60.7152ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5870.82 | 350.552 | 0.449665 | 0.739576 | 12150.4 | 0.486932 | 4890 | 41.5547ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 5106.95 | 402.986 | 0.162692 | 0.218265 | 2101.94 | 0.567253 | 4890 | 44.4876ms | 2158 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 4624.78 | 445 | 0.886603 | 0.280112 | 2490.57 | 0.628438 | 160 | 51.7769ms | 2158 |
| Glaze STATISTICAL TIE DID NOT CONVERGE | -(Tie) | false | 4441.79 | 463.333 | 1.93134 | 3.73134 | 2402.3 | 0.651344 | 30 | 53.748ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1573.92 | 2660 | 0.153477 | 0.467727 | 2666.67 | 1.9164 | 160 | 277.408ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1119.42 | 3740 | 0.187866 | 0.465735 | 3949.37 | 2.69706 | 80 | 387.54ms | 4390 |
| Glaze | 3(Loss) | true | 945.063 | 4430 | 0.3596 | 0.254597 | 40603.8 | 3.20469 | 160 | 460.916ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 582.583 | 7186.33 | 0.170352 | 0.0488971 | 191830 | 5.20204 | 1280 | 740.308ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1925.44 | 2174.38 | 0.178897 | 0.0863061 | 2420.99 | 1.5634 | 160 | 265.235ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1269.7 | 3297.34 | 0.261586 | 1.17542 | 47614.2 | 2.38283 | 640 | 379.235ms | 4390 |
| Glaze | 3(Loss) | true | 1131.26 | 3700.86 | 0.194748 | 1.02587 | 132981 | 2.67313 | 2560 | 421.353ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 617.326 | 6781.88 | 0.453771 | 0.416435 | 303056 | 4.90985 | 320 | 731.888ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9316.56 | 449.375 | 0.882325 | 0.139276 | 2515.33 | 0.311575 | 160 | 49.6503ms | 4390 |
| Glaze | 2(Loss) | true | 3502.54 | 1195.31 | 0.15434 | 0.0653168 | 4356.43 | 0.853013 | 1280 | 123.698ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9968.17 | 420 | 0.376756 | 0.298507 | 1602.5 | 0.291878 | 640 | 44.3637ms | 4390 |
| Glaze | 2(Loss) | true | 4150.31 | 1008.75 | 0.401896 | 0.123762 | 1314.87 | 0.709473 | 80 | 107.295ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2580.65 | 3465.62 | 0.109851 | 1.11017 | 18551.6 | 1.17274 | 1280 | 358.841ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2103.75 | 4251.25 | 0.0977975 | 0.147232 | 2765.72 | 1.43917 | 160 | 436.095ms | 9378 |
| Glaze | 3(Loss) | true | 1493.45 | 5988.52 | 1.05533 | 0.406673 | 5.11243e+06 | 2.02874 | 1280 | 611.153ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1150.37 | 7774.53 | 0.328394 | 0.734907 | 417175 | 2.63515 | 640 | 797.332ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3083.99 | 2900 | 0.213853 | 0.229358 | 1538.46 | 0.980817 | 40 | 347.411ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2364.07 | 3783.12 | 0.308771 | 0.296492 | 43664.2 | 1.27874 | 320 | 430.171ms | 9378 |
| Glaze | 3(Loss) | true | 1661.44 | 5383.01 | 0.261915 | 0.898388 | 508875 | 1.82223 | 2560 | 592.046ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 1236.45 | 7233.28 | 0.30323 | 0.0194452 | 307889 | 2.45088 | 640 | 801.149ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11972.2 | 917.734 | 0.163976 | 0.315969 | 2898.69 | 0.248181 | 1280 | 98.1497ms | 11521 |
| Glaze | 2(Loss) | true | 4641.49 | 2367.19 | 0.17394 | 0.717586 | 43401.2 | 0.646066 | 2560 | 240.222ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13941.9 | 788.078 | 0.140798 | 0.352116 | 6020.64 | 0.213451 | 4890 | 81.7387ms | 11521 |
| Glaze | 2(Loss) | true | 5830 | 1884.61 | 0.245113 | 2.49788 | 54628.2 | 0.514334 | 2560 | 206.714ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2451.91 | 1707.5 | 0.607307 | 0.146199 | 4301.28 | 1.22876 | 40 | 186.291ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2004.22 | 2088.91 | 0.213724 | 0.454207 | 12756.2 | 1.50377 | 640 | 215.103ms | 4390 |
| Glaze | 3(Loss) | true | 1572.07 | 2663.12 | 0.154814 | 0.258824 | 2719.73 | 1.91841 | 160 | 273.234ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1127 | 3714.84 | 0.219188 | 0.219197 | 169729 | 2.68294 | 2560 | 381.099ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2499.48 | 1675 | 0.669579 | 0.224383 | 20125.8 | 1.20246 | 160 | 182.145ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2195.55 | 1906.88 | 0.180816 | 0.424282 | 1902.12 | 1.37175 | 160 | 212.851ms | 4390 |
| Glaze | 3(Loss) | true | 1776.7 | 2356.41 | 0.235871 | 0.192665 | 19771.1 | 1.69257 | 640 | 253.875ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1219.41 | 3433.33 | 0.254964 | 0.292113 | 2298.85 | 2.47624 | 30 | 358.386ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3863.31 | 2315 | 0.256016 | 0.107875 | 2810.13 | 0.782236 | 80 | 241.838ms | 9378 |
| Jsonifier | 2(Loss) | true | 3690.03 | 2423.71 | 0.110924 | 0.832694 | 18503.6 | 0.817525 | 2560 | 251.569ms | 9378 |
| Glaze | 3(Loss) | true | 2675.71 | 3342.5 | 0.229024 | 0.300075 | 18752.4 | 1.12924 | 320 | 349.426ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 2283.7 | 3916.25 | 0.115307 | 0.481078 | 1631.33 | 1.32526 | 80 | 407.42ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4107.26 | 2177.5 | 0.270645 | 0.114679 | 2778.48 | 0.734477 | 80 | 240.349ms | 9378 |
| Jsonifier | 2(Loss) | true | 3878.36 | 2306.02 | 0.128984 | 0.43212 | 11324.2 | 0.776613 | 1280 | 249.917ms | 9378 |
| Glaze | 3(Loss) | true | 2941.96 | 3040 | 0.258048 | 0.327869 | 2461.54 | 1.03038 | 40 | 327.341ms | 9378 |
| simdjson (ondemand) | 4(Loss) | true | 2479.73 | 3606.67 | 0.184843 | 0.459982 | 1333.33 | 1.21932 | 30 | 387.285ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2379.14 | 1871.56 | 0.313095 | 0.233217 | 21975.6 | 1.26717 | 640 | 193.119ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1484 | 3000.47 | 0.145774 | 0.636448 | 24487.7 | 2.03546 | 1280 | 309.685ms | 4669 |
| Glaze | 3(Loss) | true | 1345.23 | 3310 | 0.183045 | 0.227101 | 2936.71 | 2.24472 | 80 | 343.673ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 908.098 | 4903.33 | 0.119092 | 0.809171 | 1022.99 | 3.33457 | 30 | 516.732ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2848.88 | 1562.97 | 0.167382 | 0.059946 | 8760.53 | 1.05283 | 1280 | 180.187ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1682.38 | 2646.67 | 0.39413 | 0.379267 | 3264.37 | 1.79792 | 30 | 299.21ms | 4669 |
| Glaze | 3(Loss) | true | 1631.4 | 2729.38 | 0.136273 | 0.0229043 | 2213.44 | 1.85126 | 160 | 301.859ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 981.71 | 4535.66 | 0.471361 | 0.0249694 | 1.17012e+06 | 3.08037 | 2560 | 475.221ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12680.5 | 351.145 | 0.214465 | 0.703447 | 2773.28 | 0.227 | 4890 | 38.0987ms | 4669 |
| Glaze | 2(Loss) | true | 3954.94 | 1125.86 | 0.338475 | 1.17268 | 18588 | 0.755261 | 1280 | 125.369ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14842.4 | 300 | 0 | 0 | 0 | 0.196523 | 30 | 33.7125ms | 4669 |
| Glaze | 2(Loss) | true | 3428.45 | 1298.75 | 1.55867 | 0.478927 | 32783.2 | 0.861582 | 80 | 104.14ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2830.93 | 2672.11 | 0.150494 | 0.102226 | 20699.2 | 1.06728 | 1280 | 274.623ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 2347.41 | 3222.5 | 0.235376 | 0.389408 | 2301.28 | 1.28965 | 40 | 331.447ms | 7932 |
| Glaze | 3(Loss) | true | 1742.98 | 4340 | 0.180752 | 0.076864 | 2461.54 | 1.7364 | 40 | 450.747ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 1442.24 | 5245 | 0.249482 | 0.379867 | 27396.2 | 2.1023 | 160 | 540.013ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3151.89 | 2400 | 0.199776 | 0.138696 | 689.655 | 0.953354 | 30 | 270.188ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 2578.46 | 2933.75 | 0.18131 | 0.212585 | 18108 | 1.17131 | 640 | 319.085ms | 7932 |
| Glaze | 3(Loss) | true | 1964.34 | 3850.94 | 0.23919 | 0.411489 | 108600 | 1.53977 | 1280 | 411.706ms | 7932 |
| simdjson (ondemand) | 4(Loss) | true | 1632.71 | 4633.12 | 0.0871158 | 1.71042 | 2606.53 | 1.85179 | 160 | 493.546ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10366.6 | 850.859 | 0.200384 | 0.33858 | 3720.92 | 0.287183 | 1280 | 89.098ms | 9249 |
| Glaze | 2(Loss) | true | 3011.54 | 2928.92 | 0.43645 | 0.631128 | 799082 | 1.00238 | 4890 | 291.601ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11209.6 | 786.875 | 0.358493 | 0.0793651 | 1273.19 | 0.265276 | 160 | 83.0879ms | 9249 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3237.59 | 2724.42 | 0.648946 | 3.38578 | 1.52853e+06 | 0.928297 | 4890 | 275.907ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6498.82 | 685.156 | 0.316489 | 0.711989 | 6018.74 | 0.455515 | 1280 | 71.7257ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 3758.89 | 1184.58 | 0.132253 | 0.189203 | 12001.9 | 0.796044 | 4890 | 123.004ms | 4669 |
| Glaze | 3(Loss) | true | 3451.5 | 1290.08 | 0.20867 | 0.595955 | 9275.99 | 0.870715 | 1280 | 134.003ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 3376.46 | 1318.75 | 0.359279 | 0.659134 | 1795.89 | 0.894204 | 80 | 138.941ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7367.45 | 604.375 | 0.342052 | 0.360639 | 2735.13 | 0.399993 | 640 | 64.2865ms | 4669 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 4142.05 | 1075 | 0.645 | 0.154799 | 1923.08 | 0.717755 | 40 | 115.083ms | 4669 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 4088.42 | 1089.1 | 0.142532 | 0.204023 | 6168.79 | 0.724744 | 2560 | 117.339ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 4038.74 | 1102.5 | 0.226757 | 0.376506 | 250 | 0.741235 | 40 | 119.673ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7665.15 | 986.875 | 0.244346 | 0.457053 | 7442.92 | 0.388967 | 1280 | 104.139ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 5432.35 | 1392.5 | 0.39731 | 1.24113 | 1224.36 | 0.549083 | 40 | 139.594ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 4965.78 | 1523.33 | 0.515582 | 0 | 1850.57 | 0.606703 | 30 | 157.062ms | 7932 |
| Glaze | 4(Loss) | true | 4516.15 | 1675 | 0.290852 | 0.149477 | 1898.73 | 0.664174 | 80 | 170.618ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8012.76 | 944.062 | 0.298949 | 0.265516 | 5097.71 | 0.36802 | 640 | 96.6861ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 6091.23 | 1241.88 | 0.266589 | 0 | 3507.45 | 0.492892 | 320 | 130.924ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 5717.18 | 1323.12 | 0.252717 | 0.522317 | 1788.92 | 0.524358 | 160 | 136.731ms | 7932 |
| Glaze | 4(Loss) | true | 5451.92 | 1387.5 | 0.371036 | 0.180505 | 2120.25 | 0.549995 | 80 | 145.458ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 557.906 | 7870 | 0.124109 | 0 | 2862.07 | 5.44128 | 30 | 810.443ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 457.177 | 9603.98 | 0.133492 | 0.119722 | 210391 | 6.63415 | 1280 | 965.42ms | 4604 |
| simdjson (ondemand) | 3(Loss) | true | 324.345 | 13537.2 | 0.148958 | 0.168234 | 130117 | 9.35183 | 320 | 1383.74ms | 4604 |
| Glaze | 4(Loss) | true | 282.089 | 15565 | 0.413991 | 0.614092 | 332177 | 10.7563 | 80 | 1583.81ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 684.754 | 6412.11 | 0.465952 | 0.0815661 | 1.1426e+06 | 4.42457 | 1280 | 768.078ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 575.125 | 7634.38 | 0.152309 | 0.0491441 | 43266.1 | 5.26876 | 320 | 907.026ms | 4604 |
| simdjson (ondemand) | 3(Loss) | true | 350.172 | 12538.7 | 0.18953 | 0.0856025 | 2.76166e+06 | 8.66289 | 4890 | 1379.76ms | 4604 |
| Glaze | 4(Loss) | true | 316.987 | 13851.4 | 0.129473 | 0.21387 | 823359 | 9.57101 | 2560 | 1552.54ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2548.09 | 1840.66 | 0.105314 | 0.508847 | 9619.72 | 1.17963 | 2560 | 193.229ms | 4918 |
| Glaze | 2(Loss) | true | 938.94 | 4676.25 | 0.231049 | 0 | 18677.7 | 3.22137 | 160 | 483.543ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2819.04 | 1663.75 | 0.342214 | 0.075188 | 2593.35 | 1.07271 | 80 | 176.061ms | 4918 |
| Glaze | 2(Loss) | true | 1031.49 | 4256.67 | 0.216175 | 0.0782473 | 2540.23 | 2.93779 | 30 | 444.282ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1689.61 | 10298.1 | 0.250794 | 0.592186 | 106726 | 1.79484 | 160 | 1053.05ms | 18245 |
| Jsonifier | 2(Loss) | true | 1531.25 | 11363.1 | 0.218987 | 0.388998 | 99071.9 | 1.98056 | 160 | 1178.56ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 1202.27 | 14472.5 | 0.207499 | 0.0864454 | 72145.6 | 2.52209 | 80 | 1487.51ms | 18245 |
| Glaze | 4(Loss) | true | 976.351 | 17821.2 | 0.150365 | 0.19601 | 114892 | 3.10829 | 160 | 1828.54ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2014.64 | 8636.67 | 0.196144 | 0.115652 | 8609.2 | 1.50501 | 30 | 995.369ms | 18245 |
| Jsonifier | 2(Loss) | true | 1791.95 | 9710 | 0.545508 | 0.180552 | 224456 | 1.6927 | 80 | 1127.76ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 1309.35 | 13288.9 | 0.162129 | 0.125968 | 594169 | 2.31674 | 1280 | 1465.14ms | 18245 |
| Glaze | 4(Loss) | true | 1056.27 | 16472.9 | 0.891308 | 0.569412 | 5.5187e+07 | 2.87316 | 2560 | 1787.14ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7155.94 | 3317.5 | 0.183401 | 0.0753012 | 1480.77 | 0.421164 | 40 | 341.995ms | 24893 |
| Glaze | 2(Loss) | true | 2983.72 | 7856.07 | 1.37097 | 0.0519796 | 5.67253e+07 | 1.01543 | 4890 | 781.404ms | 24579 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7480.05 | 3173.75 | 0.177777 | 0.0886962 | 20374 | 0.404255 | 640 | 328.3ms | 24893 |
| Glaze | 2(Loss) | true | 3613.85 | 6486.25 | 0.770248 | 0.445219 | 199682 | 0.837788 | 80 | 680.156ms | 24579 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8912.33 | 492.656 | 0.897507 | 0.0317058 | 12512.5 | 0.329341 | 640 | 53.1189ms | 4604 |
| Glaze | 2(Loss) | true | 6450.15 | 680.716 | 0.172572 | 0.15285 | 6748.11 | 0.459855 | 4890 | 70.4949ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 3747.12 | 1171.76 | 0.247612 | 0.843811 | 21550.6 | 0.799547 | 2560 | 124.06ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 3089.87 | 1421 | 0.116316 | 0.277455 | 13359.2 | 0.971223 | 4890 | 144.197ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10774.8 | 407.5 | 0.512596 | 0.30581 | 698.113 | 0.272326 | 160 | 45.5659ms | 4604 |
| Glaze | 2(Loss) | true | 7317.86 | 600 | 0 | 0 | 0 | 0.392405 | 30 | 67.1618ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 4108.27 | 1068.75 | 0.487946 | 0.116822 | 2175.63 | 0.721177 | 80 | 112.773ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 3342.52 | 1313.59 | 0.260593 | 0.461757 | 14998.8 | 0.896993 | 1280 | 141.426ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17604.7 | 988.359 | 0.156597 | 0.110786 | 6132.52 | 0.169568 | 2560 | 101.529ms | 18245 |
| Glaze | 2(Loss) | true | 12484.2 | 1393.75 | 0.195401 | 0.0897666 | 593.354 | 0.238125 | 80 | 145.733ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 9923.83 | 1753.33 | 0.528371 | 0.381679 | 2574.71 | 0.301507 | 30 | 181.598ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 7984.99 | 2179.06 | 0.25933 | 0.357245 | 20437.3 | 0.377746 | 640 | 224.233ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19155.2 | 908.359 | 0.131632 | 0.492653 | 1829.99 | 0.155471 | 1280 | 98.5502ms | 18245 |
| Glaze | 2(Loss) | true | 13316.2 | 1306.67 | 0.354494 | 0.254453 | 643.678 | 0.224801 | 30 | 140.585ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 10313.9 | 1687.03 | 0.12435 | 0.451779 | 5633.09 | 0.291626 | 1280 | 174.024ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 8290.55 | 2098.75 | 0.133851 | 0.415184 | 631.329 | 0.362971 | 80 | 218.793ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 710.212 | 1636.88 | 0.1694 | 0.383289 | 2460.42 | 4.22695 | 320 | 167.574ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 664.302 | 1750 | 0.530558 | 0.379507 | 2586.21 | 4.53421 | 30 | 188.438ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 359.256 | 3235.94 | 0.391898 | 0.125386 | 51463.1 | 8.41756 | 320 | 336.873ms | 1219 |
| Glaze | 4(Loss) | true | 334.701 | 3473.33 | 0.236423 | 0.191571 | 2022.99 | 9.00191 | 30 | 360.716ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 895.114 | 1298.75 | 0.226298 | 0.192864 | 1382.08 | 3.35739 | 160 | 151.115ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 805.041 | 1444.06 | 0.192488 | 0.0216357 | 2472.47 | 3.72339 | 320 | 169.205ms | 1219 |
| simdjson (ondemand) | 3(Loss) | true | 671.982 | 1730 | 0.33161 | 0.727802 | 2632.91 | 4.46927 | 80 | 199.445ms | 1219 |
| Glaze | 4(Loss) | true | 551.615 | 2107.5 | 0.391401 | 0.297442 | 10886.8 | 5.42587 | 160 | 235.387ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1761.85 | 677.157 | 0.14345 | 0.56653 | 4614.13 | 1.67769 | 4890 | 72.2128ms | 1251 |
| Glaze | 2(Loss) | true | 958.895 | 1174.57 | 0.264301 | 0.370519 | 24671.6 | 3.12389 | 2560 | 124.58ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1859.37 | 641.641 | 0.342154 | 0.305325 | 6169.32 | 1.59008 | 1280 | 66.2231ms | 1251 |
| Glaze | 2(Loss) | true | 994.516 | 1132.5 | 0.662252 | 0.221239 | 2250 | 2.99291 | 40 | 122.942ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1119.5 | 1837.5 | 0.421887 | 0.0453721 | 2403.85 | 2.67826 | 40 | 198.067ms | 2157 |
| Jsonifier | 2(Loss) | true | 1004.68 | 2047.5 | 0.390544 | 0.531915 | 2557.69 | 2.99911 | 40 | 214.101ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 626.948 | 3281.09 | 0.197316 | 0.24228 | 26825.1 | 4.81993 | 640 | 345.274ms | 2157 |
| Glaze | 4(Loss) | true | 546.141 | 3766.56 | 0.233149 | 0.0581106 | 24677.8 | 5.53709 | 320 | 385.459ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1380.59 | 1490 | 0.549699 | 0.376097 | 21467.1 | 2.17724 | 320 | 173.163ms | 2157 |
| Jsonifier | 2(Loss) | true | 1193.32 | 1723.83 | 0.159802 | 0.257662 | 9713.25 | 2.51986 | 1280 | 195.762ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1170.46 | 1757.5 | 0.31646 | 0.985915 | 2474.68 | 2.566 | 80 | 205.125ms | 2157 |
| Glaze | 4(Loss) | true | 887.926 | 2316.72 | 0.224391 | 0.0876011 | 34591.3 | 3.39394 | 1280 | 252.935ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2860.57 | 855.469 | 0.191676 | 0.440286 | 3441.53 | 1.04307 | 1280 | 91.9686ms | 2566 |
| Glaze | 2(Loss) | true | 1630.7 | 1466.16 | 0.488287 | 0.370581 | 250622 | 1.83989 | 4890 | 151.984ms | 2507 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3028.87 | 807.935 | 0.128659 | 0.091176 | 5283.73 | 0.980818 | 4890 | 85.1438ms | 2566 |
| Glaze | 2(Loss) | true | 1854.05 | 1289.53 | 0.123656 | 0.377037 | 1627.32 | 1.61293 | 640 | 131.782ms | 2507 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2915.27 | 398.773 | 0.170815 | 0.267791 | 2268.9 | 0.996767 | 4890 | 44.6932ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 2360.46 | 492.5 | 0.382365 | 1.00503 | 1134.8 | 1.24624 | 320 | 53.065ms | 1219 |
| Glaze | 3(Loss) | true | 1442.95 | 805.664 | 0.138933 | 0.228399 | 3207.45 | 2.0559 | 2560 | 84.1942ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 1336.84 | 869.609 | 0.330803 | 0.704728 | 10592.5 | 2.23087 | 1280 | 91.3402ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 3155.29 | 368.438 | 0.706275 | 2.70035 | 2166.83 | 0.919606 | 320 | 36.7684ms | 1219 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 2638.36 | 440.625 | 0.883956 | 0.141643 | 2427.28 | 1.0947 | 160 | 49.8808ms | 1219 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2604.65 | 446.328 | 0.312397 | 0.712548 | 2488.46 | 1.12069 | 1280 | 48.9107ms | 1219 |
| Glaze | 4(Loss) | true | 2513.58 | 462.5 | 1.17769 | 0 | 2373.42 | 1.15745 | 80 | 49.889ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3781.23 | 544.023 | 0.235013 | 0.251944 | 4184.67 | 0.776563 | 2560 | 58.8602ms | 2157 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3770.13 | 545.625 | 0.741964 | 0.114416 | 2622.25 | 0.782293 | 160 | 58.8977ms | 2157 |
| Glaze | 3(Loss) | true | 2391.95 | 860 | 1.05781 | 0 | 2482.76 | 1.2386 | 30 | 91.4235ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 2261.3 | 909.688 | 0.147865 | 0.517956 | 1157.96 | 1.31788 | 640 | 95.6529ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4453.75 | 461.875 | 0.833949 | 0.672043 | 2373.82 | 0.657592 | 160 | 52.0248ms | 2157 |
| Jsonifier | 2(Loss) | true | 4327.48 | 475.352 | 0.311623 | 0.40429 | 5617.31 | 0.677723 | 2560 | 50.3955ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 4219.64 | 487.5 | 0.763257 | 0.515464 | 1107.59 | 0.68604 | 80 | 54.2339ms | 2157 |
| Glaze | 4(Loss) | true | 3929.94 | 523.438 | 0.45311 | 0.297619 | 1800.06 | 0.743214 | 320 | 55.5737ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1721.41 | 1911.33 | 0.351206 | 0.0900053 | 115354 | 1.74914 | 2560 | 195.555ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1374.73 | 2393.33 | 0.19354 | 0.701262 | 643.678 | 2.17083 | 30 | 248.859ms | 3450 |
| Glaze | 3(Loss) | true | 1263.02 | 2605 | 0.143601 | 0.0479616 | 2238.99 | 2.38734 | 160 | 271.226ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 981.719 | 3351.45 | 0.126503 | 0.0758177 | 46015.9 | 3.07762 | 2560 | 340.378ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2214.21 | 1485.94 | 0.15942 | 0.411783 | 7182.86 | 1.35176 | 1280 | 190.666ms | 3450 |
| Glaze | 2(Loss) | true | 1693.06 | 1943.33 | 0.473509 | 0.344234 | 2540.23 | 1.77578 | 30 | 241.729ms | 3450 |
| Jsonifier (two-stage) | 3(Loss) | true | 1654.23 | 1988.95 | 0.101383 | 0.0216085 | 10409.2 | 1.82117 | 2560 | 242.511ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 1209.35 | 2720.62 | 0.162853 | 0.252062 | 6281.74 | 2.49429 | 320 | 313.1ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12916.5 | 254.727 | 0.498494 | 2.114 | 4127.71 | 0.217691 | 2560 | 27.6883ms | 3450 |
| Glaze | 2(Loss) | true | 5023.17 | 655 | 0.617372 | 0.383142 | 2616.35 | 0.590197 | 160 | 69.0636ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15704.2 | 209.509 | 0.383677 | 0.759639 | 3159.71 | 0.176453 | 4890 | 23.4806ms | 3450 |
| Glaze | 2(Loss) | true | 6239.42 | 527.321 | 0.20607 | 0.534783 | 5774.17 | 0.462993 | 4890 | 52.8104ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1830.66 | 2251 | 0.0787582 | 0.10115 | 15369.2 | 1.64676 | 4890 | 228.994ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 1539.95 | 2675.95 | 0.0996369 | 0.403558 | 34762.1 | 1.96068 | 4890 | 270.036ms | 4321 |
| Glaze | 3(Loss) | true | 1416.09 | 2910 | 0.239857 | 0 | 1948.72 | 2.13426 | 40 | 313.804ms | 4321 |
| simdjson (ondemand) | 4(Loss) | true | 1199.03 | 3436.8 | 0.125202 | 0.14074 | 47398.9 | 2.52046 | 2560 | 348.587ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2269.67 | 1815.6 | 0.0909711 | 0.0571028 | 13340 | 1.32496 | 4890 | 221.298ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 1843.29 | 2235.59 | 0.120788 | 0.380608 | 18666.7 | 1.6359 | 2560 | 263.082ms | 4321 |
| Glaze | 3(Loss) | true | 1734.91 | 2375.24 | 0.0913814 | 0.547367 | 23037.6 | 1.73676 | 4890 | 280.696ms | 4321 |
| simdjson (ondemand) | 4(Loss) | true | 1478.26 | 2787.63 | 0.088486 | 0.0887405 | 29752.8 | 2.03986 | 4890 | 317.437ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8860.19 | 500.938 | 0.187149 | 0.438596 | 281.25 | 0.330473 | 320 | 53.5875ms | 4654 |
| Glaze | 2(Loss) | true | 4951.76 | 896.328 | 0.24713 | 0.834945 | 6280.49 | 0.601033 | 1280 | 94.8965ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11683.1 | 379.898 | 0.211636 | 0.822125 | 3160.96 | 0.247169 | 4890 | 41.0229ms | 4654 |
| Glaze | 2(Loss) | true | 6206.2 | 715.156 | 0.225435 | 0.328803 | 1663.51 | 0.474337 | 640 | 77.4601ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5423.6 | 606.641 | 0.147656 | 0.167699 | 1027.02 | 0.543777 | 1280 | 63.497ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 4675.21 | 703.75 | 0.249811 | 0.177936 | 989.028 | 0.634083 | 320 | 72.6977ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 3175.08 | 1036.25 | 0.367901 | 0.240674 | 2325.47 | 0.941109 | 160 | 106.813ms | 3450 |
| Glaze | 4(Loss) | true | 2879.8 | 1142.5 | 0.486809 | 0 | 2474.68 | 1.04418 | 80 | 117.865ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6542.09 | 502.924 | 0.166623 | 0.279328 | 3433.87 | 0.444358 | 4890 | 59.2624ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 5466.54 | 601.875 | 0.243288 | 0.41365 | 686.129 | 0.54109 | 320 | 68.6037ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 3724.78 | 883.32 | 0.201714 | 0.914852 | 8127.31 | 0.798749 | 2560 | 95.2193ms | 3450 |
| Glaze | 4(Loss) | true | 3249.56 | 1012.5 | 0.523036 | 0.57947 | 1121.79 | 0.909964 | 40 | 109.419ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5856.5 | 703.633 | 0.23516 | 0.64253 | 7009.07 | 0.506216 | 2560 | 72.3754ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 5375.72 | 766.562 | 0.253511 | 0.284553 | 2416.96 | 0.555564 | 640 | 80.2448ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 3785.4 | 1088.61 | 0.113029 | 0.25269 | 7403.47 | 0.789333 | 4890 | 112.754ms | 4321 |
| Glaze | 4(Loss) | true | 3183.45 | 1294.45 | 0.231101 | 0.00603573 | 11454.7 | 0.942636 | 1280 | 131.432ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7162.76 | 575.312 | 0.426631 | 0.163221 | 1927.8 | 0.409915 | 320 | 67.5328ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 6243.68 | 660 | 0.415591 | 0 | 2407.52 | 0.47288 | 320 | 76.9469ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 4550.26 | 905.625 | 0.32834 | 0.206612 | 1414.7 | 0.650194 | 160 | 101.902ms | 4321 |
| Glaze | 4(Loss) | true | 3590.16 | 1147.81 | 0.243662 | 0.406725 | 2503.04 | 0.827869 | 320 | 121.885ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1983.02 | 1389.38 | 0.275205 | 0.0450045 | 2339.23 | 1.51453 | 160 | 144.921ms | 2889 |
| Glaze | 2(Loss) | true | 1686.84 | 1633.33 | 0.535945 | 0 | 2298.85 | 1.77353 | 30 | 172.358ms | 2889 |
| Jsonifier (two-stage) | 3(Loss) | true | 1444.24 | 1907.7 | 0.169676 | 0.326636 | 26822.4 | 2.08463 | 2560 | 195.143ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 1379.23 | 1997.62 | 0.119507 | 0.103532 | 14589.9 | 2.18363 | 2560 | 206.042ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2540.79 | 1084.38 | 0.311862 | 0.289017 | 1829.8 | 1.17027 | 160 | 129.736ms | 2889 |
| Glaze | 2(Loss) | true | 1972.38 | 1396.88 | 0.204914 | 0.48976 | 1310.93 | 1.52081 | 160 | 160.415ms | 2889 |
| Jsonifier (two-stage) | 3(Loss) | true | 1780.4 | 1547.5 | 0.51673 | 0.16129 | 2557.69 | 1.69213 | 40 | 186.24ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 1548.12 | 1779.69 | 0.169583 | 0.494089 | 11659 | 1.93916 | 1280 | 197.01ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10214.5 | 276.641 | 0.42767 | 0.365785 | 1791.68 | 0.28104 | 1280 | 30.4293ms | 2963 |
| Glaze | 2(Loss) | true | 4780.52 | 591.094 | 0.679595 | 0.291622 | 10327.4 | 0.610423 | 640 | 61.9413ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12294.2 | 229.844 | 0.556662 | 0.338753 | 2095.36 | 0.225353 | 1280 | 25.569ms | 2963 |
| Glaze | 2(Loss) | true | 5832.37 | 484.492 | 0.301887 | 1.26572 | 5476.49 | 0.495274 | 2560 | 52.5462ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1936.2 | 1875.62 | 0.210068 | 0.563287 | 2483.88 | 1.5544 | 160 | 193.064ms | 3808 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1868.74 | 1943.33 | 0.473509 | 0.171821 | 2540.23 | 1.61676 | 30 | 210.904ms | 3808 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1862.21 | 1950.16 | 0.236782 | 0.136393 | 13646.3 | 1.61629 | 640 | 204.719ms | 3808 |
| Jsonifier (two-stage) | 4(Loss) | true | 1784.63 | 2034.92 | 0.115866 | 0.0191998 | 14231.3 | 1.68791 | 2560 | 210.131ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2339.66 | 1552.19 | 0.322959 | 0.424586 | 16082.8 | 1.28341 | 640 | 181.84ms | 3808 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2145.7 | 1692.5 | 0.249196 | 0.0492126 | 711.538 | 1.40714 | 40 | 196.901ms | 3808 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 2145.6 | 1692.58 | 0.100773 | 0.0184596 | 7447.83 | 1.3999 | 2560 | 189.725ms | 3808 |
| simdjson (ondemand) | 4(Loss) | true | 2006.4 | 1810 | 0.156451 | 0.206754 | 1283.02 | 1.49694 | 160 | 202.717ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6869.32 | 596.973 | 0.114014 | 0.331666 | 2265.33 | 0.429175 | 4890 | 63.7235ms | 4300 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3579.04 | 1145.78 | 0.922894 | 3.02051 | 71562.8 | 0.832489 | 640 | 133.04ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7912.31 | 518.281 | 0.356495 | 0.0301568 | 2184.83 | 0.372266 | 640 | 55.0896ms | 4300 |
| Glaze | 2(Loss) | true | 4644.33 | 882.969 | 1.01988 | 0.551601 | 51900.4 | 0.635394 | 640 | 105.117ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6498.27 | 423.984 | 0.235431 | 0.165563 | 2550.75 | 0.447622 | 2560 | 45.859ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 5622.79 | 490 | 0.446214 | 0.127389 | 1529.78 | 0.517294 | 320 | 52.5454ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 4279.87 | 643.75 | 0.867001 | 0.961538 | 2492.09 | 0.69489 | 80 | 70.4743ms | 2889 |
| Glaze | 4(Loss) | true | 3134.21 | 879.062 | 0.664144 | 0.356761 | 21814.5 | 0.948627 | 640 | 91.4529ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7053.22 | 390.625 | 0.514224 | 2.34375 | 1291.14 | 0.41024 | 320 | 42.1827ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 6261.74 | 440 | 0.882987 | 0.2849 | 2415.09 | 0.461762 | 160 | 49.6405ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 4528.51 | 608.405 | 0.157473 | 0.718867 | 4488.56 | 0.651428 | 4890 | 65.8136ms | 2889 |
| Glaze | 4(Loss) | true | 3357.4 | 820.625 | 0.391017 | 0.227964 | 1647.41 | 0.875299 | 160 | 87.9452ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6962.91 | 521.562 | 0.441479 | 0.66345 | 1696.61 | 0.421752 | 320 | 56.487ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 6151.98 | 590.312 | 0.276238 | 0.171753 | 6807.25 | 0.478001 | 2560 | 61.1794ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 5137.53 | 706.875 | 0.357472 | 0.0883392 | 1021.62 | 0.577446 | 160 | 74.9948ms | 3808 |
| Glaze | 4(Loss) | true | 3595.64 | 1010 | 0.334185 | 0.246914 | 911.392 | 0.828178 | 80 | 107.09ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7910.89 | 459.062 | 0.423735 | 0.136333 | 2421.65 | 0.365522 | 640 | 50.1497ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 6747.13 | 538.242 | 0.284729 | 0.827695 | 6012.54 | 0.434782 | 2560 | 57.2297ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 5542.43 | 655.234 | 0.212869 | 0.273484 | 2490.17 | 0.534113 | 1280 | 70.3561ms | 3808 |
| Glaze | 4(Loss) | true | 3710.44 | 978.75 | 0.343619 | 0.254777 | 1809.75 | 0.796555 | 160 | 103.792ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1481.23 | 2933.98 | 0.141231 | 0.487559 | 43956 | 2.03725 | 2560 | 299.369ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 1286.72 | 3377.5 | 0.283513 | 0.515464 | 7335.44 | 2.34966 | 80 | 354.458ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 1227.87 | 3539.38 | 0.252049 | 0.158674 | 25466.7 | 2.46352 | 320 | 371.326ms | 4557 |
| Glaze | 4(Loss) | true | 1160.97 | 3743.33 | 0.277188 | 0.177778 | 3229.89 | 2.6052 | 30 | 299.183ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2122.86 | 2047.19 | 0.433443 | 0.10674 | 25195.8 | 1.41487 | 320 | 251.991ms | 4557 |
| Glaze | 2(Loss) | true | 1990.49 | 2183.33 | 0.443754 | 0.769231 | 2816.09 | 1.51093 | 30 | 243.258ms | 4557 |
| Jsonifier (two-stage) | 3(Loss) | true | 1734.62 | 2505.39 | 0.162192 | 0.313957 | 21135.9 | 1.73823 | 1280 | 301.914ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 1457.13 | 2982.5 | 0.204001 | 0.0838926 | 1480.77 | 2.07461 | 40 | 329.921ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11168.6 | 405 | 0.426769 | 0.307692 | 477.987 | 0.260355 | 160 | 44.2935ms | 4743 |
| Glaze | 2(Loss) | true | 5190.78 | 871.406 | 0.289726 | 2.36784 | 4079.4 | 0.573917 | 640 | 88.0343ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17272.7 | 261.875 | 1.03842 | 0 | 2366.38 | 0.164438 | 320 | 29.1645ms | 4743 |
| Glaze | 2(Loss) | true | 7799.8 | 579.922 | 0.446856 | 0.0134698 | 8595.77 | 0.378086 | 1280 | 61.676ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1714.35 | 2955 | 0.173616 | 0.127065 | 16845.1 | 1.7612 | 640 | 302.426ms | 5312 |
| Glaze | 2(Loss) | true | 1688.29 | 3000.62 | 0.180373 | 0.0312337 | 18747.7 | 1.78931 | 640 | 308.277ms | 5312 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1474.53 | 3435.62 | 0.517668 | 0.640791 | 50609.7 | 2.04915 | 160 | 345.846ms | 5312 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 1474.26 | 3436.25 | 0.211259 | 0.506696 | 16863.6 | 2.04984 | 320 | 348.991ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2189.18 | 2314.07 | 0.421038 | 0.0688586 | 464200 | 1.37733 | 4890 | 275.435ms | 5312 |
| Glaze | 2(Loss) | true | 2066.21 | 2451.8 | 0.130272 | 0.0700525 | 26116.3 | 1.45755 | 2560 | 285.154ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 1825.23 | 2775.5 | 0.0724409 | 0.188481 | 19767.9 | 1.65428 | 4890 | 321.68ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 1726.59 | 2934.06 | 0.213958 | 0.167469 | 100887 | 1.74806 | 2560 | 330.845ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10043.4 | 556.912 | 0.206019 | 0.897061 | 6437.18 | 0.292754 | 4890 | 59.054ms | 5865 |
| Glaze | 2(Loss) | true | 5344.05 | 1046.64 | 0.568228 | 0.186261 | 45274.1 | 0.560252 | 1280 | 111.562ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13210.6 | 423.395 | 0.206887 | 0.267723 | 3752.02 | 0.220128 | 4890 | 45.782ms | 5865 |
| Glaze | 2(Loss) | true | 6782.36 | 824.683 | 0.451732 | 1.91101 | 67864.7 | 0.436847 | 4890 | 83.3214ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7573.83 | 573.804 | 0.137557 | 1.73674 | 3046.48 | 0.38789 | 4890 | 60.7342ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 6661.97 | 652.344 | 0.302876 | 0.0718047 | 2498.41 | 0.442637 | 640 | 68.5385ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 5831.58 | 745.234 | 0.326138 | 0.157497 | 7561.32 | 0.510183 | 1280 | 76.9149ms | 4557 |
| Glaze | 4(Loss) | true | 5068.1 | 857.5 | 0.923128 | 0.0972763 | 2506.41 | 0.586323 | 40 | 88.0452ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8983.76 | 483.75 | 0.93348 | 0.257732 | 1631.33 | 0.321703 | 80 | 56.9572ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 7721.74 | 562.812 | 0.240919 | 0.924629 | 2353.3 | 0.380428 | 1280 | 62.3135ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 6778.87 | 641.094 | 0.30555 | 0.317848 | 2455.77 | 0.438831 | 640 | 71.0704ms | 4557 |
| Glaze | 4(Loss) | true | 5710.06 | 761.094 | 0.253408 | 0.723739 | 2380.65 | 0.514156 | 640 | 85.1568ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7444.75 | 680.469 | 0.235011 | 0.977717 | 1636.71 | 0.396774 | 640 | 70.8719ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 6782.11 | 746.953 | 0.199483 | 0.00520846 | 10856.9 | 0.437473 | 4890 | 77.168ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 6520.56 | 776.914 | 0.192059 | 0.0956215 | 5699.73 | 0.456618 | 2560 | 81.2907ms | 5312 |
| Glaze | 4(Loss) | true | 5003.38 | 1012.5 | 0.523036 | 0.0822368 | 1121.79 | 0.595618 | 40 | 106.796ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8748.22 | 579.08 | 0.180122 | 0.307475 | 5320.08 | 0.333114 | 4890 | 64.6492ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 7768.51 | 652.109 | 0.25127 | 0.095751 | 6873.24 | 0.380608 | 2560 | 71.2019ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 7289.09 | 695 | 0.502146 | 0.240385 | 487.179 | 0.403582 | 40 | 76.7409ms | 5312 |
| Glaze | 4(Loss) | true | 5566.94 | 910 | 0.527895 | 0.727273 | 923.077 | 0.535712 | 40 | 101.663ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12273.7 | 36278.9 | 0.171347 | 0.153645 | 1.88961e+07 | 0.247446 | 4890 | 3636.43ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 10582.1 | 42078.3 | 0.0827019 | 0.142105 | 5.92184e+06 | 0.287034 | 4890 | 4259.2ms | 466906 |
| Glaze | 3(Loss) | true | 1860.64 | 239314 | 0.30444 | 0.239175 | 4.24647e+07 | 1.63337 | 80 | 6216.65ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12534 | 35525.4 | 0.0963324 | 0.0528612 | 2.9982e+06 | 0.242094 | 2560 | 3568.62ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 10965.6 | 40606.7 | 0.239647 | 0.408764 | 284092 | 0.277067 | 30 | 4206.02ms | 466906 |
| Glaze | 3(Loss) | true | 1863.29 | 238973 | 0.867582 | 0.0864063 | 1.28956e+08 | 1.63099 | 30 | 6181.33ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 2726.48 | 244639 | 0.487197 | 0.00811209 | 1.81832e+09 | 1.11461 | 1280 | 6194.45ms | 699405 |
| Jsonifier | 2(Loss) | true | 2409.52 | 276820 | 0.116604 | 0.332317 | 1.33362e+08 | 1.26081 | 1280 | 7071ms | 699405 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1517.07 | 482344 | 0.188711 | 2.72051 | 5.30262e+08 | 2.00256 | 640 | 6378.28ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3962.1 | 168346 | 0.364241 | 0.129633 | 9.62554e+08 | 0.766991 | 2560 | 8701.71ms | 699405 |
| Glaze | 2(Loss) | true | 2769.79 | 240814 | 0.158949 | 0.111476 | 4.68845e+07 | 1.0972 | 320 | 6195.85ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 1486.11 | 492393 | 0.558395 | 0.131159 | 2.26792e+08 | 2.04428 | 30 | 6592.09ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5201.63 | 115783 | 0.0598387 | 0.184273 | 6.14414e+06 | 0.584107 | 1280 | 6071.49ms | 631514 |
| Glaze | 2(Loss) | true | 2503.67 | 240550 | 0.222986 | 0.038815 | 8.63155e+06 | 1.21377 | 30 | 6316.7ms | 631514 |
