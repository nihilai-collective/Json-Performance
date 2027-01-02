# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the Clang 24.0.0 compiler).  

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
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1228.41 | 370878 | 0.0982012 | 0.106433 | 8.48938e+07 | 2.96793 | 7.53626 | 1.04673 | 1.67821e-05 | 640 | 6030.23ms | 477723 |
| Glaze | 2(Loss) | true | 797.579 | 571219 | 0.110057 | 0.0183266 | 1.2647e+08 | 4.58034 | 9.88449 | 1.3255 | 0.0468808 | 320 | 8587.68ms | 477723 |
| simdjson (ondemand) | 3(Loss) | true | 393.993 | 1.15635e+06 | 0.55456 | 0.461597 | 1.3159e+10 | 9.26129 | 39.1663 | 8.34933 | 0.055019 | 320 | 7892.55ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1462.62 | 311490 | 0.121992 | 0.127857 | 9.24127e+07 | 2.49931 | 6.01977 | 0.680665 | 2.78927e-05 | 640 | 5211.7ms | 477723 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 30.9306 | 1.47295e+07 | 0.400774 | 2.53475 | 1.04543e+11 | 40.0981 | 106.642 | 21.7581 | 0.0491978 | 30 | 10467.8ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3119.31 | 146056 | 0.112048 | 0.0370291 | 3.42812e+07 | 1.17768 | 3.76838 | 0.209427 | 1.715e-05 | 1280 | 8911.83ms | 477723 |
| Glaze | 2(Loss) | true | 371.757 | 1.22551e+06 | 0.526536 | 0.0663578 | 3.33105e+09 | 9.79807 | 21.3518 | 3.18663 | 0.0475727 | 80 | 7398.81ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 607.272 | 2.24113e+06 | 0.090212 | 0.0174286 | 6.5401e+08 | 6.0161 | 14.9187 | 2.67866 | 0.096234 | 160 | 7288.96ms | 1427089 |
| Glaze | 2(Loss) | true | 558.685 | 2.43604e+06 | 0.464522 | 0.0749231 | 1.0244e+10 | 6.53351 | 21.7005 | 3.11019 | 0.0921692 | 80 | 7894.57ms | 1427089 |
| simdjson (ondemand) | 3(Loss) | true | 326.791 | 4.16468e+06 | 0.0824561 | 0.00917532 | 9.43407e+08 | 11.1783 | 36.6246 | 7.22063 | 0.0956618 | 80 | 6420.84ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 354.723 | 3.6318e+06 | 0.241385 | 0.0908568 | 2.3056e+09 | 10.2926 | 43.5412 | 8.25626 | 0.0495719 | 30 | 5653.45ms | 1350860 |
| Glaze | 2(Loss) | true | 75.5857 | 1.7043e+07 | 0.471367 | 1.2144 | 1.93612e+11 | 19.7154 | 48.172 | 8.05896 | 0.000430466 | 30 | 5173.07ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 725.259 | 1.7763e+06 | 0.0806881 | 0.00593402 | 1.6434e+08 | 5.03583 | 12.2968 | 1.10782 | 0.0474514 | 80 | 6959.16ms | 1350860 |
| Glaze | 2(Loss) | true | 383.859 | 3.35594e+06 | 0.240969 | 0.327024 | 5.23167e+09 | 9.50282 | 17.9895 | 1.48066 | 6.96355e-05 | 80 | 6762.48ms | 1350784 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 557.187 | 858614 | 0.138426 | 0.107476 | 1.13012e+08 | 6.55106 | 17.3885 | 2.8697 | 0.0829686 | 80 | 6120.47ms | 501648 |
| Glaze | 2(Loss) | true | 417.198 | 1.14672e+06 | 0.0986982 | 0.0395864 | 2.04952e+08 | 8.75605 | 29.4928 | 3.75913 | 0.104132 | 160 | 7910.65ms | 501648 |
| simdjson (ondemand) | 3(Loss) | true | 180.516 | 2.65022e+06 | 0.31851 | 0.129657 | 1.14007e+10 | 20.2255 | 64.9765 | 12.8343 | 0.106355 | 160 | 8496.93ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 609.92 | 784379 | 0.0878202 | 0.136894 | 1.51842e+08 | 5.99354 | 19.8331 | 2.37885 | 0.0447291 | 320 | 5610.21ms | 501648 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 35.742 | 1.33851e+07 | 0.247874 | 2.56325 | 4.40313e+10 | 38.9362 | 110.011 | 21.5184 | 0.081366 | 40 | 9482.25ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 888.883 | 538214 | 0.108524 | 0.053473 | 1.09172e+08 | 4.11689 | 16.0896 | 1.59123 | 0.0412494 | 320 | 9596.72ms | 501648 |
| Glaze | 2(Loss) | true | 337.914 | 1.41577e+06 | 0.349008 | 0.149388 | 3.9064e+09 | 10.7948 | 28.4963 | 3.66841 | 0.0755589 | 160 | 7991.74ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1554.9 | 3.75796e+06 | 0.148392 | 0.239659 | 1.2439e+09 | 2.34125 | 7.66877 | 1.54702 | 0.0229239 | 40 | 5849.51ms | 6127099 |
| simdjson (ondemand) | 2(Loss) | true | 1117.78 | 5.22757e+06 | 0.0905697 | 0.177065 | 8.96654e+08 | 3.26163 | 9.95547 | 1.97354 | 0.0230227 | 40 | 8016.77ms | 6127099 |
| Glaze | 3(Loss) | true | 1051.92 | 5.55483e+06 | 0.141008 | 0.474593 | 2.45408e+09 | 3.46903 | 12.7516 | 2.49541 | 0.0383202 | 40 | 8551.46ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3356.47 | 1.7409e+06 | 0.119567 | 0.152695 | 3.46622e+08 | 1.08645 | 2.72271 | 0.415653 | 0.0141634 | 80 | 5752.93ms | 6127099 |
| Glaze | 2(Loss) | true | 1804.29 | 3.23853e+06 | 0.130965 | 0.00393372 | 5.39668e+08 | 2.0186 | 7.74751 | 1.3522 | 0.0254079 | 30 | 5040.88ms | 6127099 |
| simdjson (ondemand) | 3(Loss) | true | 1485.97 | 3.93229e+06 | 0.0566691 | 0.033144 | 3.97258e+08 | 2.45168 | 6.46472 | 1.2278 | 0.0155323 | 80 | 6071.02ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1539.93 | 3.79449e+06 | 0.132168 | 0.1029 | 1.00605e+09 | 2.36758 | 6.69372 | 1.42947 | 0.0215104 | 40 | 5903.89ms | 6127099 |
| Glaze | 2(Loss) | true | 1190.83 | 4.90686e+06 | 0.363829 | 0.790101 | 1.27486e+10 | 3.06258 | 10.6942 | 2.11049 | 0.0279978 | 40 | 7633.7ms | 6127095 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4129.64 | 1.41495e+06 | 0.364596 | 0.305367 | 2.12912e+09 | 0.883025 | 1.4145 | 0.196861 | 0.0144724 | 80 | 7215.3ms | 6127099 |
| Glaze | 2(Loss) | true | 2442.92 | 2.39191e+06 | 0.158785 | 0.260162 | 1.15398e+09 | 1.49399 | 3.68742 | 0.521082 | 0.026829 | 80 | 5172.24ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 577.801 | 828519 | 0.184247 | 0.348398 | 9.32103e+07 | 6.32557 | 16.1798 | 2.46884 | 0.0799326 | 40 | 5911.91ms | 501973 |
| Glaze | 2(Loss) | true | 433.833 | 1.10346e+06 | 0.0664108 | 0.0195052 | 1.71847e+08 | 8.41347 | 26.9289 | 3.58961 | 0.101714 | 320 | 7631.71ms | 501973 |
| simdjson (ondemand) | 3(Loss) | true | 197.474 | 2.42421e+06 | 0.0582724 | 0.026633 | 3.1929e+08 | 18.4893 | 62.9952 | 13.0464 | 0.106324 | 160 | 7826.53ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 615.294 | 778032 | 0.178182 | 0.05953 | 1.53749e+08 | 5.92958 | 18.3823 | 2.3739 | 0.047445 | 80 | 5553.9ms | 501973 |
| Glaze | 2(Loss) | true | 133.821 | 3.57731e+06 | 0.7061 | 0.393109 | 1.9141e+10 | 27.2027 | 109.779 | 22.2218 | 0.0795923 | 30 | 5580.74ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 924.918 | 517580 | 0.109574 | 0.250581 | 1.02925e+08 | 3.95398 | 14.7016 | 1.60584 | 0.0420015 | 320 | 9327.05ms | 501973 |
| Glaze | 2(Loss) | true | 341.468 | 1.40194e+06 | 0.30556 | 0.0503492 | 2.93613e+09 | 10.6773 | 27.0834 | 3.66612 | 0.0771973 | 160 | 7895.72ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1391.32 | 64879.5 | 0.077201 | 0.154385 | 6.42246e+06 | 2.64859 | 11.8821 | 2.45096 | 0.00942752 | 2560 | 7788.74ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1068.7 | 84465.7 | 0.098588 | 0.0262666 | 8.87604e+06 | 3.44648 | 13.6957 | 2.80734 | 0.0138234 | 1280 | 8777.16ms | 94653 |
| Jsonifier (two-stage) | 3(Loss) | true | 1063.93 | 84843.8 | 0.0871057 | 0.0658301 | 1.39821e+07 | 3.4646 | 13.8707 | 2.79711 | 0.0224069 | 2560 | 8748.14ms | 94653 |
| Glaze | 4(Loss) | true | 1039.71 | 86820.3 | 0.09659 | 0.168743 | 1.80031e+07 | 3.54635 | 15.9809 | 3.15525 | 0.0172827 | 2560 | 8821.11ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2258.27 | 39972.2 | 0.140872 | 0.836452 | 8.11719e+06 | 1.62748 | 7.75619 | 1.53053 | 0.00589418 | 2560 | 7347.85ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1738.01 | 51937.5 | 0.13775 | 0.0825719 | 1.31034e+07 | 2.12287 | 9.74687 | 1.87752 | 0.0073853 | 2560 | 7974.86ms | 94653 |
| simdjson (ondemand) | 3(Loss) | true | 1591.67 | 56712.8 | 0.148674 | 0.107175 | 4.55004e+06 | 2.3193 | 9.73681 | 1.91582 | 0.00647551 | 640 | 8205.65ms | 94653 |
| Glaze | 4(Loss) | true | 1417.44 | 63683.8 | 0.0843271 | 0.210986 | 7.38298e+06 | 2.60554 | 12.1161 | 2.28909 | 0.0146618 | 2560 | 8556.24ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15294.6 | 5901.97 | 0.186926 | 0.00342267 | 595170 | 0.245857 | 1.35908 | 0.191827 | 0.000121609 | 4890 | 9186.34ms | 94653 |
| Glaze | 2(Loss) | true | 3976.59 | 22699.9 | 0.181862 | 0.172714 | 2.18141e+06 | 0.931353 | 4.32533 | 0.667079 | 0.000275042 | 1280 | 5553.53ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15922.1 | 5669.37 | 0.19664 | 0.448345 | 318166 | 0.237522 | 1.35339 | 0.190538 | 8.43789e-05 | 2560 | 9178.03ms | 94653 |
| Glaze | 2(Loss) | true | 4656.11 | 19387 | 0.255928 | 0.0720324 | 1.57558e+06 | 0.797504 | 4.27214 | 0.655341 | 0.00011179 | 640 | 5400.12ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1584 | 75015.7 | 0.0909488 | 0.0922201 | 1.19162e+07 | 2.32969 | 10.3758 | 2.10126 | 0.00778984 | 2560 | 8260.17ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1378.87 | 86175.4 | 0.113688 | 0.00259729 | 1.22859e+07 | 2.65858 | 10.594 | 2.14771 | 0.00991405 | 1280 | 8846.27ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 1340.29 | 88656.4 | 0.0742037 | 0.087528 | 1.10793e+07 | 2.73547 | 11.3484 | 2.23991 | 0.00998918 | 2560 | 9067.16ms | 124597 |
| Glaze | 4(Loss) | true | 1188.71 | 99961.3 | 0.11381 | 0.0570132 | 1.65666e+07 | 3.09594 | 14.0337 | 2.80927 | 0.0148863 | 1280 | 9536.95ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2408.02 | 49345.5 | 0.0983411 | 0.113347 | 6.02844e+06 | 1.53302 | 7.26987 | 1.40819 | 0.00464576 | 2560 | 7781.62ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2013.74 | 59007 | 0.268008 | 0.252534 | 8.003e+06 | 1.82389 | 7.59451 | 1.47138 | 0.00521594 | 320 | 8327.75ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 1893.08 | 62768.1 | 0.12284 | 0.00418811 | 1.52195e+07 | 1.93732 | 8.24341 | 1.54751 | 0.00667705 | 2560 | 8537.38ms | 124597 |
| Glaze | 4(Loss) | true | 1587.63 | 74844.2 | 0.121744 | 0.0310152 | 1.06273e+07 | 2.32365 | 11.0828 | 2.14785 | 0.0111634 | 1280 | 9128.73ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15650.5 | 8289.54 | 0.132598 | 0.026307 | 590804 | 0.238514 | 1.27957 | 0.214795 | 0.00032726 | 4890 | 9467.11ms | 136037 |
| Glaze | 2(Loss) | true | 4204.04 | 30868.4 | 0.114154 | 0.19105 | 3.17873e+06 | 0.876702 | 4.03835 | 0.672448 | 0.00129352 | 2560 | 5981.62ms | 136076 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15892.7 | 8163.21 | 0.13185 | 0.113824 | 566485 | 0.234483 | 1.2755 | 0.213868 | 0.000321006 | 4890 | 9485.81ms | 136037 |
| Glaze | 2(Loss) | true | 4649.3 | 27912.2 | 0.141921 | 0.522173 | 4.01718e+06 | 0.794173 | 4.00021 | 0.664166 | 0.00140396 | 2560 | 5858.17ms | 136076 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2141.92 | 42143.5 | 0.134891 | 0.148835 | 4.13653e+06 | 1.72579 | 7.03691 | 1.46464 | 0.0049273 | 1280 | 6572.85ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1999.86 | 45137.3 | 0.102831 | 0.107399 | 5.51514e+06 | 1.84482 | 8.30282 | 1.6855 | 0.00560628 | 2560 | 6740.81ms | 94653 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1617.44 | 55809.3 | 0.222736 | 0.0181006 | 4.94474e+06 | 2.27631 | 10.3748 | 2.01888 | 0.0097215 | 320 | 7289.6ms | 94653 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1611.57 | 56012.4 | 0.159706 | 0.0698408 | 5.12145e+06 | 2.29126 | 8.52451 | 1.70626 | 0.0102926 | 640 | 7303.23ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2917.41 | 30941.2 | 0.16449 | 0.114612 | 3.31562e+06 | 1.26546 | 5.20128 | 1.02954 | 0.00356298 | 1280 | 6338.61ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 2667.75 | 33836.9 | 0.231046 | 0.0901171 | 3.91163e+06 | 1.38759 | 6.46461 | 1.24976 | 0.00429493 | 640 | 6479.43ms | 94653 |
| simdjson (ondemand) | 3(Loss) | true | 2171.92 | 41561.4 | 0.367082 | 0.00882809 | 3.72415e+06 | 1.70353 | 6.58952 | 1.24659 | 0.00635849 | 160 | 6867.05ms | 94653 |
| Glaze | 4(Loss) | true | 2106.41 | 42854.1 | 0.250484 | 0.184606 | 3.68718e+06 | 1.75414 | 8.48549 | 1.57009 | 0.00724284 | 320 | 6975.06ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2215.97 | 53622 | 0.282173 | 0.123936 | 7.32599e+06 | 1.66552 | 6.70914 | 1.33771 | 0.00466619 | 320 | 7180.42ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 2189.64 | 54266.9 | 0.106681 | 0.081462 | 4.28999e+06 | 1.68694 | 6.95048 | 1.36993 | 0.00572663 | 1280 | 7197.02ms | 124597 |
| simdjson (ondemand) | 3(Loss) | true | 1994.26 | 59583.4 | 0.0956984 | 0.085332 | 8.32338e+06 | 1.85042 | 6.66865 | 1.31164 | 0.00932664 | 2560 | 7430.24ms | 124597 |
| Glaze | 4(Loss) | true | 1677.94 | 70815.8 | 0.109443 | 0.0638065 | 7.68852e+06 | 2.19739 | 9.8266 | 1.93224 | 0.0117122 | 1280 | 8043.73ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 2868.71 | 41421 | 0.0932976 | 0.109518 | 3.82315e+06 | 1.28838 | 5.19826 | 0.9615 | 0.00322192 | 2560 | 6857.45ms | 124597 |
| Jsonifier | 2(Loss) | true | 2832.82 | 41945.9 | 0.109558 | 0.111115 | 5.40636e+06 | 1.30405 | 5.3129 | 1.00671 | 0.00329452 | 2560 | 6903.01ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 2812.32 | 42251.5 | 0.123628 | 0.0928449 | 3.49242e+06 | 1.31458 | 5.5562 | 1.03941 | 0.00449806 | 1280 | 6901.01ms | 124597 |
| Glaze | 4(Loss) | true | 2124.02 | 55943.5 | 0.117499 | 0.450668 | 5.5307e+06 | 1.73889 | 8.38719 | 1.59024 | 0.00788983 | 1280 | 7637.05ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 768.415 | 2.79373e+06 | 0.0614512 | 0.0565057 | 2.35787e+08 | 4.75423 | 26.1488 | 4.85682 | 0.00858695 | 80 | 9000.86ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 738.521 | 2.90682e+06 | 0.101534 | 0.0729467 | 3.48433e+08 | 4.93742 | 27.0207 | 5.33891 | 0.00877351 | 40 | 9332.36ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 626.691 | 3.42553e+06 | 0.146394 | 0.0551299 | 7.5444e+08 | 5.82515 | 28.2497 | 5.28403 | 0.0130562 | 30 | 5293.89ms | 2251027 |
| Glaze | 4(Loss) | true | 604.407 | 3.55182e+06 | 0.168942 | 0.090053 | 1.44024e+09 | 6.0369 | 31.2193 | 5.86388 | 0.0135364 | 40 | 5518.85ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 951.049 | 2.25724e+06 | 0.0674825 | 0.0758913 | 1.85621e+08 | 3.84218 | 21.2879 | 3.68323 | 0.00780144 | 80 | 9025.29ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 905.578 | 2.37058e+06 | 0.0617276 | 0.0366924 | 3.42601e+08 | 4.03259 | 22.1587 | 4.16666 | 0.00788894 | 160 | 9363.43ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 772.911 | 2.77748e+06 | 0.185813 | 0.0685312 | 2.13082e+09 | 4.72678 | 23.3093 | 4.09093 | 0.00916255 | 80 | 5135.23ms | 2251027 |
| Glaze | 4(Loss) | true | 722.883 | 2.9697e+06 | 0.201584 | 0.319173 | 1.4335e+09 | 5.05201 | 26.3392 | 4.68751 | 0.0124004 | 40 | 5522.83ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1319.32 | 1.511e+06 | 0.168683 | 0.0599081 | 1.9489e+08 | 2.76925 | 9.31954 | 0.751157 | 0.00560619 | 30 | 10102.4ms | 2090326 |
| Glaze | 2(Loss) | true | 673.447 | 2.96e+06 | 0.0355642 | 0.00496196 | 3.32454e+07 | 5.42826 | 9.29005 | 0.534126 | 0.00025431 | 30 | 9513.71ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1327.28 | 1.50193e+06 | 0.125771 | 0.388285 | 1.14187e+09 | 2.75752 | 9.31923 | 0.751088 | 0.00550328 | 320 | 10096.6ms | 2090326 |
| Glaze | 2(Loss) | true | 702.85 | 2.83617e+06 | 0.0296985 | 0.0125348 | 1.13515e+08 | 5.20904 | 9.28562 | 0.533136 | 0.00023959 | 160 | 9096.33ms | 2090234 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1612.12 | 3.17861e+06 | 0.051847 | 0.112021 | 2.17276e+08 | 2.2664 | 12.4858 | 2.2832 | 0.00336057 | 80 | 10206.8ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 1574.62 | 3.2543e+06 | 0.151796 | 0.137316 | 9.76108e+08 | 2.29658 | 11.9413 | 2.21674 | 0.0036515 | 40 | 5057.87ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 1411.88 | 3.62941e+06 | 0.0781325 | 0.0773006 | 6.43316e+08 | 2.58338 | 12.3208 | 2.25472 | 0.00548901 | 80 | 5646.43ms | 5373214 |
| Glaze | 4(Loss) | true | 1211.75 | 4.22885e+06 | 0.1205 | 0.0973732 | 2.07735e+09 | 3.01463 | 15.8583 | 2.98649 | 0.00537916 | 80 | 6479.09ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1936.96 | 2.64554e+06 | 0.092163 | 0.167137 | 1.78345e+08 | 1.88549 | 10.4488 | 1.79213 | 0.00302962 | 30 | 10190.1ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 1893.83 | 2.70578e+06 | 0.0995057 | 0.0599057 | 5.79923e+08 | 1.92537 | 9.90375 | 1.72554 | 0.00332538 | 80 | 5040.48ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 1728.6 | 2.96442e+06 | 0.084881 | 0.258732 | 2.53257e+08 | 2.1123 | 10.2508 | 1.75471 | 0.00383422 | 40 | 5487.31ms | 5373214 |
| Glaze | 4(Loss) | true | 1404.21 | 3.64925e+06 | 0.10841 | 0.106515 | 1.25209e+09 | 2.60299 | 13.8132 | 2.4941 | 0.004866 | 80 | 6514.79ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3388.42 | 1.87502e+06 | 0.131522 | 0.0295465 | 2.43259e+08 | 1.07528 | 3.36034 | 0.363834 | 0.00183054 | 40 | 6183.15ms | 6661989 |
| Glaze | 2(Loss) | true | 2076.6 | 3.05947e+06 | 0.0706709 | 0.10535 | 3.73993e+08 | 1.75662 | 4.25665 | 0.470224 | 0.000413064 | 80 | 9806.25ms | 6661897 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3435.24 | 1.84947e+06 | 0.121952 | 0.0990279 | 2.03484e+08 | 1.06114 | 3.33588 | 0.362513 | 0.00182974 | 40 | 6035.66ms | 6661989 |
| Glaze | 2(Loss) | true | 2539.62 | 2.50167e+06 | 0.0860712 | 0.208777 | 3.70907e+08 | 1.43809 | 4.25511 | 0.469881 | 0.000414019 | 80 | 8111.47ms | 6661897 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19395.2 | 110684 | 0.194418 | 0.0654968 | 2.96364e+07 | 0.188353 | 0.531785 | 0.0469853 | 5.31702e-06 | 640 | 5310.36ms | 2251027 |
| Glaze | 2(Loss) | true | 11675.6 | 183866 | 0.129332 | 0.0744333 | 7.23802e+07 | 0.312452 | 0.975214 | 0.0807623 | 0.000108974 | 1280 | 7162.48ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 8556.58 | 250888 | 0.181183 | 0.0938287 | 1.32244e+08 | 0.42485 | 1.48559 | 0.107595 | 6.65599e-06 | 640 | 8948.23ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 7626.12 | 281499 | 0.111627 | 0.262797 | 1.26386e+08 | 0.479111 | 2.17339 | 0.367499 | 7.92034e-06 | 1280 | 9751.32ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19396.9 | 110675 | 0.370358 | 0.0350305 | 2.68819e+07 | 0.188693 | 0.531711 | 0.0469684 | 3.10692e-06 | 160 | 5296.68ms | 2251027 |
| Glaze | 2(Loss) | true | 11751.1 | 182684 | 0.12748 | 0.243161 | 6.94221e+07 | 0.311624 | 0.975139 | 0.0807463 | 0.000113015 | 1280 | 7128.22ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 8625.83 | 248874 | 0.137952 | 0.0208489 | 7.54386e+07 | 0.422823 | 1.48552 | 0.107578 | 4.82002e-06 | 640 | 8904.8ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 7527.1 | 285202 | 0.0970344 | 0.0559954 | 9.8032e+07 | 0.485964 | 2.17331 | 0.367482 | 5.68942e-06 | 1280 | 9863.34ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20342.7 | 251899 | 0.114561 | 0.0652939 | 1.06595e+08 | 0.179377 | 0.531604 | 0.0469461 | 2.80544e-06 | 1280 | 8963.98ms | 5373214 |
| Glaze | 2(Loss) | true | 12319.9 | 415937 | 0.762504 | 0.233834 | 4.02347e+08 | 0.296129 | 0.969168 | 0.0782071 | 3.03822e-06 | 40 | 6590.77ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 9971.22 | 513908 | 0.116318 | 0.0393604 | 1.14345e+08 | 0.365701 | 1.0259 | 0.0643707 | 3.06904e-06 | 320 | 7828.07ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 8965.16 | 571579 | 0.0892207 | 0.193443 | 1.66442e+08 | 0.405287 | 1.39624 | 0.194814 | 3.63406e-06 | 640 | 8546.44ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20482.9 | 250175 | 0.111129 | 0.102259 | 9.8935e+07 | 0.178515 | 0.531572 | 0.046939 | 1.87257e-06 | 1280 | 8931.93ms | 5373214 |
| Glaze | 2(Loss) | true | 12528.9 | 408998 | 0.979007 | 0.414423 | 4.80989e+08 | 0.29116 | 0.969137 | 0.0782004 | 2.2333e-06 | 30 | 6608.61ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 10003.9 | 512232 | 0.106805 | 0.00330977 | 9.57776e+07 | 0.365287 | 1.02587 | 0.0643636 | 2.24028e-06 | 320 | 7807.66ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 9024.26 | 567836 | 0.0839048 | 0.0334008 | 1.45278e+08 | 0.404864 | 1.39621 | 0.194807 | 2.66106e-06 | 640 | 8515.05ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1563.25 | 305212 | 0.177105 | 0.333435 | 9.35014e+07 | 2.33953 | 9.94349 | 1.95924 | 0.014601 | 320 | 5077.14ms | 500299 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1290.66 | 369674 | 0.179953 | 0.268314 | 1.41614e+08 | 2.82502 | 11.3367 | 2.2834 | 0.0159213 | 320 | 5934.64ms | 500299 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1290.33 | 369767 | 0.150833 | 0.0271157 | 9.95408e+07 | 2.83605 | 12.6175 | 2.37918 | 0.0143657 | 320 | 5859.89ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 1035.84 | 460616 | 0.109362 | 0.167845 | 1.62403e+08 | 3.51425 | 14.0036 | 2.44913 | 0.015956 | 640 | 7098.56ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1968.57 | 242371 | 0.174712 | 0.0267777 | 1.14759e+08 | 1.8618 | 8.79629 | 1.68102 | 0.00983402 | 640 | 9722.74ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1588.13 | 300430 | 0.129725 | 0.118395 | 9.72106e+07 | 2.29574 | 10.1914 | 2.00556 | 0.010822 | 640 | 5780ms | 500299 |
| Glaze | 3(Loss) | true | 1545.31 | 308755 | 0.130987 | 0.0585768 | 5.23402e+07 | 2.38013 | 11.4908 | 2.10636 | 0.00975631 | 320 | 5725.14ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 1261.36 | 378261 | 0.111323 | 0.0682895 | 1.13485e+08 | 2.8976 | 12.7741 | 2.14636 | 0.00994037 | 640 | 6746.12ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7031.8 | 67852.1 | 0.290481 | 0.0886351 | 1.24312e+07 | 0.521977 | 2.36044 | 0.246976 | 0.00220604 | 320 | 8026.57ms | 500299 |
| Glaze | 2(Loss) | true | 3148.69 | 151530 | 0.204466 | 0.149822 | 1.22871e+08 | 1.16159 | 4.21324 | 0.585482 | 0.00113658 | 1280 | 6273.77ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7080.31 | 67387.2 | 0.146762 | 0.0024741 | 1.25197e+07 | 0.51761 | 2.35916 | 0.246671 | 0.00218493 | 1280 | 7992.09ms | 500299 |
| Glaze | 2(Loss) | true | 4012.73 | 118902 | 0.238888 | 0.0192291 | 5.16354e+07 | 0.91424 | 4.19806 | 0.582038 | 0.00112795 | 640 | 5329.5ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2624.71 | 418544 | 0.105853 | 0.179767 | 1.25621e+08 | 1.38997 | 5.99183 | 1.16434 | 0.00635021 | 640 | 6564.47ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 2495.82 | 440159 | 0.172341 | 0.113629 | 1.8414e+08 | 1.45219 | 5.38032 | 1.02254 | 0.00664271 | 320 | 6899.89ms | 1151920 |
| simdjson (ondemand) | 3(Loss) | true | 2134.66 | 514629 | 0.153491 | 0.0698788 | 1.99666e+08 | 1.71004 | 6.52935 | 1.09907 | 0.00621177 | 320 | 7828.43ms | 1151920 |
| Glaze | 4(Loss) | true | 1844.99 | 595428 | 0.330426 | 0.0788712 | 1.54834e+08 | 1.98102 | 8.59248 | 1.68115 | 0.00750586 | 40 | 8831ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3123.25 | 351735 | 0.118767 | 0.435271 | 1.11686e+08 | 1.16606 | 5.49635 | 1.04411 | 0.00428355 | 640 | 6412.8ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 3035.39 | 361916 | 0.174734 | 0.0479717 | 2.55948e+08 | 1.20253 | 4.88713 | 0.902996 | 0.00452801 | 640 | 6726.65ms | 1151920 |
| simdjson (ondemand) | 3(Loss) | true | 2569.23 | 427582 | 0.173601 | 0.169304 | 1.76316e+08 | 1.4148 | 5.9954 | 0.967743 | 0.00368398 | 320 | 7479.75ms | 1151920 |
| Glaze | 4(Loss) | true | 2057.71 | 533872 | 0.168614 | 0.45455 | 1.29653e+08 | 1.77403 | 8.10378 | 1.56265 | 0.00559494 | 160 | 8716.25ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9773.43 | 140470 | 0.188527 | 0.0411474 | 4.4884e+07 | 0.372709 | 1.58222 | 0.240266 | 0.000573721 | 640 | 6038.85ms | 1439562 |
| Glaze | 2(Loss) | true | 3408.89 | 402739 | 0.208419 | 0.050984 | 2.25461e+08 | 1.07563 | 3.09126 | 0.520495 | 0.0011665 | 320 | 6436.4ms | 1439584 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10897.6 | 125980 | 0.263538 | 0.0887597 | 3.52728e+07 | 0.33479 | 1.40456 | 0.219719 | 0.000502536 | 320 | 5713.53ms | 1439562 |
| Glaze | 2(Loss) | true | 4784.76 | 286931 | 0.274374 | 0.204711 | 3.9666e+08 | 0.765 | 3.08501 | 0.51908 | 0.0011726 | 640 | 9760.14ms | 1439584 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6581.51 | 72494.3 | 0.139426 | 0.340801 | 6.53847e+06 | 0.557089 | 1.99226 | 0.387145 | 0.000714098 | 640 | 8189.39ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 6018.6 | 79274.7 | 0.240675 | 0.0582492 | 5.82438e+06 | 0.611657 | 2.67439 | 0.2679 | 0.000730888 | 160 | 8550.63ms | 500299 |
| Glaze | 3(Loss) | true | 5704.11 | 83645.4 | 0.136799 | 0.202205 | 8.3797e+06 | 0.643236 | 2.43953 | 0.423215 | 0.00077919 | 640 | 8714.32ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4902.31 | 97326.1 | 0.0794257 | 0.0319498 | 1.52975e+07 | 0.748019 | 3.62113 | 0.664961 | 0.00143987 | 2560 | 9457.73ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6558.05 | 72753.7 | 0.0761925 | 0.610727 | 7.86636e+06 | 0.560197 | 1.96529 | 0.380379 | 0.000691688 | 2560 | 8151.16ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 6097.69 | 78246.4 | 0.0901033 | 0.236943 | 1.27248e+07 | 0.603106 | 2.64741 | 0.261134 | 0.000698054 | 2560 | 8415.01ms | 500299 |
| Glaze | 3(Loss) | true | 5779.64 | 82552.3 | 0.0769925 | 0.284287 | 1.03418e+07 | 0.637307 | 2.41021 | 0.415945 | 0.00075917 | 2560 | 8654.18ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 5023.38 | 94980.3 | 0.443135 | 0.0774048 | 1.41719e+07 | 0.730604 | 3.5918 | 0.657673 | 0.0013803 | 80 | 9356.17ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14912 | 73669.5 | 0.127876 | 0.330124 | 1.13596e+07 | 0.246485 | 0.883918 | 0.130809 | 0.000353313 | 1280 | 8301.05ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 8664.3 | 126791 | 0.131795 | 0.0861176 | 3.57428e+07 | 0.422524 | 1.53645 | 0.131762 | 0.000322155 | 1280 | 5635.46ms | 1151920 |
| Glaze | 3(Loss) | true | 8577.17 | 128079 | 0.0933104 | 0.127367 | 1.82822e+07 | 0.428165 | 1.68379 | 0.227872 | 0.000447606 | 1280 | 5553.56ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 7640.74 | 143776 | 0.174614 | 0.177419 | 4.03378e+07 | 0.477431 | 2.01914 | 0.324154 | 0.000429875 | 640 | 6065.16ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15175.3 | 72391.2 | 0.0852751 | 0.00850918 | 9.75565e+06 | 0.241369 | 0.872196 | 0.12787 | 0.000345206 | 2560 | 8239.4ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 8746.06 | 125606 | 0.128995 | 0.145627 | 3.36026e+07 | 0.416325 | 1.52473 | 0.128823 | 0.000313343 | 1280 | 5576.23ms | 1151920 |
| Glaze | 3(Loss) | true | 8706.6 | 126175 | 0.128319 | 0.103303 | 1.67768e+07 | 0.421517 | 1.67105 | 0.224715 | 0.000424494 | 640 | 5520.88ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 7807.33 | 140708 | 0.24389 | 0.0228583 | 3.76857e+07 | 0.465267 | 2.0064 | 0.320989 | 0.000412602 | 320 | 5993ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1780.25 | 30196.7 | 0.117831 | 0.0504565 | 3.241e+06 | 2.05663 | 9.04516 | 1.88291 | 0.00360931 | 2560 | 5977.71ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 1528.35 | 35173.8 | 0.104312 | 0.330736 | 3.44625e+06 | 2.41316 | 10.81 | 2.20211 | 0.00354981 | 2560 | 6240.82ms | 56369 |
| Glaze | 3(Loss) | true | 1365.36 | 39372.5 | 0.140289 | 0.531567 | 7.81043e+06 | 2.67979 | 11.6917 | 2.33726 | 0.00823008 | 2560 | 6450.38ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1179.5 | 45576.8 | 0.0985945 | 0.125524 | 5.16931e+06 | 3.12125 | 13.1841 | 2.37162 | 0.00610249 | 2560 | 6763.82ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2508.44 | 21430.7 | 0.139092 | 0.0863592 | 2.27468e+06 | 1.46814 | 6.89748 | 1.38509 | 0.00257493 | 2560 | 5775.72ms | 56369 |
| Glaze | 2(Loss) | true | 2046.5 | 26268.1 | 0.191033 | 0.307359 | 6.44632e+06 | 1.79732 | 9.28209 | 1.77578 | 0.00246937 | 2560 | 6041.02ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 2028.68 | 26498.8 | 0.267356 | 0.161119 | 6.42455e+06 | 1.81623 | 8.65784 | 1.70377 | 0.00246172 | 1280 | 6035.23ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1535.03 | 35020.6 | 0.22538 | 0.0775327 | 7.97422e+06 | 2.39595 | 10.7827 | 1.82022 | 0.00473782 | 1280 | 6486.04ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11857.3 | 4533.73 | 0.189973 | 0.348018 | 2225.44 | 0.323722 | 1.4673 | 0.218578 | 0.000426357 | 30 | 9109.56ms | 56369 |
| Glaze | 2(Loss) | true | 3583.38 | 15001.9 | 0.199971 | 0.0323656 | 1.15196e+06 | 1.03595 | 3.4819 | 0.48658 | 0.000315915 | 1280 | 5166.04ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12210.2 | 4402.68 | 0.279323 | 0.0675269 | 96789.1 | 0.312615 | 1.45754 | 0.216325 | 0.000320988 | 640 | 9041.16ms | 56369 |
| Glaze | 2(Loss) | true | 3887.28 | 13829.1 | 0.236714 | 0.238755 | 685830 | 0.955735 | 3.39273 | 0.467048 | 0.000209446 | 640 | 5098.14ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2164.6 | 36990.1 | 0.131792 | 0.166444 | 6.08396e+06 | 1.70156 | 7.49467 | 1.51968 | 0.00294627 | 2560 | 6316.78ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2070.65 | 38668.4 | 0.193753 | 0.187803 | 7.18485e+06 | 1.77682 | 7.7244 | 1.52753 | 0.0027065 | 1280 | 6427.59ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 1659.11 | 48259.9 | 0.0932895 | 0.261241 | 5.18894e+06 | 2.22733 | 9.09751 | 1.60914 | 0.00622488 | 2560 | 6900.91ms | 83958 |
| Glaze | 4(Loss) | true | 1652.05 | 48466.3 | 0.108446 | 0.625511 | 7.07202e+06 | 2.23412 | 10.5699 | 2.17235 | 0.00436873 | 2560 | 6879.84ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2952.05 | 27123 | 0.152219 | 0.463883 | 2.18184e+06 | 1.25501 | 6.05873 | 1.18688 | 0.00155989 | 1280 | 6045.41ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2690.3 | 29762 | 0.167798 | 0.0658151 | 6.38468e+06 | 1.37211 | 6.28435 | 1.19429 | 0.0016924 | 2560 | 6184.71ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 2258.32 | 35454.9 | 0.146586 | 0.0095002 | 3.45739e+06 | 1.63898 | 7.50185 | 1.24361 | 0.00279989 | 1280 | 6448.61ms | 83958 |
| Glaze | 4(Loss) | true | 2151.62 | 37213.2 | 0.106952 | 0.143442 | 4.05521e+06 | 1.70755 | 8.9482 | 1.79409 | 0.00329846 | 2560 | 6543.23ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13623.6 | 6606.07 | 0.19343 | 0.0621027 | 4898.41 | 0.278273 | 1.31958 | 0.22966 | 0.000391367 | 30 | 9245.07ms | 94370 |
| Glaze | 2(Loss) | true | 3135.99 | 28698.5 | 0.226231 | 0.126947 | 2.69776e+06 | 1.182 | 4.13906 | 0.647314 | 0.00146741 | 640 | 5859.62ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13842.5 | 6501.59 | 0.209676 | 0.065842 | 475747 | 0.272333 | 1.31388 | 0.228367 | 0.000304362 | 2560 | 9249.57ms | 94370 |
| Glaze | 2(Loss) | true | 3416.67 | 26340.9 | 0.220774 | 0.120683 | 4.3288e+06 | 1.08402 | 4.08171 | 0.635107 | 0.00132846 | 1280 | 5741.04ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2269.58 | 23686.1 | 0.136369 | 0.161321 | 2.67092e+06 | 1.63228 | 6.5991 | 1.38794 | 0.00322697 | 2560 | 5598.5ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2151.72 | 24983.6 | 0.16341 | 0.0801166 | 266677 | 1.73378 | 7.81346 | 1.43252 | 0.00300897 | 160 | 5718.59ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 1744.97 | 30807.2 | 0.276226 | 0.184245 | 2.31732e+06 | 2.12345 | 8.06191 | 1.54989 | 0.00775387 | 320 | 5977.64ms | 56369 |
| Glaze | 4(Loss) | true | 1203.9 | 44652.9 | 0.182895 | 0.0530026 | 4.26856e+06 | 3.06861 | 13.9173 | 2.79446 | 0.00777699 | 640 | 6699.39ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2939.58 | 18287.5 | 0.351389 | 0.0529793 | 2.64281e+06 | 1.25619 | 5.14441 | 1.06575 | 0.00213066 | 640 | 5610.14ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2733.19 | 19668.5 | 0.379544 | 0.0110888 | 891634 | 1.35899 | 6.36522 | 1.11217 | 0.00184399 | 160 | 5625.45ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 2256.7 | 23821.4 | 0.307656 | 0.219125 | 1.71876e+06 | 1.64285 | 6.42486 | 1.20006 | 0.00635844 | 320 | 5829.77ms | 56369 |
| Glaze | 4(Loss) | true | 1404.32 | 38280.3 | 0.105027 | 0.0170098 | 4.13797e+06 | 2.60892 | 12.3089 | 2.44115 | 0.0068254 | 2560 | 6569.48ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2991.22 | 26767.9 | 0.125613 | 0.396108 | 2.89427e+06 | 1.23696 | 5.31245 | 1.06882 | 0.00214268 | 2560 | 5776.36ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2799.12 | 28604.9 | 0.222935 | 0.0166465 | 1.04107e+07 | 1.31252 | 5.67411 | 1.00694 | 0.00217216 | 2560 | 5854.17ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 2469.6 | 32421.7 | 0.320422 | 0.00630404 | 3.45355e+06 | 1.49444 | 5.65536 | 1.05739 | 0.00508126 | 320 | 6093.37ms | 83958 |
| Glaze | 4(Loss) | true | 1497.39 | 53472.2 | 0.151826 | 0.00349468 | 4.21823e+06 | 2.46507 | 12.0583 | 2.5183 | 0.00846216 | 640 | 7150.85ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3750.06 | 21351.3 | 0.127976 | 0.0956837 | 1.91136e+06 | 0.988582 | 4.33639 | 0.852939 | 0.00160094 | 2560 | 5705.97ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3453.63 | 23183.9 | 0.185252 | 0.150965 | 2.36105e+06 | 1.068 | 4.70222 | 0.791825 | 0.0016154 | 1280 | 5813.3ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 3115.34 | 25701.4 | 0.140742 | 0.352404 | 3.34968e+06 | 1.1773 | 4.56881 | 0.825806 | 0.00428966 | 2560 | 6004.7ms | 83958 |
| Glaze | 4(Loss) | true | 1723.72 | 46451.1 | 0.0967178 | 0.0964341 | 5.16708e+06 | 2.14302 | 10.9717 | 2.2798 | 0.00676681 | 2560 | 6981.39ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1390.01 | 36590.1 | 0.105357 | 0.311094 | 3.80446e+06 | 2.65658 | 9.4129 | 1.79957 | 0.00253838 | 2560 | 6359.07ms | 53331 |
| Jsonifier | 2(Loss) | true | 1345.74 | 37793.5 | 0.135121 | 0.0423936 | 6.67605e+06 | 2.73716 | 8.46888 | 1.67681 | 0.0117815 | 2560 | 6341.35ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 1172.34 | 43383.5 | 0.153178 | 0.217788 | 5.65265e+06 | 3.1493 | 9.50897 | 1.75819 | 0.0101871 | 1280 | 6674.47ms | 53331 |
| Glaze | 4(Loss) | true | 1060.95 | 47938.4 | 0.108614 | 0.225662 | 6.94031e+06 | 3.46887 | 11.6061 | 2.23528 | 0.0226504 | 2560 | 6852.64ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1877.89 | 27083.8 | 0.240588 | 0.117754 | 2.71736e+06 | 1.9693 | 6.21493 | 1.16005 | 0.00887356 | 640 | 6199.9ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 1864.19 | 27282.8 | 0.1284 | 0.0116559 | 3.14156e+06 | 1.98268 | 7.16016 | 1.28301 | 0.00200288 | 2560 | 6152.09ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 1403.84 | 36229.5 | 0.167548 | 0.0952949 | 4.71641e+06 | 2.63377 | 7.34685 | 1.26528 | 0.0136365 | 1280 | 6673.47ms | 53331 |
| Glaze | 4(Loss) | true | 1371.38 | 37087.1 | 0.218556 | 0.0373769 | 4.20485e+06 | 2.67748 | 9.34363 | 1.71662 | 0.0190192 | 640 | 6735.78ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12810.4 | 4361.07 | 0.178299 | 0.0746582 | 2418.48 | 0.299065 | 1.03762 | 0.162817 | 0.000153633 | 40 | 9037.29ms | 58581 |
| Glaze | 2(Loss) | true | 3941.72 | 14173.3 | 0.58636 | 1.30603 | 4.42029e+06 | 0.937029 | 2.5791 | 0.38405 | 0.000248001 | 640 | 5121.24ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13175.4 | 4240.27 | 0.149917 | 0.212899 | 1616.41 | 0.29195 | 1.02825 | 0.160683 | 0.000147659 | 40 | 9013ms | 58581 |
| Glaze | 2(Loss) | true | 4542.21 | 12299.6 | 0.372786 | 0.434596 | 2.69098e+06 | 0.820583 | 2.49373 | 0.365887 | 0.0001531 | 1280 | 5063ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1543.57 | 40222.9 | 0.114176 | 0.181642 | 5.39926e+06 | 2.39506 | 7.59561 | 1.48311 | 0.00969446 | 2560 | 6426.19ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 1453.39 | 42718.8 | 0.112721 | 0.203437 | 5.93594e+06 | 2.54301 | 8.14584 | 1.52334 | 0.00866251 | 2560 | 6590.98ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 1296.79 | 47877.4 | 0.216263 | 0.275426 | 6.86127e+06 | 2.85103 | 7.86766 | 1.43557 | 0.0139655 | 640 | 6862.88ms | 65103 |
| Glaze | 4(Loss) | true | 1126.49 | 55115.4 | 0.0996878 | 0.15172 | 7.72806e+06 | 3.27529 | 10.8265 | 2.09731 | 0.0202585 | 2560 | 7205.81ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2093.92 | 29651.1 | 0.179579 | 0.00423169 | 3.6291e+06 | 1.76677 | 5.76091 | 1.06308 | 0.00736776 | 1280 | 6275.17ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 1925.35 | 32247.2 | 0.114611 | 0.0897382 | 3.49687e+06 | 1.92533 | 6.31185 | 1.10366 | 0.00640591 | 2560 | 6449.56ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 1659.39 | 37415.5 | 0.309077 | 0.186572 | 4.27944e+06 | 2.229 | 6.17965 | 1.05181 | 0.0120555 | 320 | 6728.45ms | 65103 |
| Glaze | 4(Loss) | true | 1434.04 | 43295.3 | 0.101891 | 0.0500531 | 4.98189e+06 | 2.57536 | 8.97446 | 1.67362 | 0.0164117 | 2560 | 7024.3ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12786.1 | 5875.8 | 0.191627 | 0.00907595 | 5071.14 | 0.297428 | 1.09312 | 0.184836 | 0.000126939 | 40 | 9236.73ms | 78778 |
| Glaze | 2(Loss) | true | 3255.33 | 23078.6 | 0.253845 | 0.200767 | 4.39306e+06 | 1.13923 | 2.97034 | 0.474359 | 0.000464557 | 1280 | 5583.18ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13135.4 | 5719.55 | 0.162274 | 0.0714436 | 3445.74 | 0.290035 | 1.08643 | 0.183325 | 6.60083e-05 | 40 | 9174.17ms | 78778 |
| Glaze | 2(Loss) | true | 3674.87 | 20443.9 | 0.230431 | 0.413202 | 5.6813e+06 | 1.00911 | 2.89734 | 0.458364 | 0.0003266 | 2560 | 5441.61ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8472.37 | 6003.09 | 0.39607 | 0.207249 | 723608 | 0.442232 | 1.34196 | 0.236786 | 0.000494084 | 1280 | 9224.11ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 7657.67 | 6641.76 | 0.197459 | 0.405228 | 841065 | 0.487891 | 1.80338 | 0.240442 | 0.000578196 | 4890 | 9267.14ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 5987.8 | 8494.01 | 0.165515 | 0.0544173 | 966520 | 0.622631 | 2.28687 | 0.374998 | 0.00110813 | 4890 | 9494.28ms | 53331 |
| Glaze | 4(Loss) | true | 5594.3 | 9091.47 | 0.123091 | 0.131607 | 612388 | 0.669255 | 2.83884 | 0.459658 | 0.00105415 | 4890 | 9489.48ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9117.99 | 5578.03 | 0.205058 | 0.623799 | 639773 | 0.412461 | 1.26913 | 0.219872 | 0.000447642 | 4890 | 9239.22ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 8115.04 | 6267.43 | 0.470138 | 0.128395 | 1.11132e+06 | 0.464292 | 1.72611 | 0.222666 | 0.00052703 | 1280 | 9285.93ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 6576.02 | 7734.23 | 0.26466 | 0.0832656 | 1.07263e+06 | 0.567402 | 2.12569 | 0.337759 | 0.00106383 | 2560 | 9420.86ms | 53331 |
| Glaze | 4(Loss) | true | 6126.94 | 8301.11 | 0.376779 | 0.0983893 | 626073 | 0.612464 | 2.66288 | 0.419512 | 0.000989428 | 640 | 9466.35ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8534.77 | 7274.6 | 0.158748 | 0.182927 | 652146 | 0.439036 | 1.48024 | 0.249328 | 0.000438764 | 4890 | 9351.36ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 7948.7 | 7810.97 | 0.229344 | 0.0635454 | 9627.34 | 0.474921 | 1.7237 | 0.212786 | 0.000577034 | 30 | 9478.55ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 6602.43 | 9403.67 | 0.224804 | 0.16419 | 2.18531e+06 | 0.56219 | 2.0249 | 0.320016 | 0.00107472 | 4890 | 9580.8ms | 65103 |
| Glaze | 4(Loss) | true | 5572.13 | 11142.4 | 0.288736 | 0.107147 | 662434 | 0.669958 | 2.9569 | 0.498195 | 0.00126324 | 640 | 9702.67ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9000.24 | 6898.38 | 0.181239 | 0.142804 | 764374 | 0.417265 | 1.41691 | 0.234767 | 0.000389008 | 4890 | 9339.34ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 8141.4 | 7626.09 | 0.692178 | 0.0389956 | 891640 | 0.460541 | 1.6604 | 0.198224 | 0.000489225 | 320 | 9417.41ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 7238 | 8577.93 | 0.240326 | 0.261724 | 1.08795e+06 | 0.515811 | 1.88859 | 0.288666 | 0.00101551 | 2560 | 9547.25ms | 65103 |
| Glaze | 4(Loss) | true | 6019.37 | 10314.5 | 0.325286 | 0.00266621 | 720462 | 0.619403 | 2.81644 | 0.466016 | 0.00118015 | 640 | 9688.28ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1890.31 | 5959.25 | 0.228363 | 0.00685526 | 905613 | 1.98846 | 8.77845 | 1.65184 | 0.00361145 | 4890 | 9193.52ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1413.36 | 7970.23 | 0.196889 | 0.0594589 | 1.20418e+06 | 2.64513 | 11.7735 | 2.27087 | 0.00546356 | 4890 | 9415.27ms | 11812 |
| Glaze | 3(Loss) | true | 1273.34 | 8846.68 | 0.131456 | 0.206888 | 661352 | 2.92711 | 13.8522 | 2.69303 | 0.00296816 | 4890 | 9490.25ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1022.66 | 11015.2 | 0.248033 | 0.206714 | 955471 | 3.64222 | 15.3871 | 2.86044 | 0.00584853 | 1280 | 9687.72ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2186.99 | 5150.82 | 0.242181 | 0.485183 | 760922 | 1.72469 | 7.92389 | 1.45124 | 0.00293741 | 4890 | 9219ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1581.77 | 7121.66 | 0.258242 | 0.236349 | 865877 | 2.37572 | 10.919 | 2.07027 | 0.00483777 | 2560 | 9376.53ms | 11812 |
| Glaze | 3(Loss) | true | 1441.5 | 7814.66 | 0.15147 | 0.136328 | 685149 | 2.59114 | 12.7682 | 2.44937 | 0.00225093 | 4890 | 9478.27ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1098.89 | 10251.1 | 0.128085 | 0.0365896 | 843040 | 3.3978 | 14.5966 | 2.67931 | 0.00553621 | 4890 | 9752.51ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6738.65 | 1671.67 | 0.343992 | 0.322125 | 84652.1 | 0.590483 | 2.20149 | 0.298764 | 0.000849838 | 2560 | 8767.24ms | 11812 |
| Glaze | 2(Loss) | true | 2718.47 | 4143.8 | 0.262177 | 0.133267 | 302154 | 1.40113 | 5.68134 | 0.828565 | 0.00132909 | 2560 | 9042.7ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7776.07 | 1448.65 | 0.332294 | 0.0264684 | 926.9 | 0.521984 | 2.15222 | 0.287589 | 0.00044023 | 40 | 8733.61ms | 11812 |
| Glaze | 2(Loss) | true | 3078.81 | 3658.82 | 0.301249 | 0.0499364 | 311010 | 1.23852 | 5.37454 | 0.765324 | 0.000736837 | 2560 | 8991.95ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2664.55 | 9086.68 | 0.212703 | 0.11162 | 956310 | 1.40192 | 5.79585 | 1.06818 | 0.00195825 | 2560 | 9513.16ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 2450.7 | 9879.58 | 0.139938 | 0.18189 | 934671 | 1.52705 | 6.34008 | 1.1754 | 0.00358909 | 4890 | 9625.88ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 2061.15 | 11746.8 | 0.122206 | 0.471687 | 1.0077e+06 | 1.80839 | 7.57783 | 1.36387 | 0.00278329 | 4890 | 9731.28ms | 25388 |
| Glaze | 4(Loss) | true | 1731.35 | 13984.4 | 0.340628 | 0.063146 | 1.4522e+06 | 2.13995 | 9.62408 | 1.90637 | 0.00540013 | 640 | 5142.58ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2957.15 | 8187.58 | 0.143156 | 0.194326 | 671796 | 1.26833 | 5.40744 | 0.977194 | 0.00166952 | 4890 | 9555.52ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 2630.64 | 9203.81 | 0.347805 | 0.173776 | 1.31165e+06 | 1.4231 | 5.95214 | 1.08441 | 0.00348741 | 1280 | 9629.2ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 2202.75 | 10991.7 | 0.209011 | 0.286696 | 1.35115e+06 | 1.69126 | 7.1973 | 1.27667 | 0.00247972 | 2560 | 5029.43ms | 25388 |
| Glaze | 4(Loss) | true | 1869.54 | 12950.7 | 0.0781879 | 0.102836 | 262485 | 2.00244 | 9.11895 | 1.79297 | 0.00532529 | 2560 | 5140.67ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12014.2 | 2479.4 | 0.240857 | 0.192516 | 174390 | 0.324248 | 1.52329 | 0.246262 | 0.000395347 | 4890 | 8873.1ms | 31235 |
| Glaze | 2(Loss) | true | 3701.13 | 8048.36 | 0.326042 | 0.0946211 | 1.76279e+06 | 1.00628 | 3.70908 | 0.635281 | 0.00242585 | 2560 | 9404.35ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13294.3 | 2240.66 | 0.255065 | 0.347165 | 159722 | 0.294845 | 1.50389 | 0.241684 | 0.000221227 | 4890 | 8821.19ms | 31235 |
| Glaze | 2(Loss) | true | 4324.57 | 6888.09 | 0.213606 | 0.131232 | 1.0586e+06 | 0.865992 | 3.57378 | 0.606211 | 0.00207471 | 4890 | 9272.35ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2548.68 | 4419.85 | 0.103134 | 0.0818948 | 831.156 | 1.50113 | 6.63393 | 1.22773 | 0.00343083 | 40 | 9067.25ms | 11812 |
| Jsonifier | 2(Loss) | true | 2370.12 | 4752.85 | 0.242013 | 0.0025972 | 338707 | 1.60006 | 5.49763 | 1.0359 | 0.00337127 | 2560 | 9040.14ms | 11812 |
| simdjson (ondemand) | 3(Loss) | true | 2086.91 | 5397.85 | 0.15753 | 0.0478434 | 353569 | 1.81241 | 7.93854 | 1.5331 | 0.00240846 | 4890 | 9090.13ms | 11812 |
| Glaze | 4(Loss) | true | 1891.56 | 5955.31 | 0.155223 | 0.448288 | 417860 | 1.99089 | 8.9062 | 1.63055 | 0.00465881 | 4890 | 9192.51ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2598.52 | 4335.09 | 0.198043 | 0.12355 | 360432 | 1.46044 | 6.50423 | 1.19286 | 0.00309915 | 4890 | 9052.89ms | 11812 |
| Jsonifier | 2(Loss) | true | 2436.22 | 4623.89 | 0.198756 | 0.0338168 | 413013 | 1.55294 | 5.36776 | 1.00102 | 0.00312775 | 4890 | 9067.35ms | 11812 |
| simdjson (ondemand) | 3(Loss) | true | 2114.69 | 5326.93 | 0.387689 | 0.10686 | 545920 | 1.78087 | 7.78539 | 1.49399 | 0.00214553 | 1280 | 9102.64ms | 11812 |
| Glaze | 4(Loss) | true | 1947.49 | 5784.26 | 0.2363 | 0.049976 | 478260 | 1.93777 | 8.72097 | 1.585 | 0.00453458 | 2560 | 9187.84ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4360.5 | 5552.55 | 0.201379 | 0.206188 | 611396 | 0.863961 | 3.66445 | 0.628368 | 0.0019208 | 4890 | 9133.65ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 3904.97 | 6200.28 | 0.194276 | 0.0126218 | 709531 | 0.961373 | 4.11399 | 0.746495 | 0.00120636 | 4890 | 9198.75ms | 25388 |
| Jsonifier | 3(Loss) | true | 3428.38 | 7062.19 | 0.214506 | 0.136247 | 587484 | 1.09302 | 4.06854 | 0.703167 | 0.0018323 | 2560 | 9304.63ms | 25388 |
| Glaze | 4(Loss) | true | 2597.38 | 9321.66 | 0.140575 | 0.163391 | 839678 | 1.43703 | 6.60923 | 1.22243 | 0.00434996 | 4890 | 9470.31ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4493.2 | 5388.56 | 0.249658 | 0.47855 | 463315 | 0.839221 | 3.6041 | 0.61214 | 0.00182217 | 2560 | 9201.06ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 3978.92 | 6085.05 | 0.17594 | 0.575506 | 560488 | 0.946314 | 4.04274 | 0.728297 | 0.00103891 | 4890 | 9175.56ms | 25388 |
| Jsonifier | 3(Loss) | true | 3497.94 | 6921.76 | 0.158402 | 0.0380679 | 587846 | 1.07367 | 4.00804 | 0.686939 | 0.00174031 | 4890 | 9332.27ms | 25388 |
| Glaze | 4(Loss) | true | 2615.8 | 9256.02 | 0.278591 | 0.0235037 | 851122 | 1.43226 | 6.52269 | 1.20124 | 0.00415326 | 1280 | 9553.69ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2038.18 | 50680.2 | 0.254153 | 0.0159666 | 5.30904e+06 | 1.81295 | 8.36533 | 1.68497 | 0.00321046 | 320 | 7017.43ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 1908.82 | 54114.8 | 0.107656 | 0.0811651 | 8.68855e+06 | 1.92971 | 9.23609 | 1.87761 | 0.00277988 | 2560 | 7160.98ms | 108313 |
| Glaze | 3(Loss) | true | 1757.86 | 58762.1 | 0.111124 | 0.0221249 | 5.45786e+06 | 2.10021 | 10.549 | 1.88057 | 0.00277593 | 1280 | 7469.81ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 1469.9 | 70273.8 | 0.141472 | 0.0382287 | 6.32566e+06 | 2.51188 | 12.2335 | 1.8756 | 0.00224357 | 640 | 8008.1ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2357.5 | 43815.6 | 0.144457 | 0.0364372 | 5.12796e+06 | 1.56498 | 7.61262 | 1.50466 | 0.00271495 | 1280 | 6777.09ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 2200.87 | 46934 | 0.175475 | 0.0207549 | 4.34095e+06 | 1.67652 | 8.48667 | 1.69815 | 0.00242717 | 640 | 6926.98ms | 108313 |
| Glaze | 3(Loss) | true | 1966.56 | 52526 | 0.121575 | 0.287293 | 5.21972e+06 | 1.87798 | 9.83872 | 1.71025 | 0.00240766 | 1280 | 7263.24ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 1595.13 | 64756.6 | 0.115646 | 0.0359818 | 7.17853e+06 | 2.31033 | 11.5811 | 1.72087 | 0.00214969 | 1280 | 7851.66ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14015.5 | 7370.08 | 0.186976 | 0.0435482 | 486133 | 0.267673 | 1.42732 | 0.210972 | 0.000278248 | 2560 | 9372.59ms | 108313 |
| Glaze | 2(Loss) | true | 2549.01 | 40523.6 | 0.244069 | 0.364108 | 2.50428e+07 | 1.44812 | 3.27327 | 0.412047 | 0.000367955 | 2560 | 6454.78ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14318.2 | 7214.26 | 0.143206 | 0.0218169 | 521934 | 0.262082 | 1.42225 | 0.209809 | 0.00023494 | 4890 | 9322.76ms | 108313 |
| Glaze | 2(Loss) | true | 2704.72 | 38190.8 | 0.24081 | 0.282163 | 2.16525e+07 | 1.35968 | 3.22148 | 0.400866 | 0.000309195 | 2560 | 6359.54ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2948.99 | 59399.4 | 0.0839531 | 0.023149 | 6.36615e+06 | 1.2512 | 6.16061 | 1.21127 | 0.00166266 | 2560 | 7472.84ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 2836.03 | 61765.1 | 0.111586 | 0.0303528 | 6.08023e+06 | 1.30197 | 5.97012 | 1.16832 | 0.00169407 | 1280 | 7598.77ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 2356.23 | 74342.6 | 0.103607 | 0.079008 | 1.51879e+07 | 1.56516 | 7.52984 | 1.13013 | 0.00126835 | 2560 | 8251.29ms | 183677 |
| Glaze | 4(Loss) | true | 1971.88 | 88833.2 | 0.101657 | 0.0158811 | 1.04384e+07 | 1.86741 | 9.19428 | 1.72513 | 0.0028498 | 1280 | 9001.46ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3332.6 | 52561.9 | 0.0855777 | 0.0688755 | 5.17969e+06 | 1.10653 | 5.71695 | 1.10498 | 0.00142309 | 2560 | 7241.12ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 3193.63 | 54849.2 | 0.0930324 | 0.208755 | 6.66576e+06 | 1.15538 | 5.52803 | 1.06246 | 0.00142743 | 2560 | 7348.36ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 2560.85 | 68402.2 | 0.0730232 | 0.0725271 | 6.38707e+06 | 1.44206 | 7.14903 | 1.03976 | 0.00115399 | 2560 | 8058.62ms | 183677 |
| Glaze | 4(Loss) | true | 2113.33 | 82887.1 | 0.0817644 | 0.0954671 | 1.17582e+07 | 1.74443 | 8.76974 | 1.62404 | 0.00269289 | 2560 | 8778.48ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15729.7 | 12972.4 | 0.15526 | 0.00324318 | 1.03848e+06 | 0.236092 | 1.27353 | 0.220992 | 0.000277326 | 2560 | 5084.79ms | 213963 |
| Glaze | 2(Loss) | true | 3248.66 | 62810.8 | 0.119783 | 0.0415171 | 1.44911e+07 | 1.13678 | 3.61823 | 0.568229 | 0.00082622 | 2560 | 7625.57ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15988.4 | 12762.4 | 0.175519 | 0.667604 | 1.28456e+06 | 0.232708 | 1.27094 | 0.220403 | 0.000257255 | 2560 | 5080.19ms | 213963 |
| Glaze | 2(Loss) | true | 3798.88 | 53713.4 | 0.130883 | 0.055398 | 1.26524e+07 | 0.971843 | 3.58777 | 0.561621 | 0.000832109 | 2560 | 7162.24ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5709.84 | 18090.8 | 0.184029 | 0.0819026 | 1.41872e+06 | 0.647532 | 2.68814 | 0.613666 | 0.000801129 | 1280 | 5343.67ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 4857.78 | 21263.9 | 0.131576 | 0.0201086 | 2.0039e+06 | 0.761929 | 3.41249 | 0.519255 | 0.00142626 | 2560 | 5509.36ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 4709.16 | 21935 | 0.267087 | 0.256111 | 2.19664e+06 | 0.783938 | 3.73459 | 0.639416 | 0.000996014 | 640 | 5552.02ms | 108313 |
| Glaze | 4(Loss) | true | 3153.21 | 32758.8 | 0.118323 | 0.0961807 | 3.84623e+06 | 1.1714 | 5.8565 | 1.1492 | 0.0012332 | 2560 | 6067.37ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6094.07 | 16950.1 | 0.227739 | 0.105525 | 1.90735e+06 | 0.606065 | 2.5314 | 0.567642 | 0.000709987 | 1280 | 5297.05ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 5147.83 | 20065.8 | 0.291126 | 0.117483 | 2.18402e+06 | 0.719846 | 3.2557 | 0.473231 | 0.00134217 | 640 | 5477.26ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 5100.43 | 20252.3 | 0.224347 | 0.0717255 | 2.6424e+06 | 0.726228 | 3.55037 | 0.588046 | 0.000809041 | 1280 | 5461.29ms | 108313 |
| Glaze | 4(Loss) | true | 3354.62 | 30791.9 | 0.110231 | 0.0907818 | 2.9493e+06 | 1.10037 | 5.67242 | 1.09798 | 0.00104964 | 2560 | 5967.22ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7397.78 | 23678.5 | 0.166663 | 0.358124 | 1.9934e+06 | 0.499176 | 2.21256 | 0.468181 | 0.000641377 | 1280 | 5666.61ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 6763.84 | 25897.7 | 0.137542 | 0.13354 | 3.24813e+06 | 0.54793 | 2.52163 | 0.402005 | 0.000536287 | 2560 | 5740.61ms | 183677 |
| Jsonifier (two-stage) | 3(Loss) | true | 6542.25 | 26774.9 | 0.139882 | 0.0533083 | 3.59102e+06 | 0.562429 | 2.35689 | 0.325849 | 0.000845829 | 2560 | 5793.08ms | 183677 |
| Glaze | 4(Loss) | true | 3970.46 | 44117.8 | 0.096556 | 0.279286 | 4.64544e+06 | 0.923658 | 4.97556 | 1.01881 | 0.000824709 | 2560 | 6664.93ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7774.97 | 22529.7 | 0.163964 | 0.0661404 | 1.7467e+06 | 0.475281 | 2.12003 | 0.441041 | 0.000614424 | 1280 | 5602.97ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 7262.42 | 24119.8 | 0.199513 | 0.0341771 | 1.48207e+06 | 0.510556 | 2.413 | 0.371712 | 0.000432034 | 640 | 5670.52ms | 183677 |
| Jsonifier (two-stage) | 3(Loss) | true | 6849.96 | 25572.1 | 0.171072 | 0.0847647 | 4.89927e+06 | 0.536093 | 2.26444 | 0.298709 | 0.000797662 | 2560 | 5751.56ms | 183677 |
| Glaze | 4(Loss) | true | 4144.19 | 42268.4 | 0.27876 | 0.0143523 | 4.44265e+06 | 0.888581 | 4.86692 | 0.988605 | 0.000699683 | 320 | 6579.3ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 642.576 | 2.72221e+06 | 0.153279 | 0.388625 | 2.78566e+09 | 5.68978 | 25.0001 | 5.53749 | 0.0321103 | 160 | 8762.15ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 554.823 | 3.15276e+06 | 0.129763 | 0.213743 | 2.67798e+09 | 6.55539 | 27.5543 | 6.15364 | 0.0356701 | 160 | 10099.3ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 528.064 | 3.31252e+06 | 0.0916652 | 0.211473 | 7.37595e+08 | 6.89459 | 32.4164 | 5.82363 | 0.0153051 | 80 | 5159.23ms | 1834197 |
| Glaze | 4(Loss) | true | 490.039 | 3.56957e+06 | 0.124305 | 0.561505 | 1.57507e+09 | 7.46272 | 31.8854 | 6.52083 | 0.0377168 | 80 | 5539.35ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 747.887 | 2.33889e+06 | 0.114731 | 0.101019 | 5.76068e+08 | 4.85627 | 22.0371 | 4.84356 | 0.0309669 | 80 | 8775.8ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 628.107 | 2.78492e+06 | 0.0881382 | 0.0741567 | 9.63992e+08 | 5.79642 | 24.5892 | 5.45959 | 0.0345756 | 160 | 10110ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 611.617 | 2.86e+06 | 0.08372 | 0.129672 | 4.5865e+08 | 5.96567 | 29.4207 | 5.12148 | 0.00966933 | 80 | 10280.4ms | 1834197 |
| Glaze | 4(Loss) | true | 542.09 | 3.22682e+06 | 0.086585 | 0.118751 | 6.24489e+08 | 6.75089 | 28.9165 | 5.82553 | 0.0365023 | 80 | 5586.56ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1541.36 | 1.18934e+06 | 0.0711197 | 0.0693017 | 2.2895e+08 | 2.36903 | 7.89102 | 1.13199 | 0.0033192 | 320 | 8128.57ms | 1922245 |
| Glaze | 2(Loss) | true | 445.794 | 3.92252e+06 | 0.0735484 | 0.0657995 | 6.65835e+08 | 8.19079 | 15.9389 | 0.996709 | 0.00243716 | 80 | 6051.21ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1541.08 | 1.18955e+06 | 0.0984048 | 0.0483489 | 2.19239e+08 | 2.36331 | 7.89068 | 1.13191 | 0.00332174 | 160 | 8124.87ms | 1922245 |
| Glaze | 2(Loss) | true | 462.926 | 3.77736e+06 | 0.12666 | 0.262522 | 1.83124e+09 | 7.91966 | 15.9375 | 0.996385 | 0.00259677 | 80 | 5815.76ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2046.92 | 3.42527e+06 | 0.0836191 | 0.288829 | 6.56282e+08 | 1.78213 | 7.38324 | 1.56397 | 0.00876743 | 80 | 5319.36ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 1928.12 | 3.6363e+06 | 0.101263 | 0.226215 | 5.42353e+08 | 1.89269 | 8.69683 | 1.50266 | 0.00365089 | 40 | 5606.56ms | 7351818 |
| Jsonifier | 3(Loss) | true | 1804.24 | 3.88598e+06 | 0.185293 | 0.110054 | 4.14773e+09 | 2.02341 | 8.8552 | 2.00184 | 0.00765193 | 80 | 5981.55ms | 7351818 |
| Glaze | 4(Loss) | true | 1513.93 | 4.63117e+06 | 0.105567 | 0.0447232 | 9.56088e+08 | 2.41344 | 11.0048 | 2.24954 | 0.00984058 | 40 | 7149.33ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2285.34 | 3.06792e+06 | 0.0795739 | 0.213941 | 4.7678e+08 | 1.59696 | 6.64341 | 1.39073 | 0.00843319 | 80 | 5313.72ms | 7351818 |
| simdjson (ondemand) | 2(Loss) | true | 2199.35 | 3.18787e+06 | 0.124692 | 0.118176 | 1.26405e+09 | 1.6591 | 7.94986 | 1.32761 | 0.00221822 | 80 | 5467.24ms | 7351818 |
| Jsonifier | 3(Loss) | true | 1993.57 | 3.51692e+06 | 0.258358 | 0.276855 | 6.60476e+09 | 1.8298 | 8.11529 | 1.82863 | 0.00726873 | 80 | 6014.68ms | 7351818 |
| Glaze | 4(Loss) | true | 1624.96 | 4.31471e+06 | 0.0795644 | 0.207328 | 9.42824e+08 | 2.24943 | 10.264 | 2.0761 | 0.0094881 | 80 | 7143.56ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5131.16 | 1.86211e+06 | 0.0592929 | 0.0445806 | 1.95045e+08 | 0.711406 | 2.30583 | 0.413083 | 0.000712473 | 160 | 6133.71ms | 10018896 |
| Glaze | 2(Loss) | true | 2042.75 | 4.636e+06 | 0.109217 | 0.00462471 | 1.02548e+09 | 1.78401 | 4.20017 | 0.47254 | 0.00119272 | 40 | 7161.52ms | 9930228 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5190.65 | 1.84077e+06 | 0.0931028 | 0.0557837 | 2.3497e+08 | 0.702981 | 2.29283 | 0.411975 | 0.000707808 | 80 | 6107.3ms | 10018896 |
| Glaze | 2(Loss) | true | 2710.88 | 3.49341e+06 | 0.238511 | 0.0713487 | 2.77699e+09 | 1.34778 | 4.19976 | 0.472449 | 0.00119026 | 40 | 5429.41ms | 9930228 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20629.3 | 84793.1 | 0.102566 | 0.0646027 | 1.93628e+07 | 0.178313 | 0.533003 | 0.0472518 | 6.25295e-06 | 2560 | 9100.52ms | 1834197 |
| Glaze | 2(Loss) | true | 12826.8 | 136373 | 0.157129 | 0.0258956 | 5.8773e+07 | 0.286311 | 0.973276 | 0.0791432 | 1.16834e-05 | 1280 | 5833.21ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 3783.82 | 462291 | 0.130974 | 0.213574 | 2.34628e+08 | 0.965976 | 2.82137 | 0.220859 | 8.93928e-05 | 640 | 7161.85ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 3697.97 | 473024 | 0.200154 | 0.248492 | 2.86843e+08 | 0.988744 | 4.0642 | 0.783636 | 0.000186047 | 320 | 7265.25ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20598.8 | 84918.8 | 0.106414 | 0.0367913 | 2.09048e+07 | 0.17805 | 0.532789 | 0.0472016 | 4.61395e-06 | 2560 | 9096ms | 1834197 |
| Glaze | 2(Loss) | true | 12843 | 136200 | 0.136945 | 0.142523 | 4.45305e+07 | 0.286034 | 0.973061 | 0.0790952 | 9.94134e-06 | 1280 | 5849.64ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 3796.01 | 460807 | 0.118102 | 0.0700792 | 1.89553e+08 | 0.962097 | 2.82115 | 0.220809 | 8.71175e-05 | 640 | 7150.05ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 3710.94 | 471370 | 0.21054 | 0.182864 | 1.57585e+08 | 0.984951 | 4.06399 | 0.783587 | 0.000185275 | 160 | 7269.85ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20231.5 | 346551 | 0.1348 | 0.239209 | 1.39667e+08 | 0.180725 | 0.531834 | 0.046995 | 1.75169e-06 | 640 | 5699.57ms | 7351818 |
| Glaze | 2(Loss) | true | 11482.7 | 610594 | 0.0960146 | 0.234493 | 2.19968e+08 | 0.317682 | 0.970066 | 0.0784045 | 2.38291e-06 | 640 | 9072.29ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 9451.31 | 741827 | 0.147056 | 0.120963 | 1.90411e+08 | 0.385935 | 1.18376 | 0.077024 | 2.62605e-06 | 160 | 5355.66ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 8460.52 | 828701 | 0.120723 | 0.0819331 | 1.60139e+08 | 0.431311 | 1.62335 | 0.245279 | 2.95675e-06 | 160 | 5894.8ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20225.3 | 346657 | 0.184379 | 0.0299611 | 1.30729e+08 | 0.180381 | 0.531779 | 0.0469824 | 1.36063e-06 | 320 | 5703.71ms | 7351818 |
| Glaze | 2(Loss) | true | 11448.8 | 612399 | 0.173844 | 0.131543 | 3.6269e+08 | 0.31878 | 0.970012 | 0.0783925 | 1.93192e-06 | 320 | 9059.02ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 9458.22 | 741285 | 0.219896 | 0.0420163 | 1.06283e+08 | 0.38607 | 1.18371 | 0.0770115 | 2.20354e-06 | 40 | 5329.16ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 8414.38 | 833245 | 0.206908 | 0.0309729 | 8.917e+07 | 0.433952 | 1.6233 | 0.245267 | 2.66147e-06 | 30 | 5888.98ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1157.54 | 535994 | 0.167507 | 0.16879 | 2.57949e+08 | 3.16746 | 16.914 | 3.2289 | 0.00709224 | 320 | 8029.82ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1048.98 | 591466 | 0.141727 | 0.0117184 | 1.12431e+08 | 3.48947 | 18.0018 | 3.65686 | 0.00951825 | 160 | 8847.63ms | 650573 |
| Glaze | 3(Loss) | true | 1005.66 | 616944 | 0.0650266 | 0.210545 | 1.03004e+08 | 3.64531 | 18.7519 | 3.62555 | 0.0101608 | 640 | 9121.84ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 944.447 | 656929 | 0.144939 | 0.0584485 | 5.80214e+08 | 3.87627 | 19.904 | 3.12267 | 0.00183286 | 640 | 9594.29ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1251.5 | 495753 | 0.286844 | 0.11901 | 1.61775e+08 | 2.92955 | 15.8163 | 2.97652 | 0.00644443 | 80 | 8021.02ms | 650573 |
| Glaze | 2(Loss) | true | 1134.11 | 547069 | 0.146605 | 0.0220222 | 1.02921e+08 | 3.24243 | 17.5425 | 3.35569 | 0.009137 | 160 | 8567.62ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 1130.01 | 549055 | 0.0793543 | 0.193327 | 1.21493e+08 | 3.23988 | 16.9042 | 3.40449 | 0.0090039 | 640 | 8830.18ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1079.25 | 574877 | 0.088615 | 0.0757419 | 1.66091e+08 | 3.39442 | 18.6654 | 2.84594 | 0.00110816 | 640 | 9023.32ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1443.35 | 434616 | 0.0730408 | 0.343126 | 6.44945e+07 | 2.54906 | 10.9376 | 1.0107 | 0.000186693 | 640 | 6654.73ms | 657773 |
| Glaze | 2(Loss) | true | 662.581 | 925048 | 0.0434581 | 0.122592 | 5.17153e+07 | 5.53247 | 11.0376 | 0.719833 | 0.000254122 | 320 | 6469.11ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1444.28 | 434336 | 0.104001 | 0.0714358 | 6.52947e+07 | 2.54677 | 10.9366 | 1.01048 | 0.000181598 | 320 | 6645.08ms | 657773 |
| Glaze | 2(Loss) | true | 688.959 | 889631 | 0.0809243 | 0.0439659 | 1.65855e+08 | 5.3384 | 11.0351 | 0.719257 | 0.000235528 | 320 | 6159.75ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1641.7 | 619344 | 0.0919139 | 0.133366 | 2.07399e+08 | 2.22896 | 11.2977 | 2.25152 | 0.00560265 | 640 | 9117.4ms | 1066167 |
| Jsonifier | 2(Loss) | true | 1596.46 | 636894 | 0.0704681 | 0.059624 | 1.28914e+08 | 2.2945 | 12.4712 | 2.34052 | 0.00425283 | 640 | 9344.33ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 1491.47 | 681726 | 0.109555 | 0.275138 | 1.78499e+08 | 2.45148 | 12.4533 | 1.92987 | 0.00110015 | 320 | 9968.6ms | 1066167 |
| Glaze | 4(Loss) | true | 1355.21 | 750271 | 0.0871495 | 0.040711 | 1.3681e+08 | 2.70196 | 14.6341 | 3.01568 | 0.00660284 | 320 | 5356.75ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1770.77 | 574201 | 0.0772485 | 0.117649 | 1.25918e+08 | 2.06579 | 10.6278 | 2.09763 | 0.00542632 | 640 | 9164.93ms | 1066167 |
| Jsonifier | 2(Loss) | true | 1709.63 | 594733 | 0.0961007 | 0.00369665 | 1.04532e+08 | 2.14365 | 11.8014 | 2.18665 | 0.00390463 | 320 | 9352.23ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 1686.45 | 602909 | 0.0830384 | 0.31769 | 1.60414e+08 | 2.17133 | 11.6965 | 1.76087 | 0.000662074 | 640 | 9419.26ms | 1066167 |
| Glaze | 4(Loss) | true | 1506.85 | 674769 | 0.158096 | 0.0825395 | 4.55207e+07 | 2.43183 | 13.8962 | 2.85123 | 0.0059781 | 40 | 5124.06ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2462.48 | 480632 | 0.167322 | 0.136027 | 1.03479e+08 | 1.48835 | 6.34327 | 0.697949 | 0.000124125 | 160 | 7345.63ms | 1241040 |
| Glaze | 2(Loss) | true | 1144.82 | 1.02127e+06 | 0.0666618 | 0.114646 | 3.70789e+07 | 3.19828 | 6.84795 | 0.612331 | 0.000199679 | 80 | 7082.49ms | 1225970 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2466.72 | 479806 | 0.146966 | 0.0622442 | 7.95582e+07 | 1.48681 | 6.33669 | 0.697719 | 0.000119209 | 160 | 7323.17ms | 1241040 |
| Glaze | 2(Loss) | true | 1211.77 | 964851 | 0.0546649 | 0.0701333 | 4.451e+07 | 3.02856 | 6.84613 | 0.611917 | 0.000189549 | 160 | 6705.81ms | 1225970 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2889.27 | 214738 | 0.246092 | 0.00597205 | 2.23409e+07 | 1.27464 | 7.1932 | 1.27332 | 0.00150659 | 80 | 7735ms | 650573 |
| Glaze | 2(Loss) | true | 2384.58 | 260186 | 0.065741 | 0.0195936 | 3.745e+07 | 1.5423 | 7.73186 | 1.46657 | 0.00258679 | 1280 | 8973.01ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2228.41 | 278421 | 0.173297 | 0.0486089 | 7.44968e+07 | 1.6444 | 8.73304 | 1.54325 | 0.00188088 | 320 | 9568.67ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1903.99 | 325860 | 0.143484 | 0.183581 | 1.3991e+08 | 1.92385 | 10.2138 | 1.49444 | 0.000114714 | 640 | 5391.24ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2894.19 | 214373 | 0.112027 | 0.0598278 | 3.69117e+07 | 1.2715 | 7.1914 | 1.2729 | 0.001479 | 640 | 7713.09ms | 650573 |
| Glaze | 2(Loss) | true | 2555.58 | 242776 | 0.0640847 | 0.154957 | 3.09836e+07 | 1.44207 | 7.70972 | 1.46212 | 0.00255358 | 1280 | 8426.6ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2239.28 | 277069 | 0.118214 | 0.0677859 | 1.37318e+08 | 1.63811 | 8.73124 | 1.54283 | 0.00185411 | 1280 | 9533.6ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 2061.97 | 300894 | 0.232992 | 0.174073 | 7.86371e+07 | 1.78067 | 10.191 | 1.48968 | 4.99079e-05 | 160 | 5008.55ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3479.27 | 292239 | 0.215281 | 0.0254598 | 1.26659e+08 | 1.05401 | 5.61952 | 0.987031 | 0.00093016 | 320 | 9865.16ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 3179.37 | 319804 | 0.477411 | 0.259166 | 1.49187e+09 | 1.14832 | 5.60674 | 0.951423 | 0.00122002 | 640 | 5419.36ms | 1066167 |
| Glaze | 3(Loss) | true | 3051.74 | 333180 | 0.108983 | 0.213384 | 8.43836e+07 | 1.20245 | 6.61314 | 1.34547 | 0.00162051 | 640 | 5452.93ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 2852.06 | 356505 | 0.327243 | 0.0701779 | 1.08884e+08 | 1.28157 | 6.53912 | 0.936119 | 6.44364e-05 | 80 | 5775.66ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3465.27 | 293419 | 0.146201 | 0.187912 | 2.35553e+08 | 1.05985 | 5.61843 | 0.986774 | 0.000922381 | 1280 | 9873.65ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 3330.08 | 305331 | 0.154939 | 0.0295299 | 7.1617e+07 | 1.1012 | 5.60564 | 0.951166 | 0.00111389 | 320 | 5157.88ms | 1066167 |
| Glaze | 3(Loss) | true | 3195.59 | 318181 | 0.170906 | 0.24346 | 1.89254e+08 | 1.15194 | 6.59952 | 1.34271 | 0.00156014 | 640 | 5238.2ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 3047.55 | 333637 | 0.14826 | 0.0277455 | 7.82971e+07 | 1.20189 | 6.5252 | 0.933212 | 2.58373e-05 | 320 | 5495.79ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1272.55 | 6.43628e+06 | 0.0876788 | 0.00105766 | 2.54771e+09 | 2.8673 | 9.44647 | 1.93858 | 0.0189629 | 80 | 9847.07ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 1176.04 | 6.96445e+06 | 0.120813 | 0.014557 | 2.12382e+09 | 3.10158 | 10.3179 | 2.03847 | 0.0217984 | 30 | 10622.2ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 1041.75 | 7.86222e+06 | 0.0475242 | 0.0536513 | 5.58446e+08 | 3.50082 | 10.8718 | 2.1158 | 0.025521 | 40 | 5629.81ms | 8588350 |
| Glaze | 4(Loss) | true | 1008.91 | 8.11814e+06 | 0.12742 | 0.0206737 | 3.21002e+09 | 3.61577 | 13.5356 | 2.65236 | 0.0274985 | 30 | 5779.93ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1952.49 | 4.1949e+06 | 0.123241 | 0.0813755 | 8.01819e+08 | 1.8658 | 6.6536 | 1.28111 | 0.0117585 | 30 | 9379.62ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 1734.1 | 4.7232e+06 | 0.0557532 | 0.0301467 | 5.54757e+08 | 2.10206 | 7.52498 | 1.38103 | 0.0145357 | 80 | 10122.8ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 1523.36 | 5.37661e+06 | 0.0923186 | 0.113145 | 9.85495e+08 | 2.39419 | 7.95456 | 1.43034 | 0.0160226 | 40 | 5197.31ms | 8588350 |
| Glaze | 4(Loss) | true | 1418.8 | 5.77285e+06 | 0.146012 | 0.0513844 | 2.13148e+09 | 2.57132 | 10.6161 | 1.96526 | 0.0187351 | 30 | 5491.02ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8058.61 | 1.01639e+06 | 0.0911729 | 0.0311373 | 6.86979e+07 | 0.45289 | 0.904602 | 0.140081 | 0.00625675 | 80 | 7089.45ms | 8588566 |
| Glaze | 2(Loss) | true | 2750.02 | 2.97841e+06 | 0.102254 | 0.287684 | 1.48407e+09 | 1.32653 | 2.51305 | 0.365731 | 0.0122285 | 160 | 9585.6ms | 8588562 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8072.18 | 1.01468e+06 | 0.0726641 | 0.0202019 | 8.698e+07 | 0.452159 | 0.904532 | 0.140066 | 0.00624722 | 160 | 7075.09ms | 8588566 |
| Glaze | 2(Loss) | true | 3895.13 | 2.1028e+06 | 0.184196 | 0.467218 | 2.40037e+09 | 0.936233 | 2.51184 | 0.365457 | 0.0122136 | 160 | 6862.95ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1445.27 | 6.84794e+06 | 0.0782873 | 0.0253293 | 2.29928e+09 | 2.52179 | 8.65334 | 1.73668 | 0.0158754 | 80 | 10474.3ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 1337.9 | 7.39753e+06 | 0.116186 | 0.214513 | 2.95488e+09 | 2.72555 | 9.07332 | 1.76487 | 0.0169847 | 40 | 5288.87ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 1248.11 | 7.9297e+06 | 0.0614638 | 0.221257 | 7.12644e+08 | 2.92143 | 9.13623 | 1.76217 | 0.02018 | 30 | 5642.9ms | 10377903 |
| Glaze | 4(Loss) | true | 1092.56 | 9.0587e+06 | 0.0996585 | 0.0247584 | 3.26002e+09 | 3.33874 | 12.602 | 2.48845 | 0.0242673 | 40 | 6448.69ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2147.73 | 4.60818e+06 | 0.0584603 | 0.0174847 | 5.80591e+08 | 1.69817 | 6.34206 | 1.19258 | 0.00991185 | 80 | 9991.63ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 1918.23 | 5.15952e+06 | 0.197886 | 0.340674 | 3.12732e+09 | 1.90162 | 6.76244 | 1.22091 | 0.0110334 | 30 | 5011.71ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 1814.4 | 5.45477e+06 | 0.0768777 | 0.418272 | 7.0342e+08 | 2.00663 | 6.72105 | 1.19462 | 0.0123223 | 40 | 5279.21ms | 10377903 |
| Glaze | 4(Loss) | true | 1481.23 | 6.6817e+06 | 0.0970431 | 0.090672 | 1.68175e+09 | 2.46224 | 10.1854 | 1.91992 | 0.0169043 | 40 | 6106.82ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3220.77 | 3.28036e+06 | 0.608754 | 0.0150628 | 1.5951e+10 | 1.13129 | 2.75482 | 0.346267 | 0.0155543 | 40 | 5052.37ms | 11078530 |
| Glaze | 2(Loss) | true | 2793.89 | 3.78158e+06 | 0.22149 | 0.0213929 | 2.80616e+09 | 1.30489 | 2.8695 | 0.444073 | 0.0096531 | 40 | 5865.75ms | 11078526 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6898.76 | 1.53148e+06 | 0.251229 | 0.063501 | 2.36855e+09 | 0.527919 | 1.06015 | 0.174776 | 0.00643864 | 160 | 5066.88ms | 11078530 |
| Glaze | 2(Loss) | true | 3827.85 | 2.76011e+06 | 0.166404 | 0.379778 | 3.37523e+09 | 0.952772 | 2.86854 | 0.443861 | 0.00963545 | 160 | 8876.6ms | 11078526 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5148.84 | 1.59074e+06 | 0.197123 | 0.0495339 | 2.94981e+08 | 0.709352 | 1.73677 | 0.369282 | 0.00527948 | 30 | 5249.63ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 5023.14 | 1.63055e+06 | 0.0924717 | 0.0893916 | 1.81877e+08 | 0.726448 | 2.17099 | 0.340431 | 0.00493408 | 80 | 5403.67ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 4345.94 | 1.88463e+06 | 0.0650215 | 0.0629917 | 1.20131e+08 | 0.839378 | 2.36323 | 0.38134 | 0.00660771 | 80 | 6161.53ms | 8588350 |
| Glaze | 4(Loss) | true | 3008.01 | 2.7229e+06 | 0.208305 | 0.159879 | 1.28683e+09 | 1.21371 | 4.34742 | 0.734923 | 0.00706633 | 40 | 8774.65ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5744.92 | 1.42569e+06 | 0.102269 | 0.0847062 | 1.70072e+08 | 0.635877 | 1.48862 | 0.314672 | 0.00509952 | 80 | 5211.71ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 5603.27 | 1.46173e+06 | 0.0692628 | 0.155647 | 1.64005e+08 | 0.651002 | 1.92282 | 0.285799 | 0.0047125 | 160 | 5302.93ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 5003.72 | 1.63688e+06 | 0.157504 | 0.0298304 | 1.99406e+08 | 0.729886 | 2.10143 | 0.323798 | 0.00600117 | 30 | 5787.11ms | 8588350 |
| Glaze | 4(Loss) | true | 3240.08 | 2.52787e+06 | 0.113608 | 0.0110093 | 1.31962e+09 | 1.12711 | 4.09207 | 0.679327 | 0.00682764 | 160 | 8538.2ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5529.05 | 1.79002e+06 | 0.116599 | 0.0274953 | 1.74248e+08 | 0.659758 | 1.98605 | 0.289326 | 0.00314175 | 40 | 5905.6ms | 10377903 |
| Jsonifier | 2(Loss) | true | 5407.86 | 1.83014e+06 | 0.0855319 | 0.147349 | 3.92053e+08 | 0.673213 | 1.8568 | 0.362336 | 0.00450184 | 160 | 5988.39ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 5115.85 | 1.9346e+06 | 0.0596087 | 0.0624705 | 1.06388e+08 | 0.712652 | 2.09464 | 0.326775 | 0.0045553 | 80 | 6323.34ms | 10377903 |
| Glaze | 4(Loss) | true | 3296.52 | 3.00229e+06 | 0.085067 | 0.0576512 | 1.04363e+09 | 1.10703 | 4.34295 | 0.764116 | 0.00622973 | 160 | 9657.5ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6124.7 | 1.61594e+06 | 0.138991 | 0.0902956 | 2.01781e+08 | 0.595488 | 1.78064 | 0.244126 | 0.00296652 | 40 | 5817.07ms | 10377903 |
| Jsonifier | 2(Loss) | true | 5968.21 | 1.65831e+06 | 0.1158 | 0.220651 | 5.90017e+08 | 0.61178 | 1.65129 | 0.317106 | 0.00433829 | 160 | 5895.11ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 5832.04 | 1.69703e+06 | 0.110383 | 0.0144745 | 2.80721e+08 | 0.624904 | 1.8776 | 0.27908 | 0.00407646 | 80 | 5978.11ms | 10377903 |
| Glaze | 4(Loss) | true | 3503.97 | 2.82455e+06 | 0.22139 | 0.0409078 | 1.1731e+09 | 1.04057 | 4.13144 | 0.718156 | 0.00608523 | 30 | 9469.23ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1638.74 | 271719 | 0.0926453 | 0.0861781 | 8.1114e+07 | 2.237 | 6.93172 | 1.36224 | 0.00940304 | 1280 | 9336.14ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 1493.03 | 298238 | 0.182211 | 0.316748 | 9.44978e+07 | 2.45126 | 7.51773 | 1.44307 | 0.010488 | 320 | 5045.26ms | 466906 |
| Glaze | 3(Loss) | true | 1379.53 | 322774 | 0.125396 | 0.0336578 | 1.04844e+08 | 2.6441 | 9.92975 | 1.80844 | 0.0120301 | 640 | 5329.33ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 1310.75 | 339712 | 0.192005 | 0.0222932 | 1.36144e+08 | 2.79226 | 8.76859 | 1.5551 | 0.010022 | 320 | 5547.73ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2246.74 | 198188 | 0.103942 | 0.219389 | 5.43186e+07 | 1.63383 | 5.44152 | 1.01492 | 0.00701497 | 1280 | 8334.81ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 2050.2 | 217186 | 0.125713 | 0.0421953 | 4.77096e+07 | 1.78827 | 6.02819 | 1.09616 | 0.00782316 | 640 | 8975.57ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 1811.99 | 245738 | 0.0947199 | 0.0118509 | 6.93487e+07 | 2.0236 | 7.24259 | 1.19787 | 0.00665679 | 1280 | 9744.33ms | 466906 |
| Glaze | 4(Loss) | true | 1790.18 | 248733 | 0.0828474 | 0.0669466 | 5.43546e+07 | 2.03835 | 8.43583 | 1.45955 | 0.00951904 | 1280 | 9644.66ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14677.2 | 30925.9 | 0.290254 | 0.00473387 | 5.15683e+06 | 0.250808 | 0.962954 | 0.134095 | 0.000296598 | 640 | 6061.14ms | 475954 |
| Glaze | 2(Loss) | true | 3749.88 | 121045 | 0.655894 | 0.134659 | 2.01704e+08 | 0.977161 | 2.32959 | 0.337663 | 0.000378956 | 320 | 5433.36ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14929.9 | 30402.4 | 0.289824 | 0.342138 | 4.96895e+06 | 0.247173 | 0.961702 | 0.133801 | 0.000284862 | 640 | 6025.21ms | 475954 |
| Glaze | 2(Loss) | true | 5079.62 | 89358.2 | 0.230217 | 0.255961 | 1.08339e+08 | 0.723162 | 2.31356 | 0.334375 | 0.000352114 | 2560 | 9038.93ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1995.78 | 301766 | 0.144785 | 0.0938023 | 1.22172e+08 | 1.83372 | 5.67008 | 1.09494 | 0.00731574 | 640 | 5025.38ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 1834.94 | 328217 | 0.137943 | 0.246494 | 1.3119e+08 | 1.99257 | 5.95239 | 1.10711 | 0.0078634 | 640 | 5404.05ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 1673.82 | 359811 | 0.189753 | 0.0243402 | 1.49169e+08 | 2.16545 | 6.69681 | 1.16781 | 0.0075747 | 320 | 5828.99ms | 631514 |
| Glaze | 4(Loss) | true | 1547.98 | 389062 | 0.138659 | 0.140663 | 9.31292e+07 | 2.3645 | 8.95046 | 1.68019 | 0.00992581 | 320 | 6194.41ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2723.07 | 221169 | 0.0969095 | 0.0389365 | 5.8802e+07 | 1.34762 | 4.56804 | 0.838166 | 0.00540578 | 1280 | 9085.48ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 2480.65 | 242783 | 0.201827 | 0.0425844 | 7.68323e+07 | 1.47772 | 4.8507 | 0.85046 | 0.00595726 | 320 | 9745.63ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 2298.96 | 261970 | 0.198159 | 0.196638 | 8.62347e+07 | 1.58549 | 5.57064 | 0.903859 | 0.00522336 | 320 | 5121.24ms | 631514 |
| Glaze | 4(Loss) | true | 1939.97 | 310447 | 0.135975 | 0.259639 | 5.70222e+07 | 1.89377 | 7.84973 | 1.42352 | 0.00808285 | 320 | 5688.43ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7375.27 | 92631.1 | 0.119022 | 0.108385 | 3.11175e+07 | 0.494985 | 2.0876 | 0.268414 | 0.000385539 | 2560 | 9331.37ms | 716365 |
| Glaze | 2(Loss) | true | 2997.96 | 227881 | 0.179536 | 0.262272 | 2.14255e+08 | 1.21081 | 2.77938 | 0.445716 | 0.000718604 | 1280 | 8320.05ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7418.78 | 92087.8 | 0.137035 | 0.145721 | 4.07666e+07 | 0.493901 | 2.08677 | 0.268221 | 0.000381153 | 2560 | 9272.32ms | 716365 |
| Glaze | 2(Loss) | true | 4115.81 | 165989 | 0.28909 | 0.281183 | 1.47369e+08 | 0.894342 | 2.76798 | 0.443133 | 0.000665087 | 640 | 6542.21ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9325 | 47750.8 | 0.151232 | 0.000616813 | 1.33502e+07 | 0.393184 | 1.27768 | 0.260973 | 0.000738585 | 2560 | 6879.74ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 8527.01 | 52219.5 | 0.207185 | 0.0589357 | 7.4914e+06 | 0.429096 | 1.67221 | 0.182015 | 0.000606319 | 640 | 7106.87ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 6945.34 | 64111.5 | 0.0815748 | 0.146599 | 7.00204e+06 | 0.527284 | 2.18646 | 0.345824 | 0.00106952 | 2560 | 7733.22ms | 466906 |
| Glaze | 4(Loss) | true | 2600.08 | 171255 | 0.14202 | 0.0263018 | 1.89293e+07 | 1.40652 | 5.49011 | 0.982459 | 0.00216294 | 320 | 6577.31ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9622.47 | 46274.6 | 0.252308 | 0.303777 | 4.36213e+06 | 0.381095 | 1.24366 | 0.25289 | 0.000742273 | 320 | 6845.54ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 8744.71 | 50919.5 | 0.203375 | 0.0162446 | 6.86345e+06 | 0.41898 | 1.63818 | 0.173932 | 0.00058475 | 640 | 7069.8ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 7109.24 | 62633.4 | 0.12097 | 0.213445 | 7.34816e+06 | 0.515072 | 2.1498 | 0.337471 | 0.00104195 | 1280 | 7674.87ms | 466906 |
| Glaze | 4(Loss) | true | 2627.98 | 169437 | 0.108862 | 0.00267331 | 2.17743e+07 | 1.39079 | 5.44329 | 0.971697 | 0.00211753 | 640 | 6617.71ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10258.5 | 58708.2 | 0.0923897 | 0.278289 | 7.53155e+06 | 0.356358 | 1.21621 | 0.227192 | 0.00070984 | 2560 | 7466.14ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 9210.68 | 65387 | 0.151729 | 0.361549 | 6.29938e+06 | 0.39759 | 1.46419 | 0.143812 | 0.000460703 | 640 | 7821.37ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 8154.58 | 73855.3 | 0.324937 | 0.0975957 | 4.60736e+06 | 0.453288 | 1.82873 | 0.273008 | 0.000978244 | 80 | 8264.67ms | 631514 |
| Glaze | 4(Loss) | true | 3209.65 | 187640 | 0.105809 | 0.306402 | 2.52275e+07 | 1.14598 | 5.11696 | 0.938461 | 0.00152902 | 640 | 7014.26ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10548.8 | 57092.7 | 0.156887 | 0.00425313 | 5.13467e+06 | 0.347097 | 1.19104 | 0.221216 | 0.000694744 | 640 | 7443.91ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 9402.88 | 64050.4 | 0.124587 | 0.0375626 | 8.1508e+06 | 0.388983 | 1.43904 | 0.137836 | 0.000435442 | 1280 | 7782.2ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 8264.52 | 72872.8 | 0.102291 | 0.00598289 | 7.11235e+06 | 0.443466 | 1.80163 | 0.266832 | 0.000965782 | 1280 | 8238.82ms | 631514 |
| Glaze | 4(Loss) | true | 3231.27 | 186384 | 0.0843294 | 0.0523857 | 3.16218e+07 | 1.1302 | 5.08254 | 0.93057 | 0.00148146 | 1280 | 7032.07ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 912.732 | 556866 | 0.0958521 | 0.136471 | 1.82341e+08 | 4.00298 | 11.1522 | 2.29035 | 0.0363433 | 640 | 8327.75ms | 532959 |
| Jsonifier (two-stage) | 2(Loss) | true | 770.031 | 660064 | 0.169595 | 0.365068 | 8.02003e+08 | 4.74964 | 13.2779 | 2.62763 | 0.0423053 | 640 | 9630.4ms | 532959 |
| Glaze | 3(Loss) | true | 713.496 | 712364 | 0.299177 | 0.140323 | 1.81686e+08 | 5.12197 | 15.7507 | 3.04341 | 0.0522516 | 40 | 5164.25ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 680.278 | 747149 | 0.141699 | 0.049848 | 3.58672e+08 | 5.37291 | 13.943 | 2.77705 | 0.0433981 | 320 | 5317.64ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1401.94 | 362548 | 0.128216 | 0.079888 | 1.38292e+08 | 2.61658 | 8.14161 | 1.58257 | 0.0242397 | 640 | 8094.28ms | 532959 |
| Jsonifier (two-stage) | 2(Loss) | true | 1129.35 | 450055 | 0.192501 | 0.00681629 | 1.20093e+08 | 3.23183 | 10.2675 | 1.91991 | 0.0297395 | 160 | 9410.93ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 1032.27 | 492379 | 0.112262 | 0.334535 | 1.95545e+08 | 3.54347 | 10.7797 | 2.02734 | 0.0244535 | 640 | 9706.6ms | 532959 |
| Glaze | 4(Loss) | true | 971.536 | 523160 | 0.11995 | 0.666937 | 1.26014e+08 | 3.76813 | 12.7383 | 2.33701 | 0.0392184 | 320 | 5011.01ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8718.46 | 61884.7 | 0.17749 | 0.116116 | 1.54427e+07 | 0.422068 | 1.26398 | 0.198311 | 0.000130387 | 1280 | 7928.69ms | 565748 |
| Glaze | 2(Loss) | true | 1968.36 | 274106 | 0.164414 | 0.346743 | 1.29985e+08 | 1.85773 | 3.77087 | 0.587767 | 0.0172157 | 640 | 9604.21ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8792.65 | 61362.5 | 0.166006 | 0.0620311 | 2.65639e+07 | 0.417718 | 1.26291 | 0.198067 | 0.00012142 | 2560 | 7916.17ms | 565748 |
| Glaze | 2(Loss) | true | 2606.01 | 207037 | 0.16875 | 0.393847 | 1.5624e+08 | 1.40682 | 3.7554 | 0.58417 | 0.016776 | 1280 | 7696.44ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1060.2 | 633972 | 0.136544 | 0.143692 | 2.39791e+08 | 3.42056 | 9.64676 | 1.92641 | 0.0275541 | 320 | 9286.29ms | 704785 |
| Jsonifier (two-stage) | 2(Loss) | true | 939.142 | 715691 | 0.148078 | 0.0157096 | 1.79702e+08 | 3.89525 | 10.6681 | 2.06674 | 0.0318789 | 160 | 5180.54ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 873.366 | 769592 | 0.108046 | 0.320029 | 2.21254e+08 | 4.16895 | 10.7477 | 2.11741 | 0.0326439 | 320 | 5500.85ms | 704785 |
| Glaze | 4(Loss) | true | 825.272 | 814441 | 0.227088 | 0.139787 | 1.36825e+08 | 4.4347 | 13.7931 | 2.67395 | 0.0411355 | 40 | 5802.22ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1565.96 | 429216 | 0.114291 | 0.270226 | 1.54013e+08 | 2.32868 | 7.37172 | 1.3917 | 0.0182934 | 640 | 9031.45ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1326.21 | 506807 | 0.201816 | 0.192263 | 1.67385e+08 | 2.74917 | 8.39356 | 1.53211 | 0.0226415 | 160 | 5036.72ms | 704785 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1320.43 | 509029 | 0.19151 | 0.150637 | 1.5205e+08 | 2.77032 | 8.35665 | 1.55082 | 0.0185787 | 160 | 10019.5ms | 704785 |
| Glaze | 4(Loss) | true | 1080.29 | 622182 | 0.193675 | 0.0263718 | 1.16164e+08 | 3.38734 | 11.5178 | 2.14019 | 0.0312754 | 80 | 5659.88ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3120.16 | 252052 | 0.0901641 | 0.282077 | 6.61087e+07 | 1.16837 | 3.31966 | 0.451635 | 0.0170729 | 1280 | 8993.53ms | 824646 |
| Glaze | 2(Loss) | true | 987.707 | 796232 | 0.15486 | 0.0166382 | 2.43263e+08 | 2.17961 | 3.91768 | 0.64318 | 0.0137379 | 160 | 5717.5ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3145.51 | 250021 | 0.321902 | 0.391266 | 5.18191e+07 | 1.16557 | 3.31925 | 0.451548 | 0.017119 | 80 | 9020.51ms | 824646 |
| Glaze | 2(Loss) | true | 2916.3 | 269671 | 0.187919 | 0.0787746 | 8.21789e+07 | 1.25543 | 3.90839 | 0.640704 | 0.0130911 | 320 | 9357.64ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3592.46 | 141482 | 0.119093 | 0.136939 | 1.81702e+07 | 1.02435 | 3.49352 | 0.624185 | 0.00662296 | 640 | 5888.49ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 2957.34 | 171867 | 0.122465 | 0.15328 | 2.83521e+07 | 1.23506 | 3.65029 | 0.653227 | 0.0103969 | 640 | 6617.08ms | 532959 |
| Jsonifier | 3(Loss) | true | 2748.59 | 184920 | 0.0689869 | 0.0900645 | 2.08311e+07 | 1.33742 | 3.28541 | 0.675162 | 0.00952713 | 1280 | 6952.18ms | 532959 |
| Glaze | 4(Loss) | true | 2055.54 | 247268 | 0.167473 | 0.0539015 | 5.48751e+07 | 1.78569 | 6.16301 | 1.11327 | 0.0114492 | 320 | 8545.71ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4263.05 | 119227 | 0.172175 | 0.123319 | 2.6969e+07 | 0.862043 | 3.0443 | 0.5198 | 0.00589067 | 640 | 5765.25ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 3779.8 | 134470 | 0.11162 | 0.0554614 | 1.44182e+07 | 0.971709 | 3.17958 | 0.543834 | 0.00680645 | 640 | 6121.56ms | 532959 |
| Jsonifier | 3(Loss) | true | 3326.09 | 152813 | 0.145941 | 0.115798 | 1.59157e+07 | 1.1024 | 2.83466 | 0.570509 | 0.00616219 | 320 | 6590.59ms | 532959 |
| Glaze | 4(Loss) | true | 2312.35 | 219807 | 0.114976 | 0.419233 | 8.17538e+07 | 1.5905 | 5.71414 | 1.00905 | 0.00912694 | 1280 | 8315.45ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3856.29 | 174296 | 0.158494 | 0.0476787 | 2.44204e+07 | 0.953874 | 2.93555 | 0.497512 | 0.00640636 | 320 | 6712.3ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 3759.39 | 178788 | 0.179313 | 0.184255 | 6.57782e+07 | 0.974316 | 2.96194 | 0.510734 | 0.00713879 | 640 | 6869.48ms | 704785 |
| Jsonifier | 3(Loss) | true | 3321.44 | 202363 | 0.0735962 | 0.0781232 | 2.8391e+07 | 1.10878 | 3.03997 | 0.613623 | 0.00737764 | 1280 | 7396.1ms | 704785 |
| Glaze | 4(Loss) | true | 2498.6 | 269005 | 0.082778 | 0.0562969 | 6.34689e+07 | 1.46728 | 5.83016 | 1.07951 | 0.00969995 | 1280 | 9090.15ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4688.34 | 143363 | 0.163657 | 0.224437 | 1.76154e+07 | 0.783689 | 2.59528 | 0.418511 | 0.00454327 | 320 | 6413.63ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 4500.16 | 149358 | 0.38855 | 0.109382 | 2.69427e+07 | 0.81177 | 2.60711 | 0.428224 | 0.00559626 | 80 | 6533.51ms | 704785 |
| Jsonifier | 3(Loss) | true | 3895.74 | 172531 | 0.0682069 | 0.0547027 | 1.77255e+07 | 0.944785 | 2.69972 | 0.534621 | 0.00551089 | 1280 | 7113.48ms | 704785 |
| Glaze | 4(Loss) | true | 2816.27 | 238661 | 0.0708554 | 0.035836 | 3.66032e+07 | 1.30573 | 5.4906 | 1.00066 | 0.00802576 | 1280 | 8790.77ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1801.36 | 1393.43 | 0.454465 | 0.026307 | 1203.08 | 2.24805 | 6.26748 | 1.24202 | 0.00554711 | 30 | 8743.08ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1448.59 | 1732.77 | 0.619247 | 0.923603 | 147374 | 2.72018 | 8.03913 | 1.52888 | 0.00463496 | 1280 | 8758.84ms | 2632 |
| Glaze | 3(Loss) | true | 1287.85 | 1949.04 | 0.347183 | 0.0843455 | 58609.4 | 3.05572 | 11.3617 | 2.14742 | 0.00499026 | 1280 | 8763.36ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1184.6 | 2118.91 | 0.409685 | 0.530674 | 192915 | 3.29302 | 9.23329 | 1.80889 | 0.00883685 | 2560 | 8794.94ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2186.58 | 1147.94 | 0.385392 | 0.0608157 | 95709.6 | 1.88 | 5.32638 | 0.995823 | 0.00442105 | 4890 | 8766.88ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 1744.75 | 1438.64 | 0.678477 | 0.154082 | 121951 | 2.30519 | 7.09499 | 1.28268 | 0.00344468 | 1280 | 8764.81ms | 2632 |
| Glaze | 3(Loss) | true | 1689.93 | 1485.31 | 0.149251 | 0.04336 | 786.302 | 2.38279 | 9.48784 | 1.70137 | 0.00407485 | 160 | 8752.9ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1376.17 | 1823.96 | 0.376403 | 0.149323 | 120663 | 2.8652 | 7.54827 | 1.40578 | 0.00868547 | 2560 | 8787.97ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5110.83 | 491.128 | 0.25525 | 0.296267 | 502.889 | 0.916246 | 1.82067 | 0.300912 | 0.00379939 | 320 | 8654.34ms | 2632 |
| Glaze | 2(Loss) | true | 2101.69 | 1194.31 | 0.352262 | 0.535982 | 86551.9 | 1.93306 | 4.61589 | 0.726066 | 0.00419223 | 4890 | 8739.99ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7571.29 | 331.525 | 0.233144 | 0.0728424 | 23.8968 | 0.6858 | 1.62462 | 0.255319 | 0.0018997 | 40 | 8644.3ms | 2632 |
| Glaze | 2(Loss) | true | 2538.73 | 988.712 | 0.557634 | 0.0520176 | 148644 | 1.62868 | 4.25988 | 0.647417 | 0.00192052 | 4890 | 8686.55ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1875.84 | 1713.3 | 0.329807 | 0.464255 | 156134 | 2.10184 | 6.29585 | 1.22344 | 0.00502345 | 4890 | 8818.52ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 1751.56 | 1834.86 | 0.333868 | 0.192864 | 183513 | 2.24965 | 6.96855 | 1.28961 | 0.00357066 | 4890 | 8777.23ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 1467.05 | 2190.71 | 0.250271 | 0.150219 | 19238.5 | 2.66418 | 7.39497 | 1.4279 | 0.00690282 | 640 | 8854.11ms | 3370 |
| Glaze | 4(Loss) | true | 1391.91 | 2308.97 | 0.523843 | 0.0379101 | 187261 | 2.77997 | 10.735 | 2.07122 | 0.00441951 | 1280 | 8809.23ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2303.98 | 1394.92 | 0.376239 | 0.380796 | 1101.76 | 1.75174 | 5.55786 | 1.03116 | 0.00373887 | 40 | 8795.16ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 2085.89 | 1540.78 | 0.276038 | 0.0459937 | 723.563 | 1.9328 | 6.23116 | 1.09733 | 0.00295252 | 40 | 8814.9ms | 3370 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1758.53 | 1827.6 | 0.427021 | 0.437633 | 2436.25 | 2.24019 | 6.03917 | 1.10504 | 0.00718843 | 40 | 8810.09ms | 3370 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1756.99 | 1829.2 | 0.126188 | 0.0273269 | 852.463 | 2.25687 | 9.26855 | 1.72285 | 0.00380193 | 160 | 8782.2ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5504.51 | 631.162 | 0.264471 | 0.77006 | 7133.07 | 0.810089 | 1.79606 | 0.307167 | 0.00274831 | 2560 | 8692.13ms | 3643 |
| Glaze | 2(Loss) | true | 2245.01 | 1564.1 | 0.488849 | 0.54011 | 37416.2 | 1.78809 | 4.51168 | 0.746062 | 0.00326928 | 640 | 8768.42ms | 3682 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7859.71 | 442.031 | 0.24604 | 0.464502 | 189.251 | 0.611764 | 1.63272 | 0.266264 | 0.00137593 | 160 | 8681.21ms | 3643 |
| Glaze | 2(Loss) | true | 2542.16 | 1381.28 | 0.470557 | 0.325029 | 3379.67 | 1.60377 | 4.14747 | 0.665942 | 0.00177892 | 80 | 8708.13ms | 3682 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2826.29 | 888.116 | 0.657674 | 0.294941 | 87337.7 | 1.49399 | 4.04027 | 0.824848 | 0.00380399 | 2560 | 8709.34ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2128.14 | 1179.47 | 0.542956 | 0.159848 | 200544 | 1.90005 | 4.99811 | 0.937313 | 0.0042352 | 4890 | 8774.46ms | 2632 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1728.82 | 1451.9 | 0.244742 | 1.26103 | 61744.9 | 2.32112 | 7.9886 | 1.50836 | 0.00557493 | 4890 | 8769.88ms | 2632 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1727.43 | 1453.07 | 0.336461 | 0.367326 | 30595.1 | 2.33202 | 6.1155 | 1.18579 | 0.0078781 | 1280 | 8754.81ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3177.06 | 790.06 | 0.610777 | 0.186248 | 29805.4 | 1.34115 | 3.74734 | 0.74962 | 0.00266284 | 1280 | 8740.43ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2414.05 | 1039.78 | 0.416667 | 0.765092 | 91783.8 | 1.7135 | 4.70442 | 0.862084 | 0.0032587 | 4890 | 8748.31ms | 2632 |
| simdjson (ondemand) | 3(Loss) | true | 2268.8 | 1106.34 | 0.521302 | 0.0932994 | 5322.05 | 1.83052 | 4.92743 | 0.894377 | 0.0050057 | 160 | 8721.79ms | 2632 |
| Glaze | 4(Loss) | true | 2198.59 | 1141.67 | 0.342158 | 0.138146 | 610.379 | 1.88511 | 6.92059 | 1.2462 | 0.00390388 | 40 | 8764.98ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2652.58 | 1211.61 | 0.367612 | 0.287364 | 97008.7 | 1.53511 | 4.46232 | 0.870031 | 0.00377134 | 4890 | 8717.44ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 2515.43 | 1277.67 | 0.47917 | 0.480332 | 1124.44 | 1.60205 | 4.42047 | 0.80089 | 0.00356083 | 30 | 8766.87ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 2198.22 | 1462.04 | 0.323192 | 0.20477 | 109181 | 1.82198 | 4.86855 | 0.920772 | 0.00647564 | 4890 | 8732.16ms | 3370 |
| Glaze | 4(Loss) | true | 1844.59 | 1742.33 | 0.260879 | 0.515365 | 619.816 | 2.15474 | 8.06973 | 1.55668 | 0.00529179 | 30 | 8742.94ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3074.9 | 1045.2 | 0.31785 | 0.708195 | 882.947 | 1.35069 | 4.22938 | 0.811276 | 0.00272997 | 80 | 8759.51ms | 3370 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2718.57 | 1182.19 | 0.380849 | 0.304396 | 99127.3 | 1.50394 | 4.1911 | 0.742137 | 0.00260114 | 4890 | 8737.19ms | 3370 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 2703.42 | 1188.82 | 0.374579 | 0.446185 | 96968 | 1.50885 | 4.03205 | 0.71365 | 0.00440747 | 4890 | 8721.6ms | 3370 |
| Glaze | 4(Loss) | true | 2191.07 | 1466.81 | 0.180048 | 0.640971 | 557.977 | 1.83597 | 7.23323 | 1.35193 | 0.00373145 | 80 | 8785.41ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 729.973 | 6470.86 | 0.309347 | 0.0236703 | 512890 | 5.11511 | 24.9925 | 4.5637 | 0.00847088 | 1280 | 9245.09ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 705.288 | 6697.33 | 0.152708 | 0.521799 | 511487 | 5.32388 | 25.9889 | 5.05189 | 0.00815143 | 4890 | 9247.93ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 554.346 | 8520.94 | 0.217555 | 0.0520405 | 879739 | 6.67753 | 28.2409 | 5.21664 | 0.0104735 | 2560 | 9409.78ms | 4953 |
| Glaze | 4(Loss) | true | 547.511 | 8627.31 | 0.18942 | 0.238316 | 683661 | 6.77938 | 31.1201 | 5.80174 | 0.0142959 | 2560 | 9476.15ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 915.971 | 5156.87 | 0.261893 | 0.124897 | 466940 | 4.09779 | 20.8147 | 3.58672 | 0.00577822 | 2560 | 9268.32ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 881.336 | 5359.53 | 0.148213 | 0.223216 | 308558 | 4.29293 | 21.8231 | 4.07793 | 0.00499551 | 4890 | 9270.07ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 673.042 | 7018.21 | 0.16179 | 0.0898445 | 630474 | 5.54383 | 24.3903 | 4.33899 | 0.0108019 | 4890 | 9414.45ms | 4953 |
| Glaze | 4(Loss) | true | 636.628 | 7419.64 | 0.217505 | 0.134041 | 666718 | 5.83783 | 27.0222 | 4.83788 | 0.0120927 | 2560 | 9512.55ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1176.75 | 3752.28 | 0.159442 | 0.0411393 | 175027 | 3.23582 | 9.37279 | 0.775595 | 0.0022123 | 4890 | 8948.92ms | 4630 |
| Glaze | 2(Loss) | true | 686.644 | 6430.57 | 0.180187 | 0.0336819 | 4027.77 | 5.50857 | 9.83132 | 0.693089 | 0.00239021 | 30 | 9249.81ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1243.07 | 3552.1 | 0.157386 | 0.0422107 | 2500.29 | 3.07835 | 9.26199 | 0.749892 | 0.00107991 | 80 | 8915.35ms | 4630 |
| Glaze | 2(Loss) | true | 709.486 | 6223.53 | 0.211815 | 0.104527 | 444864 | 5.28609 | 9.23607 | 0.568036 | 0.00123161 | 2560 | 9202.34ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1574.48 | 7209.14 | 0.116449 | 0.190921 | 5638.04 | 2.40188 | 11.8746 | 2.12771 | 0.00380503 | 80 | 9310.01ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 1543.18 | 7355.36 | 0.14309 | 0.0551349 | 541670 | 2.42931 | 11.3336 | 2.06142 | 0.00336789 | 4890 | 9293.59ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 1335.92 | 8496.48 | 0.138621 | 0.0255639 | 678338 | 2.79867 | 12.2078 | 2.20257 | 0.00372993 | 4890 | 9442.54ms | 11902 |
| Glaze | 4(Loss) | true | 1092.82 | 10386.5 | 0.271856 | 0.015728 | 23918.9 | 3.43796 | 15.7788 | 2.94261 | 0.00678317 | 30 | 9637.33ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1913.34 | 5932.38 | 0.215705 | 0.0299295 | 6549.93 | 1.98374 | 10.1731 | 1.72996 | 0.00254369 | 40 | 9316.48ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 1885.88 | 6018.75 | 0.3054 | 0.0307019 | 432474 | 1.99953 | 9.62015 | 1.6609 | 0.00230286 | 1280 | 9324.02ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 1531.11 | 7413.36 | 0.225067 | 0.0740027 | 712678 | 2.44239 | 10.6924 | 1.85683 | 0.00415283 | 2560 | 9474.58ms | 11902 |
| Glaze | 4(Loss) | true | 1239.29 | 9158.98 | 0.131292 | 0.188558 | 707098 | 3.01533 | 14.0823 | 2.54462 | 0.00625351 | 4890 | 9612.29ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3545.1 | 3980.04 | 0.179019 | 0.0616986 | 248244 | 1.07261 | 3.39872 | 0.378169 | 0.00100081 | 4890 | 8913.28ms | 14795 |
| Glaze | 2(Loss) | true | 2138.36 | 6598.34 | 0.234179 | 0.213506 | 611229 | 1.75567 | 4.52261 | 0.537479 | 0.00177406 | 2560 | 9268.98ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3652.82 | 3862.66 | 0.210175 | 0.090584 | 322288 | 1.04074 | 3.37661 | 0.372829 | 0.000630208 | 4890 | 8917.48ms | 14795 |
| Glaze | 2(Loss) | true | 2577.71 | 5473.7 | 0.239509 | 0.189113 | 840454 | 1.46193 | 4.27138 | 0.486651 | 0.00143554 | 4890 | 9164.01ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11257.3 | 419.6 | 0.280058 | 0.00297912 | 220.946 | 0.431461 | 0.773673 | 0.096911 | 0.00201898 | 160 | 8588.62ms | 4953 |
| Glaze | 2(Loss) | true | 7958.8 | 593.5 | 0.294568 | 0.383379 | 122.256 | 0.565864 | 1.38139 | 0.175853 | 0.00222088 | 40 | 8586.96ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 5968.64 | 791.395 | 0.388807 | 0.105245 | 24237.9 | 0.721691 | 1.78013 | 0.165556 | 0.00242356 | 2560 | 8683.88ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 4789.38 | 986.254 | 0.401244 | 0.0365185 | 76578 | 0.873372 | 2.47608 | 0.424591 | 0.00305085 | 4890 | 8638.35ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14265.2 | 331.125 | 0.455599 | 0.0829813 | 91.0353 | 0.363169 | 0.739956 | 0.0892388 | 0.00121139 | 40 | 8617.2ms | 4953 |
| Glaze | 2(Loss) | true | 9578.08 | 493.163 | 0.255509 | 0.334719 | 508.093 | 0.491265 | 1.34747 | 0.168585 | 0.00121454 | 320 | 8635ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 7068.4 | 668.263 | 0.190938 | 0.611638 | 130.247 | 0.629139 | 1.74621 | 0.157884 | 0.00141076 | 80 | 8665.51ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 5397.88 | 875.075 | 0.153563 | 0.0771958 | 288.925 | 0.791896 | 2.44195 | 0.417121 | 0.00205305 | 160 | 8615.76ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15258 | 743.913 | 0.309749 | 0.334935 | 849.539 | 0.286358 | 0.690388 | 0.0790623 | 0.0010975 | 160 | 8670.33ms | 11902 |
| Glaze | 2(Loss) | true | 10964 | 1035.27 | 0.244186 | 0.244106 | 191.72 | 0.380367 | 1.1672 | 0.115947 | 0.00100823 | 30 | 8708.19ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 9601.08 | 1182.22 | 0.656241 | 0.143297 | 2407.61 | 0.432024 | 1.14813 | 0.0890607 | 0.00100823 | 40 | 8723.07ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 8245.04 | 1376.66 | 0.333272 | 0.331348 | 53887.9 | 0.491476 | 1.51588 | 0.217526 | 0.00134494 | 2560 | 8731.65ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17740.2 | 639.825 | 0.284026 | 0.261107 | 264.197 | 0.251896 | 0.675769 | 0.0758696 | 0.000672156 | 80 | 8662.21ms | 11902 |
| Glaze | 2(Loss) | true | 12064 | 940.869 | 0.311266 | 0.248386 | 41940.2 | 0.348879 | 1.153 | 0.112923 | 0.000592947 | 4890 | 8675.38ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 10389.5 | 1092.51 | 0.563626 | 0.77431 | 97066.4 | 0.397891 | 1.13401 | 0.085868 | 0.000546061 | 2560 | 8706.95ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 8998.26 | 1261.42 | 0.217307 | 0.386636 | 300.558 | 0.454966 | 1.50168 | 0.214418 | 0.000924214 | 40 | 8713.84ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1106.66 | 2777.44 | 0.366546 | 0.17925 | 16583.1 | 3.51758 | 11.0434 | 2.14676 | 0.00597851 | 160 | 8877.66ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 975.402 | 3151.21 | 0.184857 | 0.233212 | 165934 | 3.93757 | 12.4657 | 2.43221 | 0.00554571 | 4890 | 8908.28ms | 3223 |
| Glaze | 3(Loss) | true | 828.299 | 3710.85 | 0.238576 | 0.135871 | 200650 | 4.61229 | 15.2988 | 2.93081 | 0.00647216 | 2560 | 8978.16ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 798.969 | 3847.07 | 0.177177 | 0.148602 | 1858.38 | 4.80416 | 14.8272 | 2.72634 | 0.0104716 | 40 | 8921.52ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1361.08 | 2258.28 | 0.327312 | 0.0630615 | 8741.72 | 2.88688 | 9.61247 | 1.76451 | 0.00455515 | 160 | 8849.83ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1153.6 | 2664.44 | 0.208273 | 0.00140741 | 2463.59 | 3.37043 | 11.1132 | 2.06547 | 0.00407617 | 80 | 8922.59ms | 3223 |
| Glaze | 3(Loss) | true | 1019.23 | 3015.71 | 0.165331 | 0.111186 | 121562 | 3.78025 | 13.4406 | 2.46261 | 0.00506755 | 4890 | 8911.76ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 906.07 | 3392.33 | 0.189085 | 0.214729 | 105330 | 4.24023 | 13.2845 | 2.31927 | 0.00890947 | 2560 | 8947.51ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4068.15 | 755.55 | 0.191949 | 0.0960488 | 336.526 | 1.07102 | 2.48154 | 0.328886 | 0.0031027 | 160 | 8663.77ms | 3223 |
| Glaze | 2(Loss) | true | 1878.98 | 1635.83 | 0.227727 | 0.413125 | 67860.1 | 2.1266 | 5.29134 | 0.794912 | 0.00337921 | 4890 | 8697.53ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5131.94 | 598.933 | 0.331029 | 0.0166936 | 117.926 | 0.880629 | 2.31679 | 0.290413 | 0.00155135 | 30 | 8612.18ms | 3223 |
| Glaze | 2(Loss) | true | 2197.34 | 1398.83 | 0.28856 | 0.170458 | 79672.4 | 1.84134 | 4.66057 | 0.652499 | 0.00156087 | 4890 | 8715.99ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1670.8 | 3332.84 | 0.230844 | 0.0454778 | 289451 | 2.29039 | 7.81281 | 1.49341 | 0.00349483 | 4890 | 8912.42ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1613.68 | 3450.82 | 0.457267 | 0.0762371 | 159355 | 2.38062 | 7.51945 | 1.41428 | 0.00432491 | 640 | 8912.8ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 1375.85 | 4047.33 | 0.182175 | 0.026724 | 265842 | 2.76822 | 8.53469 | 1.53263 | 0.00599032 | 4890 | 8951.13ms | 5839 |
| Glaze | 4(Loss) | true | 1196.77 | 4652.94 | 0.18558 | 0.245642 | 364609 | 3.16234 | 11.1596 | 2.17674 | 0.00455176 | 4890 | 9007.65ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1942.44 | 2866.76 | 0.216342 | 0.126057 | 188092 | 1.98643 | 7.06628 | 1.29097 | 0.00252309 | 4890 | 8879.07ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 1879.29 | 2963.09 | 0.394079 | 0.139473 | 349057 | 2.03843 | 6.77291 | 1.21185 | 0.00289574 | 2560 | 8916.05ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 1591 | 3500 | 0.186227 | 0.0124682 | 207743 | 2.40781 | 7.68317 | 1.30793 | 0.00511913 | 4890 | 8971.38ms | 5839 |
| Glaze | 4(Loss) | true | 1359.12 | 4097.15 | 0.277548 | 0.223104 | 331040 | 2.79681 | 10.3074 | 1.95256 | 0.00394846 | 2560 | 9010.21ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5891.04 | 1123.16 | 0.179531 | 0.00333868 | 325.277 | 0.705747 | 1.85513 | 0.283248 | 0.00144854 | 80 | 8698.33ms | 6938 |
| Glaze | 2(Loss) | true | 2213 | 2999.36 | 0.273193 | 0.376853 | 328327 | 1.73636 | 4.2671 | 0.713219 | 0.00225387 | 4890 | 8878.41ms | 6960 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6765.82 | 977.944 | 0.514934 | 0.142276 | 64918.9 | 0.620855 | 1.78784 | 0.26737 | 0.000724441 | 2560 | 8668.68ms | 6938 |
| Glaze | 2(Loss) | true | 2568.51 | 2584.21 | 0.740605 | 0.360934 | 234428 | 1.5131 | 3.86695 | 0.62773 | 0.0013279 | 640 | 8878.26ms | 6960 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4117.2 | 746.55 | 0.250134 | 0.534599 | 557.935 | 1.05662 | 2.36519 | 0.498604 | 0.00396176 | 160 | 8646.77ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 3760.9 | 817.275 | 0.365632 | 0.176711 | 357.179 | 1.14218 | 2.91468 | 0.366739 | 0.00442135 | 40 | 8666.34ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 3241.16 | 948.331 | 0.273651 | 0.199951 | 2155.09 | 1.30139 | 3.55166 | 0.611233 | 0.00537155 | 320 | 8634.71ms | 3223 |
| Glaze | 4(Loss) | true | 2598.56 | 1182.85 | 0.38591 | 0.543747 | 101891 | 1.57504 | 4.51226 | 0.79119 | 0.00462518 | 4890 | 8686.69ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4769.57 | 644.438 | 0.886038 | 0.584767 | 20866.4 | 0.93872 | 2.30872 | 0.485883 | 0.00246665 | 640 | 8625.91ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 4276.61 | 718.722 | 0.509964 | 0.466958 | 4298.83 | 1.02796 | 2.85728 | 0.354018 | 0.00304937 | 320 | 8625.46ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 3647.55 | 842.672 | 0.493836 | 1.06246 | 84682.1 | 1.16214 | 3.36116 | 0.569657 | 0.00386975 | 4890 | 8682.19ms | 3223 |
| Glaze | 4(Loss) | true | 2973.92 | 1033.55 | 0.465796 | 0.217223 | 927.074 | 1.40683 | 4.32268 | 0.750543 | 0.00279243 | 40 | 8649.28ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6527.47 | 853.088 | 0.733477 | 0.724325 | 50115.4 | 0.650319 | 1.65337 | 0.305532 | 0.00204257 | 1280 | 8718.28ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 5666.13 | 982.77 | 0.672014 | 0.0516187 | 55830.2 | 0.739236 | 1.9368 | 0.216647 | 0.00237305 | 1280 | 8685.31ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 4997.4 | 1114.28 | 0.666845 | 0.0442914 | 8834.05 | 0.829126 | 2.31084 | 0.365131 | 0.00308379 | 160 | 8723.51ms | 5839 |
| Glaze | 4(Loss) | true | 3999.64 | 1392.25 | 0.401615 | 0.147027 | 2501.18 | 1.01427 | 3.30553 | 0.558829 | 0.00250899 | 80 | 8719.19ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7543.71 | 738.166 | 0.277169 | 0.406028 | 2679.03 | 0.579001 | 1.62048 | 0.29851 | 0.00117234 | 640 | 8685.58ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 6180.05 | 901.045 | 0.582609 | 0.0451529 | 35274.1 | 0.682514 | 1.90512 | 0.209625 | 0.00167061 | 1280 | 8673.68ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 5587.98 | 996.516 | 0.441303 | 0.0706735 | 94569.5 | 0.745276 | 2.20569 | 0.342183 | 0.00225796 | 4890 | 8684.1ms | 5839 |
| Glaze | 4(Loss) | true | 4503.8 | 1236.4 | 0.363773 | 0.00808734 | 809.169 | 0.909629 | 3.20038 | 0.536393 | 0.00140007 | 40 | 8661.84ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1213.85 | 3815.96 | 0.32305 | 0.214373 | 389033 | 3.13138 | 8.9698 | 1.79439 | 0.00462187 | 2560 | 8971.14ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 1145.67 | 4043.04 | 0.320048 | 0.0430516 | 428635 | 3.3095 | 10.2424 | 2.00638 | 0.00386749 | 2560 | 8960.81ms | 4857 |
| Glaze | 3(Loss) | true | 1063.96 | 4353.53 | 0.169139 | 0.0939365 | 265141 | 3.56689 | 12.115 | 2.31707 | 0.00378974 | 4890 | 9083.91ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 930.5 | 4977.97 | 0.301945 | 0.0289484 | 72295.2 | 4.07811 | 12.6096 | 2.24501 | 0.00891947 | 320 | 9127.87ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1557.02 | 2974.91 | 0.416749 | 0.0786693 | 393493 | 2.45837 | 7.00062 | 1.33951 | 0.00333475 | 2560 | 8890.38ms | 4857 |
| Glaze | 2(Loss) | true | 1511.13 | 3065.26 | 0.254827 | 0.536745 | 78097.4 | 2.55671 | 9.2551 | 1.66646 | 0.00317921 | 1280 | 8951.39ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 1440.31 | 3215.97 | 0.222774 | 0.0762405 | 250993 | 2.66032 | 8.34281 | 1.56825 | 0.00270817 | 4890 | 8953.05ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 1165.48 | 3974.32 | 0.32816 | 0.0149026 | 217724 | 3.26649 | 10.0251 | 1.6642 | 0.0088331 | 1280 | 9029.57ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5887.79 | 786.712 | 0.281547 | 0.315193 | 392.486 | 0.738102 | 1.66728 | 0.261272 | 0.00205888 | 80 | 8633.87ms | 4857 |
| Glaze | 2(Loss) | true | 1935.47 | 2393.21 | 0.308442 | 0.594874 | 266452 | 2.00677 | 4.22978 | 0.648344 | 0.00219 | 4890 | 8837.21ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6841.98 | 676.997 | 0.47557 | 0.341846 | 50688.6 | 0.643893 | 1.59893 | 0.245008 | 0.00103201 | 4890 | 8623.07ms | 4857 |
| Glaze | 2(Loss) | true | 2163.49 | 2140.98 | 0.720331 | 0.0512791 | 304438 | 1.80753 | 3.65884 | 0.525428 | 0.00106129 | 1280 | 8817.23ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1579.14 | 4046.88 | 0.277464 | 0.199936 | 5043.29 | 2.42602 | 7.71251 | 1.51701 | 0.00321594 | 40 | 9026.52ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1509.46 | 4233.67 | 0.466617 | 0.281613 | 249767 | 2.52035 | 7.92494 | 1.51597 | 0.0030758 | 640 | 9017.46ms | 6701 |
| Glaze | 3(Loss) | true | 1244.38 | 5135.55 | 0.219299 | 0.0327673 | 5073.48 | 3.06154 | 11.1883 | 2.20609 | 0.00398075 | 40 | 9115.67ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 1204.85 | 5304.05 | 0.266273 | 0.553064 | 510631 | 3.12268 | 9.33041 | 1.63834 | 0.0073862 | 2560 | 9112.38ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2030.01 | 3148.05 | 0.248415 | 0.0395435 | 299053 | 1.88792 | 6.12028 | 1.15326 | 0.00229566 | 4890 | 8955.17ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 1933.01 | 3306.03 | 0.216369 | 0.27272 | 2046.74 | 1.99744 | 6.34711 | 1.1561 | 0.00223101 | 40 | 8942.04ms | 6701 |
| Glaze | 3(Loss) | true | 1674.09 | 3817.33 | 0.224263 | 0.174869 | 187617 | 2.28353 | 9.04866 | 1.72034 | 0.00229152 | 2560 | 9003.17ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 1537.16 | 4157.38 | 0.187181 | 0.353526 | 296122 | 2.47512 | 7.61588 | 1.25011 | 0.00691167 | 4890 | 9021.71ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6640.44 | 1059.31 | 0.205321 | 0.00353991 | 378.445 | 0.627168 | 1.56752 | 0.270472 | 0.00122017 | 80 | 8732.41ms | 7376 |
| Glaze | 2(Loss) | true | 1855.42 | 3791.21 | 0.355164 | 0.185517 | 464145 | 2.04389 | 4.58948 | 0.724919 | 0.00167769 | 2560 | 8969.46ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7715.35 | 911.728 | 0.36311 | 0.043 | 53594 | 0.548978 | 1.48685 | 0.251898 | 0.000679593 | 4890 | 8671.16ms | 7376 |
| Glaze | 2(Loss) | true | 2022.05 | 3478.8 | 0.519836 | 0.0314053 | 418604 | 1.88653 | 4.21177 | 0.644659 | 0.000821499 | 1280 | 8981.6ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3461.53 | 1338.14 | 0.327787 | 0.332024 | 94079.2 | 1.16955 | 3.05435 | 0.670991 | 0.00326853 | 4890 | 8733.46ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 3036.83 | 1525.28 | 0.566942 | 0.0728845 | 23929 | 1.32466 | 3.82108 | 0.615812 | 0.00289016 | 320 | 8736.2ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 2862.03 | 1618.43 | 0.268913 | 0.11699 | 92623.2 | 1.39363 | 4.14 | 0.744493 | 0.00382207 | 4890 | 8743.87ms | 4857 |
| Glaze | 4(Loss) | true | 1861.67 | 2488.09 | 0.212076 | 0.0095464 | 2227.42 | 2.09612 | 7.89726 | 1.51328 | 0.00409718 | 80 | 8837.25ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3792.49 | 1221.36 | 0.500394 | 0.400795 | 95620.6 | 1.07649 | 2.83488 | 0.611283 | 0.00274636 | 2560 | 8719.54ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 3391.91 | 1365.6 | 0.23747 | 0.178506 | 315.49 | 1.19877 | 3.60078 | 0.556105 | 0.00266969 | 30 | 8720.64ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 3350.53 | 1382.47 | 0.474087 | 0.760362 | 109968 | 1.20003 | 3.57217 | 0.612108 | 0.00352142 | 2560 | 8710.67ms | 4857 |
| Glaze | 4(Loss) | true | 2096.88 | 2208.99 | 0.160908 | 0.293128 | 2021.47 | 1.86983 | 7.33086 | 1.38254 | 0.0034512 | 160 | 8788.63ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4138.75 | 1544.08 | 0.325437 | 0.432943 | 64642.1 | 0.967653 | 2.97508 | 0.606925 | 0.00224104 | 2560 | 8723.27ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 3877.82 | 1647.98 | 0.396808 | 0.274581 | 13684.1 | 1.03094 | 3.10103 | 0.475153 | 0.00220723 | 320 | 8746.01ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 3739.25 | 1709.05 | 0.275021 | 0.149429 | 883.69 | 1.06848 | 3.22937 | 0.558424 | 0.00308909 | 40 | 8782.39ms | 6701 |
| Glaze | 4(Loss) | true | 2157.95 | 2961.41 | 0.293501 | 0.167165 | 96700.2 | 1.78862 | 7.59305 | 1.52022 | 0.00389902 | 1280 | 8930.96ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4523.05 | 1412.89 | 0.304056 | 0.0433925 | 90246.8 | 0.888512 | 2.81346 | 0.563647 | 0.00179465 | 4890 | 8722.78ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 4304.96 | 1484.47 | 0.334157 | 0.106833 | 120324 | 0.928259 | 2.81779 | 0.462469 | 0.00261225 | 4890 | 8747.73ms | 6701 |
| Jsonifier (two-stage) | 3(Loss) | true | 4228.74 | 1511.22 | 0.129153 | 0.179993 | 304.759 | 0.955512 | 2.94135 | 0.431876 | 0.00192882 | 80 | 8776.25ms | 6701 |
| Glaze | 4(Loss) | true | 2429.24 | 2630.68 | 0.278669 | 0.00717146 | 137580 | 1.59153 | 7.18132 | 1.42546 | 0.0025184 | 2560 | 8815.17ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1114.22 | 1447.34 | 0.379963 | 0.192789 | 77422.2 | 3.60496 | 7.23596 | 1.40686 | 0.00922115 | 2560 | 8740.37ms | 1691 |
| Glaze | 2(Loss) | true | 1054.9 | 1528.74 | 0.566783 | 0.281094 | 192195 | 3.77624 | 10.4347 | 1.98581 | 0.0077231 | 2560 | 8776.21ms | 1691 |
| Jsonifier (two-stage) | 3(Loss) | true | 1036.7 | 1555.58 | 0.280281 | 0.68949 | 1520.75 | 3.84567 | 8.31993 | 1.58013 | 0.00880396 | 80 | 8771.12ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 861.247 | 1872.47 | 0.311585 | 0.442094 | 1361.59 | 4.61051 | 9.15849 | 1.64814 | 0.0171792 | 40 | 8813.58ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1449.17 | 1112.82 | 0.288123 | 0.168537 | 50270.4 | 2.85256 | 5.70373 | 1.02011 | 0.00764035 | 4890 | 8714.2ms | 1691 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1351.27 | 1193.45 | 0.156063 | 0.06045 | 1110.08 | 3.05244 | 8.80189 | 1.58072 | 0.00586376 | 320 | 8705.32ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1344.11 | 1199.8 | 0.267456 | 0.0437382 | 823.782 | 3.06578 | 6.78652 | 1.19338 | 0.00651242 | 80 | 8726.28ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 1006.19 | 1602.73 | 0.204946 | 0.0670279 | 13810.5 | 3.98746 | 7.62212 | 1.26138 | 0.0161129 | 1280 | 8781.85ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3811.89 | 499.368 | 0.383591 | 0.0904152 | 17942.6 | 1.22084 | 1.5927 | 0.266034 | 0.0050135 | 4890 | 8628.1ms | 1996 |
| Glaze | 2(Loss) | true | 2213.11 | 860.116 | 0.296839 | 0.290004 | 31876 | 1.92143 | 3.82465 | 0.620742 | 0.00546809 | 4890 | 8694.18ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5450.09 | 349.267 | 0.188192 | 0.0095429 | 12.9609 | 0.928507 | 1.37725 | 0.21493 | 0.00250501 | 30 | 8588.4ms | 1996 |
| Glaze | 2(Loss) | true | 2917.74 | 652.401 | 0.762051 | 0.364265 | 63275.7 | 1.51812 | 3.21094 | 0.480967 | 0.0025649 | 2560 | 8600.68ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1364.36 | 1508.42 | 0.309967 | 0.113295 | 27982.4 | 2.95327 | 6.75811 | 1.29564 | 0.00650812 | 1280 | 8719.07ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 1267.55 | 1623.63 | 0.402786 | 0.109756 | 109486 | 3.14589 | 7.23679 | 1.34013 | 0.00648133 | 2560 | 8749.42ms | 2158 |
| Glaze | 3(Loss) | true | 1200.79 | 1713.9 | 0.411765 | 0.332836 | 127500 | 3.30392 | 9.74745 | 1.88462 | 0.00637399 | 2560 | 8718.96ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 1078.01 | 1909.1 | 0.264495 | 0.380328 | 1019.89 | 3.67845 | 7.44717 | 1.32808 | 0.0134615 | 40 | 8826.55ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1772.14 | 1161.33 | 0.250185 | 0.358215 | 675.336 | 2.33242 | 5.50046 | 0.981001 | 0.00509152 | 80 | 8749.09ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 1560.66 | 1318.69 | 0.434065 | 0.00872904 | 160216 | 2.59892 | 5.97776 | 1.02549 | 0.00511352 | 4890 | 8798.84ms | 2158 |
| Glaze | 3(Loss) | true | 1446.05 | 1423.21 | 0.383145 | 0.389831 | 76120.8 | 2.79651 | 8.60658 | 1.595 | 0.00464406 | 2560 | 8737.06ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 1255.25 | 1639.54 | 0.373649 | 0.0888517 | 48037.9 | 3.17997 | 6.18586 | 1.01345 | 0.0125568 | 1280 | 8774.15ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4474.11 | 610.9 | 0.567022 | 0.0547008 | 30717.1 | 0.997408 | 1.56352 | 0.26902 | 0.00348837 | 2560 | 8646.43ms | 2866 |
| Glaze | 2(Loss) | true | 1917.75 | 1425.23 | 0.430247 | 0.289164 | 183872 | 2.08938 | 4.21807 | 0.721215 | 0.00443569 | 4890 | 8731.55ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5924.54 | 461.341 | 0.462033 | 0.129211 | 1453.92 | 0.801856 | 1.39044 | 0.229239 | 0.00174459 | 320 | 8645.62ms | 2866 |
| Glaze | 2(Loss) | true | 2547.82 | 1072.77 | 0.82487 | 0.00495236 | 100230 | 1.6223 | 3.52864 | 0.568744 | 0.0026774 | 1280 | 8711.15ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2842.57 | 567.325 | 0.314551 | 0.55544 | 1019.05 | 1.59765 | 2.46541 | 0.492608 | 0.00827728 | 320 | 8613.91ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 2597.71 | 620.802 | 0.48135 | 0.0490408 | 22859.6 | 1.71689 | 2.98817 | 0.480781 | 0.00828582 | 2560 | 8625.13ms | 1691 |
| Glaze | 3(Loss) | true | 2234.5 | 721.712 | 0.273102 | 0.0780004 | 310.79 | 1.94154 | 5.03726 | 0.906564 | 0.00703726 | 80 | 8617.46ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 2094.38 | 769.994 | 0.395915 | 0.0198039 | 45445.1 | 2.05221 | 3.61326 | 0.629217 | 0.0100606 | 4890 | 8651.1ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3227.48 | 499.666 | 0.557288 | 0.0765847 | 37916.5 | 1.43853 | 2.29805 | 0.451213 | 0.00652655 | 4890 | 8625.17ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 2964.59 | 543.975 | 0.653871 | 0.0210297 | 61865.8 | 1.5373 | 2.82261 | 0.439388 | 0.00604632 | 4890 | 8624.01ms | 1691 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2502.58 | 644.4 | 0.601044 | 0.521014 | 1200.09 | 1.77658 | 3.26848 | 0.54997 | 0.00833826 | 80 | 8641.96ms | 1691 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 2486.18 | 648.65 | 0.569462 | 0.320152 | 545.772 | 1.78894 | 4.6919 | 0.827321 | 0.00473093 | 40 | 8677.91ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3190.74 | 645.002 | 0.354648 | 0.197336 | 3348.85 | 1.39576 | 2.63438 | 0.502317 | 0.00670615 | 640 | 8627.73ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 3086.71 | 666.739 | 0.432208 | 0.670781 | 40607.4 | 1.43489 | 2.66035 | 0.404081 | 0.00603016 | 4890 | 8620.47ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 2574.14 | 799.502 | 0.336161 | 0.0100518 | 35321.7 | 1.66703 | 2.98239 | 0.505561 | 0.00787605 | 4890 | 8628.94ms | 2158 |
| Glaze | 4(Loss) | true | 2460.12 | 836.556 | 0.165176 | 0.362524 | 305.494 | 1.73992 | 4.94115 | 0.918443 | 0.0055636 | 160 | 8686.54ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3683.48 | 558.719 | 0.634687 | 0.735841 | 2011.99 | 1.23856 | 2.504 | 0.469937 | 0.005106 | 160 | 8672.71ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 3415.69 | 602.523 | 0.622491 | 1.47323 | 18006.2 | 1.31463 | 2.53058 | 0.37164 | 0.0046332 | 1280 | 8608.24ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 3063.97 | 671.688 | 0.193742 | 0.0977972 | 541.915 | 1.43945 | 2.71223 | 0.443466 | 0.00649907 | 320 | 8669.91ms | 2158 |
| Glaze | 4(Loss) | true | 2780.74 | 740.1 | 0.278329 | 0.233621 | 339.458 | 1.57077 | 4.67053 | 0.856348 | 0.00393883 | 80 | 8668.63ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1647.67 | 2540.94 | 0.498385 | 0.0151142 | 410541 | 2.33797 | 8.9287 | 1.68633 | 0.00460768 | 2560 | 8829.93ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1289.59 | 3246.49 | 0.305917 | 0.0486952 | 482330 | 2.95696 | 11.9264 | 2.30638 | 0.0049165 | 4890 | 8909.55ms | 4390 |
| Glaze | 3(Loss) | true | 1230.84 | 3401.44 | 0.170772 | 0.0123584 | 21594.3 | 3.12936 | 13.6335 | 2.62802 | 0.00321505 | 640 | 8906.67ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 957.827 | 4370.97 | 0.219956 | 0.195526 | 451996 | 3.94402 | 15.4565 | 2.86492 | 0.00522125 | 4890 | 9004.11ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1984.99 | 2109.14 | 0.381566 | 0.0167018 | 316709 | 1.95918 | 7.96242 | 1.45444 | 0.00374145 | 4890 | 8873.23ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 1462.14 | 2863.35 | 0.276619 | 0.625281 | 306776 | 2.63248 | 10.9057 | 2.06401 | 0.00442477 | 4890 | 8896.25ms | 4390 |
| Glaze | 3(Loss) | true | 1394.74 | 3001.72 | 0.20611 | 0.255286 | 187174 | 2.75446 | 12.321 | 2.33075 | 0.00327403 | 4890 | 8912.41ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1035.26 | 4044.05 | 0.201969 | 0.426251 | 326222 | 3.66047 | 14.451 | 2.62802 | 0.00598646 | 4890 | 9079.32ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5757.59 | 727.15 | 0.273301 | 0.0309332 | 315.952 | 0.757622 | 2.36446 | 0.333941 | 0.0022779 | 80 | 8680.68ms | 4390 |
| Glaze | 2(Loss) | true | 2311.96 | 1810.86 | 0.267973 | 0.486704 | 115149 | 1.71113 | 5.85194 | 0.882005 | 0.00289033 | 4890 | 8775.15ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7430.1 | 563.469 | 0.102547 | 0.622795 | 53.4204 | 0.616128 | 2.25057 | 0.307745 | 0.00113895 | 160 | 8651.1ms | 4390 |
| Glaze | 2(Loss) | true | 2628.41 | 1592.84 | 0.318037 | 0.313515 | 125489 | 1.51983 | 5.37654 | 0.771071 | 0.00164214 | 4890 | 8754.4ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2532.8 | 3531.1 | 0.260629 | 0.381718 | 216822 | 1.51086 | 6.03114 | 1.11559 | 0.00195396 | 2560 | 8939.18ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2333.09 | 3833.35 | 0.150976 | 0.329341 | 1339.77 | 1.64498 | 6.51162 | 1.21188 | 0.0034469 | 40 | 8981.64ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 1944.9 | 4598.47 | 0.302075 | 0.180559 | 493963 | 1.94133 | 7.57316 | 1.3585 | 0.00228031 | 2560 | 9025.16ms | 9378 |
| Glaze | 4(Loss) | true | 1641.06 | 5449.87 | 0.163602 | 0.00370251 | 388740 | 2.29011 | 9.73342 | 1.91715 | 0.00403788 | 4890 | 9090.33ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2860.58 | 3126.49 | 0.23199 | 0.247023 | 257255 | 1.343 | 5.52602 | 0.997228 | 0.00157009 | 4890 | 8919.57ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2528.97 | 3536.44 | 0.310269 | 0.0182628 | 588734 | 1.50622 | 6.00779 | 1.09352 | 0.00285655 | 4890 | 9011.4ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 2038.81 | 4386.65 | 0.17545 | 0.206849 | 289655 | 1.86084 | 7.2829 | 1.28332 | 0.00317359 | 4890 | 9026.09ms | 9378 |
| Glaze | 4(Loss) | true | 1801.54 | 4964.39 | 0.178333 | 0.326771 | 383268 | 2.09633 | 9.01386 | 1.75794 | 0.00433336 | 4890 | 9053.87ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9754.44 | 1126.39 | 0.277243 | 0.0744081 | 1560.33 | 0.424267 | 1.60811 | 0.260481 | 0.000850078 | 160 | 8696.85ms | 11521 |
| Glaze | 2(Loss) | true | 2942.26 | 3734.3 | 0.236884 | 0.420166 | 382647 | 1.29454 | 3.88751 | 0.668953 | 0.00207209 | 4890 | 8954.4ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11351.5 | 967.916 | 0.212041 | 0.0551784 | 1347.92 | 0.371034 | 1.56271 | 0.249718 | 0.000435618 | 320 | 8692.16ms | 11521 |
| Glaze | 2(Loss) | true | 3671.89 | 2992.27 | 0.615909 | 0.204485 | 217378 | 1.05065 | 3.6095 | 0.612534 | 0.0015252 | 640 | 8886.63ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2143.88 | 1952.83 | 0.372602 | 0.673932 | 4235.51 | 1.83409 | 5.62415 | 1.06651 | 0.00527904 | 80 | 8773.98ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2040.11 | 2052.16 | 0.289203 | 0.672057 | 172241 | 1.9056 | 6.76379 | 1.25695 | 0.00507488 | 4890 | 8828.89ms | 4390 |
| simdjson (ondemand) | 3(Loss) | true | 1788.23 | 2341.22 | 0.251322 | 0.207613 | 169299 | 2.17073 | 8.09522 | 1.55285 | 0.00415235 | 4890 | 8783.35ms | 4390 |
| Glaze | 4(Loss) | true | 1677.8 | 2495.31 | 0.240679 | 0.079583 | 176374 | 2.30263 | 9.02301 | 1.64647 | 0.00522507 | 4890 | 8819.41ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2246.57 | 1863.57 | 0.248543 | 0.595993 | 104906 | 1.74716 | 5.4451 | 1.01822 | 0.00420616 | 4890 | 8828.21ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2227.26 | 1879.72 | 0.209168 | 0.271023 | 618.358 | 1.7833 | 6.58519 | 1.20866 | 0.00469818 | 40 | 8800.87ms | 4390 |
| simdjson (ondemand) | 3(Loss) | true | 1871.32 | 2237.26 | 0.205945 | 0.548422 | 103811 | 2.08597 | 7.81026 | 1.48314 | 0.00410838 | 4890 | 8812.12ms | 4390 |
| Glaze | 4(Loss) | true | 1736.38 | 2411.13 | 0.215216 | 0.0868947 | 131674 | 2.22919 | 8.74214 | 1.57768 | 0.00494496 | 4890 | 8815.14ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3718.37 | 2405.24 | 0.309355 | 1.32897 | 141732 | 1.04505 | 3.7379 | 0.644487 | 0.00280419 | 2560 | 8799.26ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 3446.56 | 2594.93 | 0.214046 | 0.157929 | 1234.02 | 1.13109 | 4.20761 | 0.759864 | 0.00223662 | 40 | 8842.39ms | 9378 |
| Jsonifier | 3(Loss) | true | 3236.35 | 2763.47 | 0.269556 | 0.0992724 | 142052 | 1.19366 | 4.17573 | 0.725315 | 0.00265594 | 2560 | 8811ms | 9378 |
| Glaze | 4(Loss) | true | 2405.9 | 3717.34 | 0.224058 | 0.252016 | 339230 | 1.58192 | 6.67883 | 1.23342 | 0.00401191 | 4890 | 8947.76ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3874.31 | 2308.43 | 0.28982 | 0.445821 | 218876 | 1.00116 | 3.6543 | 0.621881 | 0.00248391 | 4890 | 8797.68ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 3517.11 | 2542.87 | 0.258232 | 0.04922 | 210851 | 1.09905 | 4.07422 | 0.727234 | 0.00203387 | 4890 | 8823.83ms | 9378 |
| Jsonifier | 3(Loss) | true | 3366.66 | 2656.51 | 0.322801 | 0.0399533 | 188248 | 1.14605 | 4.0917 | 0.702709 | 0.00227923 | 2560 | 8828.61ms | 9378 |
| Glaze | 4(Loss) | true | 2519.17 | 3550.2 | 0.23823 | 0.27248 | 2145.96 | 1.52922 | 6.5466 | 1.20122 | 0.00383166 | 30 | 8965.48ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1541.12 | 2889.27 | 0.281158 | 0.0856964 | 21116.8 | 2.51822 | 7.82866 | 1.55558 | 0.00388935 | 320 | 8835.24ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1496.61 | 2975.19 | 0.186933 | 0.199797 | 9898.06 | 2.58808 | 8.57828 | 1.72714 | 0.0035219 | 320 | 8885.11ms | 4669 |
| Glaze | 3(Loss) | true | 1275.55 | 3490.8 | 0.238428 | 0.0611504 | 2770.93 | 3.00945 | 10.2063 | 1.8188 | 0.00360891 | 40 | 8916.73ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 1151.51 | 3866.85 | 0.168795 | 0.352703 | 208325 | 3.3148 | 12.1285 | 1.86571 | 0.00451199 | 4890 | 8951.38ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1683.39 | 2645.09 | 0.182617 | 0.186319 | 1866.61 | 2.31537 | 7.50182 | 1.47184 | 0.0032689 | 80 | 8806.74ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 1610.17 | 2765.37 | 0.286313 | 0.339865 | 1880.65 | 2.41019 | 8.28679 | 1.65175 | 0.00305562 | 30 | 8857.13ms | 4669 |
| Glaze | 3(Loss) | true | 1405.74 | 3167.51 | 0.205874 | 0.0456354 | 207944 | 2.71771 | 9.38317 | 1.62583 | 0.00340373 | 4890 | 8882.46ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 1255.74 | 3545.88 | 0.356502 | 0.332717 | 204541 | 3.04558 | 11.3196 | 1.67702 | 0.00488545 | 1280 | 8952.9ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6406.77 | 695 | 0.301243 | 0.0335619 | 175.333 | 0.687288 | 1.52281 | 0.2281 | 0.00214179 | 40 | 8601.87ms | 4669 |
| Glaze | 2(Loss) | true | 1448.82 | 3073.33 | 0.26709 | 0.177309 | 172494 | 2.65922 | 3.78411 | 0.524095 | 0.00230033 | 2560 | 8923.66ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7956.05 | 559.663 | 0.160476 | 0.207284 | 64.5302 | 0.576347 | 1.45277 | 0.211394 | 0.00107089 | 80 | 8581.34ms | 4669 |
| Glaze | 2(Loss) | true | 1575.52 | 2826.19 | 0.225244 | 0.534668 | 198161 | 2.45213 | 3.19683 | 0.397516 | 0.00107943 | 4890 | 8859.09ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2404.27 | 3146.3 | 0.23236 | 0.0206922 | 136825 | 1.59984 | 5.76967 | 1.12431 | 0.00182085 | 2560 | 8848.42ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 2258.07 | 3350 | 0.207869 | 0.106703 | 237127 | 1.69568 | 5.54627 | 1.07085 | 0.00207183 | 4890 | 8895.21ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 1865.87 | 4054.18 | 0.225505 | 0.131107 | 3343.33 | 2.05581 | 7.46079 | 1.12431 | 0.00293747 | 40 | 8977.11ms | 7932 |
| Glaze | 4(Loss) | true | 1568.54 | 4822.68 | 0.177032 | 0.185413 | 356442 | 2.41029 | 8.95033 | 1.67474 | 0.00307968 | 4890 | 9036.65ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2541.05 | 2976.94 | 0.307829 | 0.104732 | 214981 | 1.51178 | 5.57653 | 1.07577 | 0.00173038 | 2560 | 8885.54ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 2407.21 | 3142.45 | 0.204188 | 0.0858905 | 201328 | 1.59678 | 5.37469 | 1.02648 | 0.00171751 | 4890 | 8912.75ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 2025.77 | 3734.17 | 0.157429 | 0.23955 | 1036.76 | 1.89896 | 6.98273 | 1.01248 | 0.00328627 | 30 | 8962.34ms | 7932 |
| Glaze | 4(Loss) | true | 1732.12 | 4367.23 | 0.156498 | 0.142168 | 3736.96 | 2.20046 | 8.47718 | 1.56455 | 0.00315179 | 80 | 9033.7ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7969.93 | 1106.73 | 0.395473 | 0.47188 | 93675.1 | 0.516223 | 1.37734 | 0.240999 | 0.00107976 | 4890 | 8726.2ms | 9249 |
| Glaze | 2(Loss) | true | 2128.3 | 4144.4 | 0.267957 | 0.00933597 | 603063 | 1.78394 | 3.89956 | 0.625041 | 0.0016392 | 4890 | 8997.09ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9498.46 | 928.628 | 0.123126 | 0.114884 | 418.341 | 0.446957 | 1.31366 | 0.225646 | 0.000540937 | 320 | 8684.19ms | 9249 |
| Glaze | 2(Loss) | true | 2212.6 | 3986.51 | 0.380798 | 0.756483 | 589948 | 1.71777 | 3.59952 | 0.561034 | 0.000994238 | 2560 | 8993.3ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4711.13 | 945.147 | 0.337462 | 1.5645 | 26042.9 | 0.892604 | 2.23668 | 0.512317 | 0.00270911 | 2560 | 8626ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 3687.85 | 1207.4 | 0.250383 | 0.0772414 | 274.179 | 1.11531 | 3.06597 | 0.426001 | 0.00335547 | 30 | 8664.2ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 3537.05 | 1258.88 | 0.196176 | 0.247525 | 243.958 | 1.15615 | 3.52281 | 0.612337 | 0.00384986 | 40 | 8691.39ms | 4669 |
| Glaze | 4(Loss) | true | 2606.59 | 1708.25 | 0.257394 | 0.0945493 | 773.321 | 1.52798 | 5.47698 | 1.05976 | 0.00357143 | 40 | 8727.82ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5159.81 | 862.96 | 0.544224 | 0.83157 | 107856 | 0.817899 | 2.14779 | 0.491327 | 0.00209365 | 4890 | 8615.75ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 4062.62 | 1096.02 | 0.472462 | 0.228998 | 17161.3 | 1.01884 | 3.25059 | 0.549368 | 0.00303498 | 640 | 8680.22ms | 4669 |
| Jsonifier (two-stage) | 3(Loss) | true | 3940.22 | 1130.07 | 0.69598 | 0.0921009 | 79179.2 | 1.04253 | 2.9758 | 0.405012 | 0.00290547 | 1280 | 8649.81ms | 4669 |
| Glaze | 4(Loss) | true | 2903.62 | 1533.5 | 0.380749 | 0.0739597 | 1022.74 | 1.38566 | 5.20604 | 0.998072 | 0.00278432 | 30 | 8669.45ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6454.02 | 1172.07 | 0.455195 | 0.017061 | 853.926 | 0.633501 | 1.86876 | 0.391704 | 0.00165154 | 30 | 8670.19ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 5293.85 | 1428.93 | 0.295014 | 1.08769 | 86899.7 | 0.761222 | 2.13087 | 0.266138 | 0.00190384 | 4890 | 8739.93ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 5124.36 | 1476.19 | 0.386337 | 0.134906 | 159048 | 0.779632 | 2.39335 | 0.38578 | 0.00227548 | 4890 | 8735.9ms | 7932 |
| Glaze | 4(Loss) | true | 3525.9 | 2145.43 | 0.136842 | 0.310162 | 689.539 | 1.11674 | 4.51109 | 0.896243 | 0.00224407 | 80 | 8767.39ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7011.03 | 1078.95 | 0.322875 | 0.245238 | 59344.5 | 0.589878 | 1.81392 | 0.37935 | 0.00119611 | 4890 | 8683.18ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 5917.2 | 1278.4 | 0.256645 | 0.122399 | 322.938 | 0.691221 | 2.23311 | 0.348714 | 0.00189107 | 30 | 8716.22ms | 7932 |
| Jsonifier (two-stage) | 3(Loss) | true | 5852.65 | 1292.5 | 0.266335 | 0.054188 | 355.5 | 0.697205 | 2.07779 | 0.253782 | 0.00142881 | 30 | 8683ms | 7932 |
| Glaze | 4(Loss) | true | 3872.95 | 1953.17 | 0.137306 | 0.248123 | 287.687 | 1.02323 | 4.35086 | 0.859934 | 0.00164208 | 40 | 8741.24ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 643.098 | 6827.45 | 0.35553 | 0.0103948 | 2.88124e+06 | 5.82462 | 22.5307 | 4.9369 | 0.0093354 | 4890 | 9248.57ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 591.29 | 7425.66 | 0.243536 | 0.0198807 | 418606 | 6.3543 | 24.9337 | 5.46123 | 0.00809724 | 1280 | 9335.45ms | 4604 |
| Glaze | 3(Loss) | true | 454.787 | 9654.44 | 0.155773 | 0.0138557 | 18093.8 | 8.27565 | 33.1418 | 6.81473 | 0.00976325 | 80 | 9549.48ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 414.73 | 10586.9 | 0.121034 | 0.217729 | 802900 | 8.99047 | 33.4313 | 6.44277 | 0.0160055 | 4890 | 9654.58ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 791.139 | 5549.87 | 0.173144 | 0.0712769 | 451532 | 4.77095 | 18.7378 | 4.05731 | 0.00642235 | 4890 | 9274.18ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 706 | 6219.15 | 0.287068 | 0.420934 | 407983 | 5.33342 | 21.1343 | 4.58026 | 0.00666353 | 1280 | 9346.15ms | 4604 |
| Glaze | 3(Loss) | true | 527.574 | 8322.47 | 0.231812 | 0.0893963 | 11166 | 7.15651 | 28.9389 | 5.84068 | 0.00904286 | 30 | 9551.66ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 459.363 | 9558.28 | 0.121366 | 0.0707339 | 658056 | 8.13984 | 30.8268 | 5.83623 | 0.0146252 | 4890 | 9746.87ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1899.23 | 2469.51 | 0.160837 | 0.0129058 | 2524.13 | 2.05969 | 5.00198 | 0.720649 | 0.0022532 | 160 | 8814.87ms | 4918 |
| Glaze | 2(Loss) | true | 545.617 | 8047.25 | 0.191552 | 0.11508 | 608289 | 6.86836 | 13.0445 | 1.11642 | 0.00379782 | 2560 | 9392.04ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1961.66 | 2390.92 | 0.349766 | 0.000947585 | 179030 | 1.98202 | 4.93434 | 0.704558 | 0.001754 | 2560 | 8803.54ms | 4918 |
| Glaze | 2(Loss) | true | 598.033 | 7341.92 | 0.15749 | 0.152271 | 653784 | 6.26071 | 12.3914 | 0.970897 | 0.00183147 | 4890 | 9337.09ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2081.97 | 8357.36 | 0.1457 | 0.0644708 | 725043 | 1.79618 | 6.91285 | 1.43064 | 0.00171869 | 4890 | 9423.37ms | 18245 |
| Jsonifier | 2(Loss) | true | 1745.26 | 9969.72 | 0.334116 | 0.173834 | 710134 | 2.14059 | 8.55571 | 1.92908 | 0.00347004 | 640 | 9554.04ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 1548.01 | 11240.1 | 0.320462 | 0.0730808 | 51898.1 | 2.42815 | 9.07487 | 1.68046 | 0.00364346 | 40 | 9734.75ms | 18245 |
| Glaze | 4(Loss) | true | 1316.21 | 13219.6 | 0.226792 | 0.00126074 | 26965.8 | 2.84768 | 11.7155 | 2.3798 | 0.00409975 | 30 | 5090.2ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2520.33 | 6903.77 | 0.162781 | 0.233024 | 5051.72 | 1.50344 | 5.88567 | 1.19386 | 0.00151685 | 40 | 9425.58ms | 18245 |
| Jsonifier | 2(Loss) | true | 2050.47 | 8485.74 | 0.477191 | 0.202032 | 524704 | 1.82893 | 7.54826 | 1.69608 | 0.00301076 | 320 | 9594.01ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 1684.06 | 10332.1 | 0.351032 | 0.316932 | 3.3675e+06 | 2.20455 | 8.31488 | 1.50673 | 0.00374788 | 2560 | 5007.18ms | 18245 |
| Glaze | 4(Loss) | true | 1452.1 | 11982.5 | 0.221562 | 0.27412 | 902188 | 2.56686 | 10.6482 | 2.13294 | 0.00382249 | 1280 | 5079.52ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5524.4 | 4297.26 | 0.236166 | 0.174543 | 8239.61 | 0.694982 | 1.89222 | 0.333789 | 0.00052575 | 80 | 9043.75ms | 24893 |
| Glaze | 2(Loss) | true | 2447.91 | 9575.66 | 0.164368 | 0.0884732 | 1.21138e+06 | 1.52411 | 3.78022 | 0.481875 | 0.000896704 | 4890 | 9588.15ms | 24579 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5955.63 | 3986.11 | 0.155958 | 0.164989 | 6183.51 | 0.645769 | 1.87 | 0.328486 | 0.000281204 | 160 | 8993.42ms | 24893 |
| Glaze | 2(Loss) | true | 2721.04 | 8614.48 | 0.189897 | 0.0923073 | 1.30858e+06 | 1.37056 | 3.59697 | 0.443835 | 0.000609736 | 4890 | 9450.9ms | 24579 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6657.8 | 659.485 | 0.306143 | 0.523184 | 19932.8 | 0.663978 | 1.25977 | 0.203519 | 0.00239065 | 4890 | 8623.47ms | 4604 |
| Glaze | 2(Loss) | true | 4506.97 | 974.206 | 0.166592 | 0.252121 | 842.873 | 0.930862 | 2.69374 | 0.446568 | 0.00239941 | 320 | 8691.87ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 3431.08 | 1279.69 | 0.142221 | 0.0645105 | 529.977 | 1.1872 | 3.4116 | 0.357515 | 0.00323089 | 160 | 8734.17ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 3132.35 | 1401.73 | 0.630543 | 0.309038 | 99993 | 1.2851 | 4.48197 | 0.854692 | 0.00369668 | 1280 | 8692.59ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7789.23 | 563.691 | 0.297664 | 0.00498919 | 1801.83 | 0.584836 | 1.17441 | 0.183536 | 0.00171794 | 640 | 8590.09ms | 4604 |
| Glaze | 2(Loss) | true | 4907.49 | 894.697 | 0.38071 | 0.174806 | 56734.7 | 0.860713 | 2.60795 | 0.427455 | 0.00174157 | 4890 | 8665.35ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 3848.38 | 1140.92 | 0.180198 | 0.144829 | 338.146 | 1.0728 | 3.3258 | 0.337533 | 0.00209057 | 80 | 8690.83ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 3419.39 | 1284.06 | 0.205346 | 0.0535697 | 2224.81 | 1.1943 | 4.39596 | 0.835143 | 0.00310464 | 320 | 8714.58ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14441.2 | 1204.87 | 0.37414 | 0.0605052 | 99370.7 | 0.282686 | 0.76695 | 0.0956427 | 0.000603533 | 4890 | 8673.45ms | 18245 |
| Glaze | 2(Loss) | true | 9162.28 | 1899.07 | 0.218982 | 0.0298303 | 518.823 | 0.432232 | 1.4963 | 0.190628 | 0.000712524 | 30 | 8758.53ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 8794.36 | 1978.52 | 0.606509 | 0.124957 | 368632 | 0.445934 | 1.34733 | 0.113291 | 0.000658849 | 2560 | 8757.94ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 8057.14 | 2159.55 | 0.260731 | 0.287147 | 1268.15 | 0.486163 | 1.73713 | 0.264894 | 0.000986572 | 40 | 8824.44ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15444.1 | 1126.63 | 0.465789 | 1.13774 | 134663 | 0.264783 | 0.744642 | 0.0906003 | 0.000439608 | 4890 | 8701.96ms | 18245 |
| Glaze | 2(Loss) | true | 9805.39 | 1774.51 | 0.146781 | 0.0570254 | 542.734 | 0.406478 | 1.47454 | 0.185804 | 0.000494656 | 80 | 8751.7ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 9393.93 | 1852.24 | 0.350264 | 0.224224 | 3367.25 | 0.421748 | 1.32568 | 0.108249 | 0.000495341 | 80 | 8748.41ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 8342.82 | 2085.6 | 0.282026 | 0.205751 | 1383.89 | 0.466082 | 1.71543 | 0.259962 | 0.000831735 | 40 | 8837.98ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 687.031 | 1692.1 | 0.128016 | 0.0636632 | 3003.05 | 5.80987 | 20.7502 | 4.11684 | 0.014447 | 640 | 8745.16ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 642.506 | 1809.37 | 0.175856 | 0.468334 | 3239.78 | 6.20029 | 21.3903 | 4.56273 | 0.0149405 | 320 | 8738.66ms | 1219 |
| Glaze | 3(Loss) | true | 524.8 | 2215.19 | 0.193286 | 0.12291 | 89646 | 7.44306 | 26.3667 | 5.28712 | 0.0164411 | 4890 | 8795.72ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 509.066 | 2283.65 | 0.214492 | 0.206478 | 1919.42 | 7.70052 | 27.2994 | 4.91879 | 0.0148072 | 80 | 8799.98ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 843.513 | 1378.2 | 0.318488 | 0.00181393 | 1541.35 | 4.82744 | 17.9926 | 3.45447 | 0.00833675 | 80 | 8752.79ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 766.547 | 1516.58 | 0.323426 | 0.0987622 | 117649 | 5.22993 | 18.6202 | 3.89992 | 0.00927426 | 4890 | 8761.06ms | 1219 |
| Glaze | 3(Loss) | true | 703.205 | 1653.19 | 0.233839 | 0.000756109 | 1195.55 | 5.69106 | 20.3503 | 3.90976 | 0.0131255 | 80 | 8750.4ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 682.863 | 1702.43 | 0.195176 | 0.353143 | 331.22 | 5.85835 | 20.8671 | 3.42822 | 0.0122505 | 30 | 8779.03ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1154.63 | 1033.28 | 0.219385 | 0.456943 | 411.088 | 3.61373 | 10.5476 | 1.13989 | 0.00879297 | 80 | 8680.21ms | 1251 |
| Glaze | 2(Loss) | true | 524.88 | 2145.8 | 0.178062 | 0.0507527 | 71389.4 | 7.44948 | 12.4217 | 0.956817 | 0.010054 | 4890 | 8814.53ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1317.6 | 905.47 | 0.188204 | 0.187971 | 7434.41 | 3.21772 | 10.2862 | 1.07754 | 0.00400555 | 2560 | 8645.53ms | 1251 |
| Glaze | 2(Loss) | true | 571.731 | 1969.96 | 0.0536245 | 0.0460246 | 357.102 | 6.92089 | 12.0076 | 0.860288 | 0.00479731 | 320 | 8782.54ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1101.47 | 1867.57 | 0.363025 | 0.0142809 | 1378.94 | 3.60093 | 12.4956 | 2.60964 | 0.00894761 | 30 | 8765.87ms | 2157 |
| Jsonifier | 2(Loss) | true | 1022.23 | 2012.34 | 0.315371 | 0.298036 | 103107 | 3.83828 | 14.2717 | 2.77747 | 0.00836593 | 2560 | 8792.69ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 869.692 | 2365.29 | 0.245582 | 0.131841 | 164995 | 4.46369 | 15.7529 | 2.80529 | 0.00842949 | 4890 | 8780.03ms | 2157 |
| Glaze | 4(Loss) | true | 818.292 | 2513.86 | 0.214016 | 0.467861 | 141542 | 4.73653 | 18.4001 | 3.80436 | 0.00787392 | 4890 | 8849.65ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1284.78 | 1601.11 | 0.36337 | 0.00858704 | 2707.9 | 3.11943 | 10.9056 | 2.22951 | 0.00664117 | 80 | 8758.91ms | 2157 |
| Jsonifier | 2(Loss) | true | 1219.53 | 1686.78 | 0.240956 | 0.292832 | 1321.54 | 3.27763 | 12.7427 | 2.41122 | 0.00590519 | 80 | 8826.86ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1157.9 | 1776.55 | 0.335196 | 0.146137 | 2836.88 | 3.44755 | 12.1066 | 1.9606 | 0.00693672 | 80 | 8789.81ms | 2157 |
| Glaze | 4(Loss) | true | 1035.98 | 1985.64 | 0.207545 | 0.184159 | 2717.35 | 3.81724 | 14.9907 | 3.02596 | 0.00726704 | 160 | 8794.2ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1719.44 | 1423.21 | 0.124108 | 0.275682 | 998.367 | 2.35301 | 6.02338 | 0.735386 | 0.00428926 | 320 | 8730.47ms | 2566 |
| Glaze | 2(Loss) | true | 960.957 | 2488 | 0.227021 | 0.236076 | 156006 | 4.03879 | 8.13005 | 0.936979 | 0.00558909 | 4890 | 8865.7ms | 2507 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2220.53 | 1102.05 | 0.270649 | 0.0339184 | 43503.4 | 1.86519 | 5.83788 | 0.691738 | 0.00234305 | 4890 | 8697.39ms | 2566 |
| Glaze | 2(Loss) | true | 1090.95 | 2191.55 | 0.270449 | 0.00207147 | 171784 | 3.57636 | 7.26646 | 0.734347 | 0.00320428 | 4890 | 8798.81ms | 2507 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1783.7 | 651.75 | 0.249638 | 0.0632511 | 423.547 | 2.49239 | 5.73093 | 1.05989 | 0.00902379 | 160 | 8589.16ms | 1219 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1710.53 | 679.631 | 0.13416 | 0.524633 | 532.077 | 2.58147 | 6.74651 | 1.27154 | 0.00992489 | 640 | 8643.69ms | 1219 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1702.01 | 683.031 | 0.430927 | 0.247362 | 1386.14 | 2.59378 | 6.68417 | 1.16325 | 0.00991079 | 160 | 8647.07ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 1386.89 | 838.225 | 0.3039 | 0.183583 | 259.563 | 3.0848 | 8.19934 | 1.40197 | 0.0113413 | 40 | 8647.98ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 2335.89 | 497.682 | 0.477146 | 0.173404 | 27575 | 1.99319 | 5.59311 | 1.00246 | 0.00658507 | 4890 | 8642.86ms | 1219 |
| Jsonifier | 2(Loss) | true | 2193.32 | 530.032 | 0.139336 | 0.249508 | 698.142 | 2.10456 | 5.54635 | 1.01395 | 0.00490925 | 1280 | 8578.12ms | 1219 |
| Jsonifier (two-stage) | 3(Loss) | true | 2000.61 | 581.087 | 0.195568 | 0.099928 | 413.265 | 2.27395 | 6.49713 | 1.11731 | 0.00574754 | 320 | 8621.81ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 1881.31 | 617.936 | 0.193985 | 0.247943 | 919.612 | 2.38324 | 7.03035 | 1.11239 | 0.00643842 | 640 | 8624.94ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2777.71 | 740.565 | 0.458099 | 0.147726 | 56280.1 | 1.55897 | 4.05749 | 0.656468 | 0.0051121 | 4890 | 8645.12ms | 2157 |
| Jsonifier | 2(Loss) | true | 2728.31 | 753.975 | 0.459633 | 0.0962496 | 960.784 | 1.5919 | 4.04497 | 0.738062 | 0.00556328 | 80 | 8670.03ms | 2157 |
| Glaze | 3(Loss) | true | 2407.41 | 854.475 | 0.359592 | 0.182041 | 377.64 | 1.75068 | 5.02874 | 0.961984 | 0.00610802 | 40 | 8674.97ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 2252.65 | 913.181 | 0.390008 | 0.181701 | 2029.46 | 1.871 | 4.95874 | 0.817803 | 0.00635431 | 160 | 8702.88ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1(Tie) | true | 3246.2 | 633.688 | 0.469802 | 0.181149 | 1418.08 | 1.37698 | 4.37923 | 0.809921 | 0.00359585 | 160 | 8659.56ms | 2157 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3206.33 | 641.567 | 0.472931 | 0.0986193 | 276.185 | 1.38975 | 3.9388 | 0.7121 | 0.0032607 | 30 | 8642.69ms | 2157 |
| Jsonifier (two-stage) | 3(Loss) | true | 3135.11 | 656.141 | 0.457851 | 1.22311 | 44131.7 | 1.41112 | 3.95179 | 0.630506 | 0.00327824 | 4890 | 8673.22ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 3000.96 | 685.473 | 0.424992 | 0.626013 | 21726.2 | 1.47059 | 4.29812 | 0.654154 | 0.00393939 | 2560 | 8664.46ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1716.96 | 1916.28 | 0.337575 | 0.179925 | 1673.85 | 2.30554 | 6.12522 | 1.17246 | 0.00365942 | 40 | 8778.42ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1568.39 | 2097.81 | 0.346781 | 0.0173472 | 258791 | 2.48289 | 6.96812 | 1.27333 | 0.00377357 | 4890 | 8814.16ms | 3450 |
| Glaze | 3(Loss) | true | 1274.4 | 2581.75 | 0.216309 | 0.141075 | 152506 | 3.03911 | 10.9983 | 2.06493 | 0.00497851 | 4890 | 8854.79ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 1225.87 | 2683.95 | 0.265473 | 0.0640217 | 248255 | 3.1554 | 8.62754 | 1.57015 | 0.00851362 | 4890 | 8807.97ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2018.66 | 1629.88 | 0.24899 | 0.14016 | 2635.09 | 1.98972 | 5.35507 | 0.963478 | 0.0035308 | 160 | 8775.91ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 1844.71 | 1783.58 | 0.344511 | 0.01916 | 1510.25 | 2.16886 | 6.25333 | 1.07797 | 0.00352174 | 40 | 8763.05ms | 3450 |
| Glaze | 3(Loss) | true | 1523.64 | 2159.41 | 0.289588 | 0.0497697 | 191224 | 2.55747 | 9.58058 | 1.7029 | 0.00466856 | 4890 | 8854.74ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 1474.75 | 2231 | 0.639998 | 0.161103 | 6116.14 | 2.6625 | 7.17913 | 1.20319 | 0.00943961 | 30 | 8817.67ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6565.13 | 501.159 | 0.0948245 | 0.398107 | 144.535 | 0.711003 | 1.32522 | 0.217101 | 0.002899 | 640 | 8637.64ms | 3450 |
| Glaze | 2(Loss) | true | 2709.73 | 1214.21 | 0.189258 | 0.103363 | 25822.8 | 1.51498 | 3.52696 | 0.562899 | 0.00346652 | 4890 | 8720.04ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8880.67 | 370.488 | 0.425119 | 0.0202395 | 396.906 | 0.566598 | 1.22899 | 0.194203 | 0.00144928 | 160 | 8622.93ms | 3450 |
| Glaze | 2(Loss) | true | 3517.55 | 935.359 | 0.469074 | 0.0370709 | 12320.3 | 1.2038 | 2.92783 | 0.428116 | 0.00174004 | 640 | 8661.64ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1946.99 | 2116.51 | 0.280434 | 0.0939615 | 172270 | 2.0088 | 5.85767 | 1.09003 | 0.00302428 | 4890 | 8758.41ms | 4321 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1940.47 | 2123.62 | 0.197938 | 0.0659685 | 1413.53 | 2.03374 | 6.10322 | 1.09419 | 0.00280317 | 80 | 8799.28ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 1542.31 | 2671.86 | 0.197984 | 0.235613 | 136835 | 2.51227 | 7.05509 | 1.26684 | 0.00682173 | 4890 | 8864.47ms | 4321 |
| Glaze | 4(Loss) | true | 1362.22 | 3025.08 | 0.2023 | 0.135677 | 183136 | 2.81922 | 10.4913 | 1.99352 | 0.0042764 | 4890 | 8907.47ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2221.18 | 1855.24 | 0.314287 | 0.338959 | 166250 | 1.77381 | 5.28697 | 0.934044 | 0.00301826 | 4890 | 8746.56ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 2162.77 | 1905.35 | 0.344306 | 0.00405024 | 210449 | 1.81942 | 5.53252 | 0.938209 | 0.00279654 | 4890 | 8800.92ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 1891.51 | 2178.59 | 0.199454 | 0.00387307 | 6042.05 | 2.08115 | 5.89863 | 0.973849 | 0.00697755 | 320 | 8802.48ms | 4321 |
| Glaze | 4(Loss) | true | 1601.5 | 2573.11 | 0.289089 | 0.185309 | 35412.9 | 2.43748 | 9.36523 | 1.70679 | 0.00424272 | 640 | 8909.21ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7090.63 | 625.953 | 0.32441 | 0.27023 | 10556.3 | 0.632361 | 1.41276 | 0.234852 | 0.00214919 | 2560 | 8640.33ms | 4654 |
| Glaze | 2(Loss) | true | 2274.83 | 1951.09 | 0.380097 | 0.336635 | 140794 | 1.74113 | 3.67641 | 0.594757 | 0.00278171 | 2560 | 8768.5ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9307.42 | 476.867 | 0.190168 | 0.223183 | 24.6713 | 0.507477 | 1.30748 | 0.210357 | 0.00107434 | 30 | 8600.62ms | 4654 |
| Glaze | 2(Loss) | true | 2844.74 | 1560.21 | 0.419396 | 0.453453 | 209375 | 1.40258 | 3.23099 | 0.493556 | 0.00152166 | 4890 | 8738.1ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4308.15 | 763.709 | 0.738956 | 0.392196 | 81533 | 0.996018 | 2.08087 | 0.46145 | 0.0035026 | 2560 | 8692.13ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 4033.99 | 815.612 | 0.179135 | 0.516863 | 170.772 | 1.0659 | 2.55565 | 0.415072 | 0.00347826 | 80 | 8635.47ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 3765.79 | 873.701 | 0.497862 | 0.204346 | 92523.5 | 1.11725 | 2.81943 | 0.455364 | 0.00406781 | 4890 | 8705.73ms | 3450 |
| Glaze | 4(Loss) | true | 2206.3 | 1491.27 | 0.262879 | 0.143923 | 75150.5 | 1.82035 | 5.96783 | 1.0258 | 0.00406882 | 4890 | 8696.4ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4892.22 | 672.532 | 0.238466 | 0.372531 | 3292.23 | 0.898244 | 1.94551 | 0.425217 | 0.00260666 | 1280 | 8743.25ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 4570.48 | 719.875 | 0.310108 | 0.522482 | 199.343 | 0.954116 | 2.41942 | 0.378841 | 0.0026087 | 40 | 8668.98ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 4426.49 | 743.293 | 0.363298 | 1.16816 | 35657.8 | 0.981076 | 2.55943 | 0.397393 | 0.00319807 | 4890 | 8668.79ms | 3450 |
| Glaze | 4(Loss) | true | 2395.73 | 1373.35 | 0.239847 | 0.186023 | 868.003 | 1.69662 | 5.67391 | 0.962029 | 0.0032029 | 80 | 8745.5ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 4626.76 | 890.65 | 0.292634 | 0.0468042 | 271.721 | 0.920418 | 2.25596 | 0.34043 | 0.00277713 | 40 | 8693.51ms | 4321 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 4625.63 | 890.869 | 0.258911 | 0.424839 | 851.234 | 0.915347 | 2.29877 | 0.462393 | 0.00254571 | 160 | 8697.31ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 4470.07 | 921.87 | 0.389328 | 0.0781547 | 32977 | 0.942952 | 2.41774 | 0.376767 | 0.00328682 | 2560 | 8667.42ms | 4321 |
| Glaze | 4(Loss) | true | 2544.53 | 1619.48 | 0.506983 | 0.25296 | 86287.6 | 1.56682 | 5.76765 | 1.03263 | 0.00313042 | 1280 | 8774.83ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1(Win) | true | 5225.5 | 788.6 | 0.21548 | 0.318026 | 231.003 | 0.82929 | 2.21014 | 0.330479 | 0.0025891 | 80 | 8683ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 5154.9 | 799.4 | 0.208304 | 0.0958134 | 110.913 | 0.835061 | 2.14719 | 0.311502 | 0.00208285 | 40 | 8626.72ms | 4321 |
| Jsonifier | 3(Loss) | true | 5031.86 | 818.947 | 0.29003 | 0.2812 | 3610.57 | 0.853164 | 2.18838 | 0.433464 | 0.00185142 | 640 | 8644.17ms | 4321 |
| Glaze | 4(Loss) | true | 2706.59 | 1522.52 | 0.617929 | 0.000821001 | 28323.8 | 1.48055 | 5.59107 | 0.993289 | 0.00241481 | 320 | 8762.16ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 1257.61 | 2190.8 | 0.217316 | 0.155034 | 110840 | 3.10965 | 8.61683 | 1.49291 | 0.00486749 | 4890 | 8837.55ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 1232.87 | 2234.75 | 0.264065 | 0.106763 | 1392.96 | 3.18669 | 6.30841 | 1.14884 | 0.0051748 | 40 | 8833.54ms | 2889 |
| Jsonifier | 3(Loss) | true | 1211.61 | 2273.96 | 0.245387 | 0.271492 | 152257 | 3.21742 | 5.5611 | 1.03842 | 0.00554129 | 4890 | 8827.53ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 1082.35 | 2545.53 | 0.241472 | 0.32609 | 184757 | 3.57601 | 7.52683 | 1.25165 | 0.0152206 | 4890 | 8843.78ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1(Win) | true | 1403.95 | 1962.44 | 0.249763 | 0.302194 | 3843.87 | 2.80935 | 8.04811 | 1.34683 | 0.00413422 | 160 | 8802.63ms | 2889 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 1373.35 | 2006.17 | 0.40208 | 0.0265776 | 1952.01 | 2.8791 | 5.72655 | 0.998962 | 0.00440752 | 30 | 8787.21ms | 2889 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 1362.26 | 2022.49 | 0.145142 | 0.0448286 | 1378.73 | 2.89887 | 4.95639 | 0.883351 | 0.00480054 | 160 | 8788.45ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 1147.84 | 2400.31 | 0.238974 | 0.100332 | 160897 | 3.37583 | 7.04086 | 1.12911 | 0.0154758 | 4890 | 8868.28ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4356.62 | 648.608 | 0.384213 | 0.0884906 | 30368.1 | 1.01709 | 1.48566 | 0.231524 | 0.00337675 | 4890 | 8636.82ms | 2963 |
| Glaze | 2(Loss) | true | 2441.69 | 1157.29 | 0.583482 | 0.540565 | 116729 | 1.67148 | 3.15525 | 0.482957 | 0.00356981 | 2560 | 8728.26ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5741.25 | 492.181 | 0.234753 | 0.0165054 | 213.596 | 0.817986 | 1.31826 | 0.193048 | 0.00168748 | 160 | 8620.44ms | 2963 |
| Glaze | 2(Loss) | true | 3080.37 | 917.336 | 0.30879 | 0.144203 | 39236.7 | 1.37229 | 2.69896 | 0.379347 | 0.0016921 | 4890 | 8685.91ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1561.9 | 2325.11 | 0.361167 | 0.202854 | 180526 | 2.49227 | 4.88918 | 0.900473 | 0.00421225 | 2560 | 8888.24ms | 3808 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1545.7 | 2349.48 | 0.396251 | 0.143891 | 221882 | 2.51506 | 5.21876 | 0.920171 | 0.00387107 | 2560 | 8835.21ms | 3808 |
| Glaze | 3(Loss) | true | 1452.84 | 2499.65 | 0.294481 | 0.24428 | 138712 | 2.66485 | 8.27601 | 1.4979 | 0.00370683 | 2560 | 8853.68ms | 3808 |
| simdjson (ondemand) | 4(Loss) | true | 1395.6 | 2602.18 | 0.193698 | 0.035976 | 124232 | 2.78566 | 5.91071 | 0.966124 | 0.0116146 | 4890 | 8820.21ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 1754.24 | 2070.19 | 0.431616 | 0.29008 | 102194 | 2.2328 | 4.43041 | 0.782826 | 0.00367791 | 1280 | 8847.52ms | 3808 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 1749.22 | 2076.12 | 0.360046 | 0.094457 | 143040 | 2.24441 | 4.75789 | 0.802524 | 0.00290055 | 2560 | 8804.17ms | 3808 |
| Glaze | 3(Loss) | true | 1614.53 | 2249.32 | 0.333254 | 0.685598 | 143844 | 2.40814 | 7.75919 | 1.36922 | 0.00291245 | 2560 | 8861.81ms | 3808 |
| simdjson (ondemand) | 4(Loss) | true | 1478.33 | 2456.56 | 0.595308 | 0.119721 | 273746 | 2.60874 | 5.54202 | 0.873163 | 0.011657 | 1280 | 8822.38ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5248.83 | 781.279 | 0.38521 | 0.0551137 | 44291 | 0.820355 | 1.3807 | 0.232792 | 0.00232863 | 4890 | 8658.72ms | 4300 |
| Glaze | 2(Loss) | true | 1861.83 | 2202.56 | 0.308743 | 0.0359653 | 226130 | 2.09818 | 3.8514 | 0.640001 | 0.00280554 | 4890 | 8815.48ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6477.35 | 633.099 | 0.498294 | 0.102913 | 48665.7 | 0.688912 | 1.26419 | 0.205583 | 0.00116636 | 4890 | 8638.63ms | 4300 |
| Glaze | 2(Loss) | true | 2118.82 | 1935.41 | 0.601277 | 0.449025 | 86671.6 | 1.87685 | 3.17465 | 0.490465 | 0.00144113 | 640 | 8755.28ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4030.3 | 683.612 | 0.202671 | 0.0713632 | 307.132 | 1.0944 | 1.95535 | 0.426445 | 0.00485462 | 160 | 8627.99ms | 2889 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 3615.79 | 761.981 | 0.575855 | 0.197285 | 3080.6 | 1.19981 | 2.25372 | 0.293181 | 0.0051986 | 160 | 8667.44ms | 2889 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 3590.31 | 767.389 | 0.334825 | 0.144456 | 32283.2 | 1.20319 | 2.47629 | 0.393908 | 0.00538026 | 4890 | 8650.61ms | 2889 |
| Glaze | 4(Loss) | true | 2079.1 | 1325.17 | 0.219337 | 0.0942383 | 675.868 | 1.96015 | 6.46729 | 1.21322 | 0.00449117 | 80 | 8668.49ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4342.78 | 634.424 | 0.578524 | 0.396682 | 65873.6 | 1.01808 | 1.88127 | 0.408446 | 0.00381356 | 4890 | 8582.5ms | 2889 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 4023.09 | 684.837 | 0.570694 | 0.103931 | 2444 | 1.09446 | 2.40048 | 0.376255 | 0.00416018 | 160 | 8620.75ms | 2889 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 4010.58 | 686.975 | 0.270802 | 0.224919 | 138.435 | 1.09701 | 2.17861 | 0.275182 | 0.00415369 | 40 | 8677.71ms | 2889 |
| Glaze | 4(Loss) | true | 2147.06 | 1283.22 | 0.137305 | 0.138132 | 248.354 | 1.9039 | 6.39183 | 1.19592 | 0.00380322 | 80 | 8676.76ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4765.87 | 762 | 0.411981 | 0.383476 | 295.655 | 0.9085 | 1.90362 | 0.382353 | 0.00366772 | 30 | 8686.22ms | 3808 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 4380.03 | 829.125 | 0.292518 | 0.0693022 | 235.292 | 0.978788 | 1.9333 | 0.23188 | 0.00378151 | 40 | 8652.31ms | 3808 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 4314.46 | 841.725 | 0.725545 | 0.323904 | 95479.4 | 0.975725 | 2.07904 | 0.315389 | 0.00398483 | 2560 | 8719.84ms | 3808 |
| Glaze | 4(Loss) | true | 2569.9 | 1413.12 | 0.274765 | 0.390625 | 603.035 | 1.57577 | 6.14942 | 1.198 | 0.00315126 | 40 | 8726.97ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5107.54 | 711.025 | 0.656616 | 0.106767 | 871.871 | 0.851983 | 1.8448 | 0.368697 | 0.00288866 | 40 | 8660.26ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 4822.59 | 753.038 | 0.188874 | 0.522276 | 161.834 | 0.901694 | 2.02153 | 0.301996 | 0.00344997 | 80 | 8697.67ms | 3808 |
| Jsonifier (two-stage) | 3(Loss) | true | 4731.02 | 767.612 | 0.235534 | 0.102486 | 261.506 | 0.913478 | 1.87631 | 0.218225 | 0.00309217 | 80 | 8689.75ms | 3808 |
| Glaze | 4(Loss) | true | 2641.05 | 1375.06 | 0.1455 | 0.0532079 | 640.456 | 1.53902 | 6.09191 | 1.18487 | 0.00262113 | 160 | 8717.69ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2068.68 | 2100.81 | 0.519967 | 0.182069 | 305468 | 1.87913 | 4.88326 | 0.95699 | 0.00394954 | 2560 | 8829.13ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 1706.81 | 2546.21 | 0.266027 | 0.423871 | 224362 | 2.26597 | 6.26904 | 1.13935 | 0.00372586 | 4890 | 8830.8ms | 4557 |
| Glaze | 3(Loss) | true | 1517.67 | 2863.53 | 0.231752 | 0.0665343 | 215358 | 2.52961 | 9.18587 | 1.69476 | 0.0048202 | 4890 | 8855.21ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 1492.79 | 2911.26 | 0.186063 | 0.00300548 | 2347.31 | 2.60254 | 6.08514 | 1.11126 | 0.0114878 | 80 | 8888.94ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2915.19 | 1490.78 | 0.552976 | 0.0205472 | 86985.8 | 1.37264 | 3.57275 | 0.648234 | 0.00247576 | 1280 | 8805.68ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 2289.42 | 1898.25 | 0.362527 | 0.0710676 | 1894.29 | 1.73236 | 4.96116 | 0.832346 | 0.00281435 | 40 | 8814.46ms | 4557 |
| Glaze | 3(Loss) | true | 1917.06 | 2266.96 | 0.213092 | 0.162098 | 3733.7 | 2.0388 | 7.80777 | 1.37349 | 0.00446154 | 160 | 8876.78ms | 4557 |
| simdjson (ondemand) | 4(Loss) | true | 1550.83 | 2802.31 | 0.489872 | 0.0462874 | 921522 | 2.47186 | 5.54181 | 0.965329 | 0.0103546 | 4890 | 8895.47ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7987.47 | 566.297 | 0.18757 | 0.00165546 | 361.05 | 0.580077 | 1.04491 | 0.175839 | 0.00210837 | 320 | 8629.44ms | 4743 |
| Glaze | 2(Loss) | true | 3513.81 | 1287.29 | 0.668458 | 0.146411 | 5923.65 | 1.1644 | 3.18849 | 0.531942 | 0.00256431 | 80 | 8696.62ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10760.7 | 420.353 | 0.122591 | 0.104713 | 84.9752 | 0.454262 | 0.937171 | 0.150538 | 0.00105616 | 320 | 8625.81ms | 4743 |
| Glaze | 2(Loss) | true | 4660.03 | 970.654 | 0.551506 | 0.240307 | 73361.7 | 0.89742 | 2.58824 | 0.401645 | 0.00126725 | 2560 | 8661.07ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2289.41 | 2212.76 | 0.331747 | 0.108961 | 137950 | 1.70879 | 4.94974 | 0.941642 | 0.00267055 | 2560 | 8808.46ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 1992.39 | 2542.63 | 0.225358 | 0.153149 | 984.999 | 1.96206 | 5.81683 | 1.03219 | 0.00311872 | 30 | 8878.25ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 1651.37 | 3067.71 | 0.24211 | 0.426428 | 269751 | 2.30981 | 5.33377 | 0.962727 | 0.0093949 | 4890 | 8939.95ms | 5312 |
| Glaze | 4(Loss) | true | 1586.17 | 3193.8 | 0.313877 | 0.153658 | 4019.7 | 2.43716 | 8.96668 | 1.6683 | 0.00472986 | 40 | 8936.82ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3092.92 | 1637.91 | 0.288116 | 0.466049 | 57010.3 | 1.29468 | 3.82888 | 0.678276 | 0.00212285 | 2560 | 8787.83ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 2460.69 | 2058.74 | 0.948631 | 0.103188 | 244105 | 1.58015 | 4.69447 | 0.768827 | 0.0022611 | 640 | 8888.79ms | 5312 |
| Glaze | 3(Loss) | true | 1940.19 | 2611.04 | 0.130685 | 0.264 | 1862.93 | 2.01079 | 7.83754 | 1.40399 | 0.00393096 | 160 | 8884ms | 5312 |
| simdjson (ondemand) | 4(Loss) | true | 1835.92 | 2759.33 | 0.380513 | 0.0725338 | 3307.26 | 2.09504 | 4.88611 | 0.84488 | 0.00916792 | 30 | 8958.2ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7959.73 | 702.7 | 0.0946544 | 0.356938 | 566.281 | 0.550803 | 1.12089 | 0.193521 | 0.00170476 | 1280 | 8724.93ms | 5865 |
| Glaze | 2(Loss) | true | 2953.55 | 1893.76 | 0.332244 | 0.0203554 | 193585 | 1.32438 | 3.44024 | 0.579711 | 0.00221134 | 4890 | 8832.28ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10319.7 | 542 | 0.291924 | 1.08797 | 75.1034 | 0.44087 | 1.03461 | 0.173061 | 0.000852515 | 30 | 8686.12ms | 5865 |
| Glaze | 2(Loss) | true | 3019.11 | 1852.63 | 0.337493 | 0.0674962 | 191169 | 1.29862 | 2.96027 | 0.476556 | 0.00134955 | 4890 | 8826.51ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4764.77 | 912.089 | 0.46122 | 0.017648 | 11325.9 | 0.881865 | 1.73842 | 0.321264 | 0.00331015 | 640 | 8774.95ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 4693.87 | 925.866 | 0.316711 | 0.880658 | 42046.7 | 0.896577 | 1.95194 | 0.298881 | 0.00328715 | 4890 | 8701.8ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 4122.43 | 1054.21 | 0.467657 | 0.275027 | 62222.3 | 0.999262 | 2.079 | 0.326531 | 0.00422196 | 2560 | 8699.17ms | 4557 |
| Glaze | 4(Loss) | true | 3408.5 | 1275.02 | 0.184275 | 0.192278 | 1766.5 | 1.18724 | 3.63441 | 0.601712 | 0.0035968 | 320 | 8776.8ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 5461.01 | 795.804 | 0.399205 | 0.182317 | 49353 | 0.780868 | 1.64823 | 0.298442 | 0.00227004 | 4890 | 8710.07ms | 4557 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 5396.58 | 805.305 | 0.5214 | 0.0150181 | 86212.7 | 0.78938 | 1.86175 | 0.276059 | 0.00219452 | 4890 | 8658.57ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 4601.62 | 944.427 | 0.367834 | 0.511008 | 30894.5 | 0.909982 | 1.98859 | 0.303709 | 0.00334204 | 2560 | 8736.69ms | 4557 |
| Glaze | 4(Loss) | true | 3641.15 | 1193.55 | 0.349685 | 0.173501 | 85181.3 | 1.11625 | 3.54378 | 0.578891 | 0.00266603 | 4890 | 8771.82ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5109.57 | 991.457 | 0.450045 | 0.483206 | 97357.4 | 0.808785 | 1.8895 | 0.348458 | 0.00285941 | 4890 | 8766.68ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 4940.21 | 1025.45 | 0.415354 | 0.241653 | 88710 | 0.834751 | 1.87124 | 0.271085 | 0.00290141 | 4890 | 8797ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 4639.64 | 1091.88 | 0.347873 | 0.199804 | 70550.2 | 0.883969 | 1.89703 | 0.289533 | 0.00379686 | 4890 | 8759.15ms | 5312 |
| Glaze | 4(Loss) | true | 3474.63 | 1457.97 | 0.309666 | 0.533822 | 815.358 | 1.15214 | 3.9759 | 0.687123 | 0.00308264 | 40 | 8761.84ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 5834.97 | 868.2 | 0.321559 | 0.14996 | 233.821 | 0.724473 | 1.79386 | 0.251506 | 0.00188253 | 30 | 8732.69ms | 5312 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 5784.78 | 875.732 | 0.762126 | 0.167881 | 114034 | 0.724642 | 1.81213 | 0.32888 | 0.00208953 | 2560 | 8735.24ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 5194.89 | 975.173 | 0.319224 | 0.209701 | 47387.5 | 0.803626 | 1.81947 | 0.269955 | 0.00306618 | 4890 | 8704.05ms | 5312 |
| Glaze | 4(Loss) | true | 3714.21 | 1363.93 | 0.372849 | 0.337555 | 126461 | 1.07599 | 3.89816 | 0.667546 | 0.00217965 | 4890 | 8808.61ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18313.6 | 24313.9 | 0.14649 | 0.216033 | 3.24763e+06 | 0.200134 | 0.594396 | 0.0590291 | 0.00013564 | 2560 | 5700.36ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 16723.1 | 26626.4 | 0.130617 | 0.200889 | 3.09647e+06 | 0.219064 | 0.56696 | 0.0439361 | 0.000398484 | 2560 | 5837.2ms | 466906 |
| Glaze | 3(Loss) | true | 1926.62 | 231118 | 0.0976781 | 0.0270183 | 3.26168e+07 | 1.89717 | 7.79244 | 1.51077 | 0.00298322 | 640 | 8202.04ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18867.6 | 23600.1 | 0.175924 | 0.52939 | 2.20642e+06 | 0.195439 | 0.593261 | 0.0587742 | 0.000129345 | 1280 | 5682.82ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 16818.6 | 26475.2 | 0.181136 | 0.0788091 | 2.94374e+06 | 0.218339 | 0.565891 | 0.0436962 | 0.000390471 | 1280 | 5792.06ms | 466906 |
| Glaze | 3(Loss) | true | 1908.59 | 233302 | 0.0984315 | 0.274749 | 6.75015e+07 | 1.90865 | 7.79132 | 1.51052 | 0.00298499 | 1280 | 8254.27ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3747.17 | 178002 | 0.0684905 | 0.033291 | 1.90249e+07 | 0.974079 | 3.58336 | 0.62284 | 0.00173802 | 1280 | 6790.83ms | 699405 |
| Glaze | 2(Loss) | true | 2584.77 | 258052 | 0.0940336 | 0.149094 | 7.53683e+07 | 1.4173 | 5.20804 | 1.16682 | 0.00342783 | 1280 | 8842.99ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 1897.87 | 385566 | 0.252282 | 0.0608892 | 1.51387e+08 | 1.90773 | 6.69825 | 1.08813 | 0.00332116 | 160 | 6318.14ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3806.32 | 175236 | 0.200271 | 0.0553606 | 3.94124e+07 | 0.95973 | 3.58287 | 0.622735 | 0.00176407 | 320 | 6758.17ms | 699405 |
| Glaze | 2(Loss) | true | 2589.15 | 257616 | 0.105235 | 0.016944 | 4.70378e+07 | 1.40913 | 5.20755 | 1.16671 | 0.00338516 | 640 | 8877.82ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 1846.69 | 396251 | 0.149931 | 0.0308122 | 2.25893e+08 | 1.96065 | 6.69921 | 1.08841 | 0.00372683 | 640 | 6443.53ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4503.07 | 133744 | 0.162045 | 0.0473406 | 3.00607e+07 | 0.811396 | 3.03145 | 0.308879 | 0.00037852 | 640 | 5634.06ms | 631514 |
| Glaze | 2(Loss) | true | 1983.91 | 303572 | 0.0566622 | 0.173987 | 3.78723e+07 | 1.8485 | 8.30514 | 1.51054 | 0.00262137 | 1280 | 9997.42ms | 631514 |
