# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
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
* **simdjson (reflection):** Not in this run, since this toolchain does not support P2996 static reflection yet.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. On the Sparse tests that means skipping unwanted values straight from the bytes vs. walking the structural index.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3156.39 | 0.904357 | 32.01ms | 905 | 320 | 1956.8 | 273.438 | 0.574713 | 0.702065 | 1(Win) | true |
| Glaze | 2876.92 | 0.417975 | 33.5196ms | 905 | 160 | 251.572 | 300 | 0.41841 | 0.782017 | 2(Loss) | true |
| simdjson (ondemand) | 414.38 | 0.101417 | 241.827ms | 905 | 320 | 1427.8 | 2082.81 | 0.0150015 | 5.90162 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 827.89 | 0.265495 | 110.537ms | 905 | 320 | 2451.41 | 1042.5 | 0.481928 | 2.90498 | 1(Win) | true |
| Glaze | 85.3437 | 0.764434 | 1123.66ms | 905 | 2560 | 1.52994e+07 | 10112.9 | 0.691133 | 28.9216 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2079.7 | 0.96804 | 55.7549ms | 905 | 80 | 1291.14 | 415 | 0 | 1.125 | 1(Win) | true |
| Glaze | 550.957 | 0.324902 | 168.872ms | 905 | 4890 | 126671 | 1566.5 | 0.0909875 | 4.41449 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1004.86 | 0.0898357 | 176.896ms | 1811 | 640 | 1525.82 | 1718.75 | 0.163369 | 2.42616 | 1(Win) | true |
| Glaze | 527.801 | 0.349929 | 329.731ms | 1811 | 2560 | 335659 | 3272.27 | 0.00955087 | 4.651 | 2(Loss) | true |
| simdjson (ondemand) | 390.306 | 0.110097 | 467.236ms | 1811 | 80 | 1898.73 | 4425 | 0 | 6.31133 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 503.457 | 0.198993 | 382.795ms | 1997 | 4890 | 277087 | 3782.82 | 0.0860355 | 4.88355 | 1(Win) | true |
| Glaze | 131.135 | 0.363134 | 1336.79ms | 1798 | 2560 | 5.77184e+06 | 13075.9 | 1.13112 | 18.8362 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 900.467 | 0.189946 | 227.378ms | 1997 | 80 | 1291.14 | 2115 | 0 | 2.71711 | 1(Win) | true |
| Glaze | 396.006 | 0.119072 | 460.566ms | 1798 | 80 | 2126.58 | 4330 | 0.345224 | 6.21421 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1688.21 | 0.262991 | 78.3295ms | 1313 | 640 | 2435.23 | 741.719 | 0.105219 | 1.41443 | 1(Win) | true |
| Glaze | 465.33 | 0.0661774 | 274.278ms | 1313 | 320 | 1014.79 | 2690.94 | 0.104627 | 5.23807 | 2(Loss) | true |
| simdjson (ondemand) | 344.004 | 0.249922 | 393.546ms | 1313 | 30 | 2482.76 | 3640 | 0 | 7.1788 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 552.894 | 0.455703 | 229.657ms | 1313 | 2560 | 272678 | 2264.77 | 0.316358 | 4.41577 | 1(Win) | true |
| Glaze | 132.786 | 0.0763953 | 990.336ms | 1313 | 80 | 4151.9 | 9430 | 0.372539 | 18.5688 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1444.61 | 0.380142 | 99.1087ms | 1313 | 4890 | 53092 | 866.789 | 0.0351987 | 1.66103 | 1(Win) | true |
| Glaze | 753.471 | 0.163632 | 179.978ms | 1313 | 320 | 2366.38 | 1661.88 | 0.187688 | 3.23696 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 768.225 | 0.143335 | 522.686ms | 4215 | 40 | 2250 | 5232.5 | 0.175495 | 3.20835 | 1(Win) | true |
| Glaze | 650.127 | 0.242667 | 625.219ms | 4215 | 2560 | 576315 | 6183.01 | 0.801778 | 3.79252 | 2(Loss) | true |
| simdjson (ondemand) | 524.992 | 0.218896 | 822.948ms | 4215 | 2560 | 719126 | 7656.76 | 0.428232 | 4.7 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1221.8 | 0.182111 | 350.903ms | 4215 | 40 | 1435.9 | 3290 | 0.202224 | 2.00797 | 1(Win) | true |
| Jsonifier | 1149.59 | 0.167002 | 234.706ms | 4215 | 30 | 1022.99 | 3496.67 | 0.474383 | 2.14249 | 2(Loss) | true |
| simdjson (ondemand) | 557.873 | 0.241612 | 747.045ms | 4215 | 2560 | 775890 | 7205.47 | 0.479099 | 4.42052 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1069.57 | 0.365157 | 398.662ms | 4215 | 1280 | 241073 | 3758.28 | 0.963478 | 2.29762 | 1(Win) | true |
| Glaze | 371.723 | 0.725145 | 1108.97ms | 4215 | 4890 | 3.00687e+07 | 10813.8 | 0.449918 | 6.64109 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5153.51 | 0.576968 | 95.2165ms | 4215 | 80 | 1620.25 | 780 | 0 | 0.463301 | 1(Win) | true |
| Glaze | 1853.48 | 0.240457 | 229.478ms | 4215 | 80 | 2175.63 | 2168.75 | 0.289017 | 1.32167 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1596.97 | 0.331853 | 76.7488ms | 1213 | 320 | 1849.14 | 724.375 | 0.258176 | 1.49305 | 1(Win) | true |
| Glaze | 442.585 | 0.104488 | 267.315ms | 1213 | 160 | 1193.4 | 2613.75 | 0.143678 | 5.49546 | 2(Loss) | true |
| simdjson (ondemand) | 326.551 | 0.157002 | 359.605ms | 1213 | 80 | 2474.68 | 3542.5 | 0.140944 | 7.51773 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 532.286 | 0.302403 | 221.876ms | 1213 | 2560 | 110571 | 2173.28 | 0.16867 | 4.59556 | 1(Win) | true |
| Glaze | 122.069 | 0.165369 | 968.524ms | 1213 | 30 | 7367.82 | 9476.67 | 0 | 20.2369 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1563.91 | 0.370328 | 85.1026ms | 1213 | 320 | 2401.16 | 739.688 | 0.126904 | 1.52776 | 1(Win) | true |
| Glaze | 704.36 | 0.22238 | 176.008ms | 1213 | 4890 | 65227.8 | 1642.35 | 0.0647464 | 3.45828 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 875.325 | 0.993045 | 5161.24ms | 94653 | 320 | 3.35597e+08 | 103125 | 1.35788 | 2.82741 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 858.062 | 0.853902 | 5522.45ms | 94653 | 160 | 1.29112e+08 | 105200 | 0.159474 | 2.88454 | 1(Tie) | true |
| Glaze | 762.422 | 0.468688 | 6186.32ms | 94653 | 1280 | 3.94144e+08 | 118397 | 0.154564 | 3.24651 | 3(Loss) | true |
| simdjson (ondemand) | 746.732 | 0.593821 | 6395.78ms | 94653 | 1280 | 6.59569e+08 | 120884 | 0.370812 | 3.31471 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1384.23 | 0.213399 | 8549.1ms | 94653 | 640 | 1.23942e+07 | 65211.9 | 0.0943148 | 1.78786 | 1(Win) | true |
| Jsonifier (two-stage) | 1238.29 | 0.127285 | 9124.83ms | 94653 | 2560 | 2.20403e+07 | 72897.5 | 0.279261 | 1.99861 | 2(Loss) | true |
| simdjson (ondemand) | 1200.49 | 0.0925436 | 9468.47ms | 94653 | 2560 | 1.23961e+07 | 75192.7 | 0.598496 | 2.06163 | 3(Loss) | true |
| Glaze | 1134.25 | 0.412217 | 5199.29ms | 94653 | 80 | 8.60973e+06 | 79583.8 | 0.0990504 | 2.1821 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10741.9 | 0.106488 | 877.642ms | 94653 | 30 | 2402.3 | 8403.33 | 0.630666 | 0.230012 | 1(Win) | true |
| Glaze | 4868.97 | 0.363021 | 1794.26ms | 94653 | 4890 | 2.21496e+07 | 18539.5 | 0.930151 | 0.507705 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10843.4 | 0.169895 | 873.621ms | 94653 | 4890 | 978145 | 8324.68 | 0.094822 | 0.227551 | 1(Win) | true |
| Glaze | 5706.85 | 0.0446324 | 1660.32ms | 94653 | 40 | 1993.59 | 15817.5 | 0.0052687 | 0.433127 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1067.75 | 0.402051 | 5818.73ms | 124597 | 2560 | 5.12484e+08 | 111286 | 0.229839 | 2.31812 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1049.02 | 1.07632 | 6045.65ms | 124597 | 160 | 2.37822e+08 | 113272 | 2.32814 | 2.35957 | 1(Tie) | true |
| simdjson (ondemand) | 979.402 | 0.251458 | 6220.93ms | 124597 | 2560 | 2.38266e+08 | 121324 | 0.725217 | 2.52725 | 3(Loss) | true |
| Glaze | 894.512 | 0.76252 | 6966.02ms | 124597 | 640 | 6.56638e+08 | 132838 | 1.08173 | 2.76714 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1646.8 | 0.127555 | 9008.29ms | 124597 | 4890 | 4.14227e+07 | 72155 | 0.0415457 | 1.50286 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1483.27 | 0.260643 | 5091.44ms | 124597 | 320 | 1.39514e+07 | 80110 | 0.0233998 | 1.66865 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1482.08 | 0.0884603 | 5133.24ms | 124597 | 2560 | 1.28769e+07 | 80174.6 | 0.124427 | 1.66992 | 2(Tie) | true |
| Glaze | 1367.9 | 0.123093 | 5610.46ms | 124597 | 1280 | 1.46347e+07 | 86866.7 | 1.25188 | 1.80941 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10252.7 | 0.691606 | 1308.41ms | 136037 | 160 | 1.22539e+06 | 12653.8 | 0.866879 | 0.241062 | 1(Win) | true |
| Glaze | 3863.71 | 0.502913 | 3272.85ms | 136076 | 2560 | 7.30432e+07 | 33587.4 | 0.3841 | 0.640238 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10656.4 | 0.66698 | 1289.69ms | 136037 | 320 | 2.10994e+06 | 12174.4 | 0.123362 | 0.231839 | 1(Win) | true |
| Glaze | 4456.38 | 0.118002 | 3054.7ms | 136076 | 2560 | 3.02286e+06 | 29120.5 | 0.154693 | 0.555065 | 2(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1458.69 | 0.305195 | 6435.9ms | 94653 | 320 | 1.14143e+07 | 61883.1 | 0.163883 | 1.69649 | 1(Win) | true |
| Jsonifier (two-stage) | 1413.29 | 0.154954 | 6361.08ms | 94653 | 1280 | 1.25377e+07 | 63870.9 | 0.438047 | 1.75107 | 2(Loss) | true |
| Glaze | 1260.17 | 0.0852537 | 7149.6ms | 94653 | 4890 | 1.82366e+07 | 71631.5 | 0.0742894 | 1.96389 | 3(Loss) | true |
| simdjson (ondemand) | 1248.99 | 0.156322 | 7283.31ms | 94653 | 1280 | 1.63381e+07 | 72272.9 | 1.01426 | 1.98154 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1991.51 | 0.212764 | 5435.06ms | 94653 | 640 | 5.95221e+06 | 45326.4 | 0.132542 | 1.24245 | 1(Win) | true |
| Jsonifier (two-stage) | 1976.48 | 0.207086 | 5476.19ms | 94653 | 640 | 5.72488e+06 | 45671.1 | 0.0939946 | 1.25182 | 2(Loss) | true |
| Glaze | 1773.45 | 0.108057 | 5963.52ms | 94653 | 2560 | 7.74419e+06 | 50899.8 | 0.363393 | 1.3953 | 3(Loss) | true |
| simdjson (ondemand) | 1753.57 | 0.173559 | 6113.07ms | 94653 | 1280 | 1.02171e+07 | 51476.7 | 0.354568 | 1.41111 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1656.66 | 0.194909 | 7206ms | 124597 | 1280 | 2.50162e+07 | 71725.5 | 0.119958 | 1.49375 | 1(Win) | true |
| simdjson (ondemand) | 1614.29 | 0.158977 | 7581.1ms | 124597 | 1280 | 1.75279e+07 | 73608.1 | 0.200575 | 1.53306 | 2(Loss) | true |
| Jsonifier | 1600.86 | 0.210013 | 7555.4ms | 124597 | 640 | 1.55518e+07 | 74225.6 | 0.224905 | 1.54597 | 3(Loss) | true |
| Glaze | 1408.62 | 0.106996 | 8466.99ms | 124597 | 2560 | 2.08546e+07 | 84355.5 | 0.468093 | 1.75703 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2256.2 | 0.125484 | 6185.02ms | 124597 | 2560 | 1.11809e+07 | 52666 | 0.0144653 | 1.09673 | 1(Win) | true |
| simdjson (ondemand) | 2176.47 | 0.265887 | 6364.29ms | 124597 | 320 | 6.74302e+06 | 54595.3 | 0.0669252 | 1.13703 | 2(Loss) | true |
| Jsonifier | 2128 | 0.0913968 | 6582.78ms | 124597 | 4890 | 1.27363e+07 | 55838.7 | 0.239373 | 1.16288 | 3(Loss) | true |
| Glaze | 1741.5 | 0.328026 | 7499.52ms | 124597 | 160 | 8.01499e+06 | 68231.2 | 0.764247 | 1.42106 | 4(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 229.209 | 1.17975 | 6568.01ms | 2251027 | 40 | 4.88357e+11 | 9.36591e+06 | 1.08762 | 10.8014 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 227.234 | 0.695077 | 6647.81ms | 2251027 | 30 | 1.2936e+11 | 9.44729e+06 | 0.80586 | 10.8954 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 182.665 | 1.41157 | 8164.48ms | 2251027 | 30 | 8.25613e+11 | 1.17524e+07 | 2.05504 | 13.554 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 182.021 | 1.26094 | 8145.74ms | 2251027 | 30 | 6.63482e+11 | 1.1794e+07 | 1.33602 | 13.6016 | 1(Tie) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 257.314 | 0.5387 | 6376.46ms | 2251027 | 30 | 6.05969e+10 | 8.34291e+06 | 1.67329 | 9.62172 | 1(Win) | true |
| Jsonifier | 247.857 | 1.06631 | 6607.92ms | 2251027 | 40 | 3.41182e+11 | 8.66123e+06 | 1.54999 | 9.9889 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 202.673 | 0.142834 | 8003.59ms | 2251027 | 40 | 9.15574e+09 | 1.05922e+07 | 1.23425 | 12.2158 | 3(Tie) | true |
| Glaze STATISTICAL TIE DID NOT CONVERGE | 198.824 | 1.26135 | 8214.71ms | 2251027 | 30 | 5.56438e+11 | 1.07972e+07 | 2.7908 | 12.4523 | -(Tie) | false |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1054.29 | 0.177235 | 6005.67ms | 2090326 | 40 | 4.49225e+08 | 1.89083e+06 | 0.909341 | 2.34819 | 1(Win) | true |
| Glaze | 682.676 | 0.295373 | 9092.12ms | 2090234 | 40 | 2.97552e+09 | 2.91998e+06 | 0.0632538 | 3.62645 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1335.87 | 0.515074 | 9480.62ms | 2090326 | 320 | 1.89054e+10 | 1.49228e+06 | 0.0477268 | 1.8533 | 1(Win) | true |
| Glaze | 923.054 | 0.239349 | 6835.95ms | 2090234 | 80 | 2.13742e+09 | 2.15957e+06 | 0.20039 | 2.68215 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 527.649 | 1.07535 | 6723.93ms | 5373214 | 40 | 4.36252e+11 | 9.71156e+06 | 0.348331 | 4.69212 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 526.592 | 0.613999 | 6736.27ms | 5373214 | 40 | 1.42796e+11 | 9.73106e+06 | 0.932705 | 4.70152 | 1(Tie) | true |
| Glaze DID NOT CONVERGE | 444.216 | 0.382237 | 8229.03ms | 5373214 | 40 | 7.77688e+10 | 1.15356e+07 | 3.96448 | 5.57347 | -(Loss) | false |
| simdjson (ondemand) DID NOT CONVERGE | 425.164 | 0.918809 | 8201.02ms | 5373214 | 30 | 3.67898e+11 | 1.20525e+07 | 3.11531 | 5.82318 | -(Loss) | false |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 610.772 | 0.592615 | 6420.39ms | 5373214 | 30 | 7.41612e+10 | 8.38987e+06 | 0.70012 | 4.05351 | 1(Win) | true |
| Jsonifier | 545.146 | 0.779126 | 7044.23ms | 5373214 | 40 | 2.14545e+11 | 9.39987e+06 | 1.11585 | 4.54152 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 467.727 | 0.456232 | 8076.49ms | 5373214 | 30 | 7.49508e+10 | 1.09558e+07 | 0.225565 | 5.29323 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 460.767 | 1.39043 | 8428.39ms | 5373214 | 30 | 7.17342e+11 | 1.11212e+07 | 0.9899 | 5.37325 | 3(Tie) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2236.61 | 0.555203 | 8828.6ms | 6661989 | 160 | 3.97971e+10 | 2.84063e+06 | 1.49538 | 1.1069 | 1(Win) | true |
| Glaze | 1134.99 | 0.57539 | 8378.54ms | 6661897 | 80 | 8.29898e+10 | 5.59764e+06 | 2.02528 | 2.18113 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3746.28 | 0.120231 | 5393.34ms | 6661989 | 80 | 3.32609e+08 | 1.69592e+06 | 0.420708 | 0.660857 | 1(Win) | true |
| Glaze | 2642.04 | 0.140846 | 7796.04ms | 6661897 | 30 | 3.44132e+08 | 2.40469e+06 | 0.760657 | 0.937061 | 2(Loss) | true |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 44185.5 | 0.37555 | 4933.45ms | 2251027 | 640 | 2.13068e+07 | 48584.8 | 0.211094 | 0.0559871 | 1(Win) | true |
| Glaze | 21896 | 0.106824 | 5064.86ms | 2251027 | 2560 | 2.80805e+07 | 98042.8 | 0.169083 | 0.113027 | 2(Loss) | true |
| Jsonifier (two-stage) | 13931.8 | 0.30246 | 8085.67ms | 2251027 | 160 | 3.47538e+07 | 154089 | 0.573067 | 0.177645 | 3(Loss) | true |
| simdjson (ondemand) | 7900.16 | 0.144354 | 6920.72ms | 2251027 | 1280 | 1.96951e+08 | 271735 | 0.0406122 | 0.313327 | 4(Loss) | true |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 44826.8 | 0.28425 | 4895.94ms | 2251027 | 640 | 1.18595e+07 | 47889.8 | 0.161893 | 0.0551915 | 1(Win) | true |
| Glaze | 21987.4 | 0.200083 | 5121.9ms | 2251027 | 640 | 2.44237e+07 | 97635.2 | 1.17337 | 0.112564 | 2(Loss) | true |
| Jsonifier (two-stage) | 13941.4 | 0.318939 | 7993.91ms | 2251027 | 1280 | 3.08726e+08 | 153984 | 0.590224 | 0.17754 | 3(Loss) | true |
| simdjson (ondemand) | 7908.01 | 0.384694 | 6835.95ms | 2251027 | 40 | 4.36234e+07 | 271465 | 2.05323 | 0.313026 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 50599.8 | 0.162892 | 5306ms | 5373214 | 2560 | 6.96644e+07 | 101271 | 1.16353 | 0.048912 | 1(Win) | true |
| Glaze | 23478.2 | 0.192311 | 5639.73ms | 5373214 | 640 | 1.12753e+08 | 218258 | 0.0439754 | 0.105433 | 2(Loss) | true |
| Jsonifier (two-stage) | 18394.3 | 0.484724 | 7224.9ms | 5373214 | 40 | 7.2937e+07 | 278580 | 0.502405 | 0.134578 | 3(Loss) | true |
| simdjson (ondemand) | 11564.6 | 0.115017 | 5777.11ms | 5373214 | 640 | 1.6623e+08 | 443102 | 0.644785 | 0.214066 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 50684.5 | 0.304112 | 5118.74ms | 5373214 | 320 | 3.02507e+07 | 101102 | 0.580741 | 0.0488318 | 1(Win) | true |
| Glaze | 23392.2 | 0.622287 | 5691.37ms | 5373214 | 30 | 5.5748e+07 | 219060 | 2.13857 | 0.105827 | 2(Loss) | true |
| Jsonifier (two-stage) | 18574.6 | 0.502246 | 7258.14ms | 5373214 | 30 | 5.7595e+07 | 275877 | 0.0724436 | 0.133274 | 3(Loss) | true |
| simdjson (ondemand) | 11131.8 | 0.27704 | 5936.17ms | 5373214 | 320 | 5.20447e+08 | 460331 | 0.391805 | 0.222392 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1252.94 | 0.292948 | 10000ms | 500299 | 320 | 3.98229e+08 | 380803 | 0.642306 | 1.97581 | 1(Win) | true |
| Jsonifier (two-stage) | 1044.54 | 0.470913 | 6127.8ms | 500299 | 30 | 1.38807e+08 | 456777 | 0.542948 | 2.37011 | 2(Loss) | true |
| Glaze | 688.121 | 0.42005 | 8997.38ms | 500299 | 40 | 3.39306e+08 | 693370 | 0.370579 | 3.59778 | 3(Loss) | true |
| simdjson (ondemand) | 597.747 | 0.654713 | 5072.14ms | 500299 | 320 | 8.73932e+09 | 798202 | 0.20561 | 4.14145 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1490.45 | 0.221165 | 9434.98ms | 500299 | 640 | 3.20802e+08 | 320120 | 1.79541 | 1.66097 | 1(Win) | true |
| Jsonifier (two-stage) | 1123.35 | 0.493609 | 6003.93ms | 500299 | 30 | 1.31862e+08 | 424733 | 2.07809 | 2.20373 | 2(Loss) | true |
| Glaze | 744.685 | 0.820166 | 8594.6ms | 500299 | 320 | 8.83624e+09 | 640703 | 1.19001 | 3.32453 | 3(Loss) | true |
| simdjson (ondemand) | 595.409 | 0.166143 | 5144.55ms | 500299 | 320 | 5.67208e+08 | 801336 | 0.486995 | 4.15801 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8416.71 | 1.03115 | 5797.83ms | 500299 | 40 | 1.36673e+07 | 56687.5 | 0.676031 | 0.294047 | 1(Win) | true |
| Glaze | 2967.89 | 0.347514 | 7923.66ms | 500299 | 80 | 2.49687e+07 | 160761 | 0.793912 | 0.833976 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8383.09 | 0.262846 | 5735.34ms | 500299 | 640 | 1.4323e+07 | 56914.8 | 0.217778 | 0.295179 | 1(Win) | true |
| Glaze | 3274.55 | 0.324834 | 7463.59ms | 500299 | 2560 | 5.73482e+08 | 145706 | 0.287663 | 0.755911 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2376.27 | 0.887598 | 6123.9ms | 1151920 | 30 | 5.05136e+08 | 462303 | 0.512177 | 1.04177 | 1(Win) | true |
| Jsonifier (two-stage) | 2172.96 | 0.12384 | 6491.64ms | 1151920 | 320 | 1.25434e+08 | 505557 | 0.192054 | 1.13926 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1341.72 | 0.328485 | 5157.71ms | 1151920 | 80 | 5.78687e+08 | 818770 | 0.597915 | 1.84518 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1339.22 | 0.760956 | 5164.77ms | 1151920 | 30 | 1.16891e+09 | 820297 | 1.19249 | 1.84864 | 3(Tie) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2515.99 | 0.599684 | 6117.43ms | 1151920 | 80 | 5.48481e+08 | 436630 | 0.174329 | 0.983963 | 1(Win) | true |
| Jsonifier (two-stage) | 2447.23 | 0.152306 | 6255.2ms | 1151920 | 320 | 1.49583e+08 | 448898 | 0.113183 | 1.0116 | 2(Loss) | true |
| Glaze | 1496.49 | 0.226295 | 5013.68ms | 1151920 | 40 | 1.10384e+08 | 734088 | 0.234056 | 1.65437 | 3(Loss) | true |
| simdjson (ondemand) | 1346.79 | 0.271903 | 5523.64ms | 1151920 | 30 | 1.47568e+08 | 815683 | 0.685084 | 1.83821 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3532.87 | 0.284387 | 5094.73ms | 1439562 | 320 | 3.90819e+08 | 388600 | 1.40282 | 0.700575 | 1(Win) | true |
| Glaze | 1838.15 | 0.515818 | 9157.75ms | 1439584 | 640 | 9.49912e+09 | 746887 | 0.854847 | 1.34662 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10963.7 | 0.150926 | 6360.68ms | 1439562 | 2560 | 9.14351e+07 | 125219 | 0.30134 | 0.225753 | 1(Win) | true |
| Glaze | 5985.99 | 0.117241 | 5939.42ms | 1439584 | 640 | 4.62745e+07 | 229351 | 0.173411 | 0.41354 | 2(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8149.9 | 0.15556 | 6174.91ms | 500299 | 1280 | 1.0616e+07 | 58543.4 | 0.270566 | 0.303642 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 6393.17 | 0.619529 | 7755.13ms | 500299 | 40 | 8.55087e+06 | 74630 | 0.0446847 | 0.387045 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 6362.05 | 0.0738789 | 7601.02ms | 500299 | 4890 | 1.50112e+07 | 74995.1 | 0.123589 | 0.389004 | 2(Tie) | true |
| simdjson (ondemand) | 4577.11 | 0.372202 | 5395.64ms | 500299 | 2560 | 3.85368e+08 | 104241 | 0.847688 | 0.540727 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8222.7 | 0.620605 | 5945.77ms | 500299 | 40 | 5.18705e+06 | 58025 | 0.0602825 | 0.301018 | 1(Win) | true |
| Glaze | 6643.6 | 0.0932907 | 7378.03ms | 500299 | 2560 | 1.14913e+07 | 71816.8 | 0.132757 | 0.372529 | 2(Loss) | true |
| Jsonifier (two-stage) | 6103.77 | 0.352113 | 7584.58ms | 500299 | 320 | 2.42424e+07 | 78168.4 | 0.391309 | 0.405439 | 3(Loss) | true |
| simdjson (ondemand) | 4951.2 | 0.752951 | 5253.8ms | 500299 | 40 | 2.10587e+07 | 96365 | 0.0536444 | 0.499939 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18069 | 0.14379 | 6249.19ms | 1151920 | 2560 | 1.95648e+07 | 60798 | 0.0144583 | 0.136949 | 1(Win) | true |
| Glaze STATISTICAL TIE | 10710.5 | 0.151144 | 5285.55ms | 1151920 | 1280 | 3.07623e+07 | 102568 | 1.76121 | 0.231088 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 10619.7 | 0.611775 | 5317.64ms | 1151920 | 40 | 1.602e+07 | 103445 | 0.409292 | 0.233034 | 2(Tie) | true |
| simdjson (ondemand) | 7543.48 | 0.239639 | 7526.65ms | 1151920 | 640 | 7.79464e+07 | 145630 | 0.0274744 | 0.328115 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18521.2 | 0.279371 | 6114.9ms | 1151920 | 640 | 1.75732e+07 | 59313.4 | 0.162536 | 0.133609 | 1(Win) | true |
| Glaze | 11457.6 | 0.507018 | 5052.28ms | 1151920 | 80 | 1.89057e+07 | 95880 | 0.179589 | 0.216008 | 2(Loss) | true |
| Jsonifier (two-stage) | 10744 | 0.196999 | 5221.6ms | 1151920 | 2560 | 1.03867e+08 | 102248 | 0.768367 | 0.230329 | 3(Loss) | true |
| simdjson (ondemand) | 7725.85 | 0.337883 | 7437.39ms | 1151920 | 2560 | 5.90914e+08 | 142192 | 0.343831 | 0.320346 | 4(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1259.69 | 0.123266 | 4317.54ms | 56369 | 4890 | 1.35316e+07 | 42675.4 | 0.216451 | 1.96412 | 1(Win) | true |
| Jsonifier (two-stage) | 1011.02 | 0.379197 | 5316.45ms | 56369 | 320 | 1.30089e+07 | 53171.6 | 0.583464 | 2.44765 | 2(Loss) | true |
| Glaze | 916.353 | 0.178886 | 5913.97ms | 56369 | 4890 | 5.3854e+07 | 58664.8 | 0.221703 | 2.70051 | 3(Loss) | true |
| simdjson (ondemand) | 790.265 | 0.146517 | 6865.76ms | 56369 | 2560 | 2.54302e+07 | 68024.8 | 0.0447706 | 3.13157 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1849.51 | 0.47922 | 3529.8ms | 56369 | 320 | 6.20852e+06 | 29065.9 | 0.969954 | 1.33734 | 1(Win) | true |
| Jsonifier (two-stage) | 1306.16 | 0.452061 | 4671.42ms | 56369 | 640 | 2.21545e+07 | 41157 | 0.340939 | 1.89417 | 2(Loss) | true |
| Glaze | 1283.95 | 0.136549 | 4811.99ms | 56369 | 4890 | 1.59834e+07 | 41868.9 | 0.0483298 | 1.92704 | 3(Loss) | true |
| simdjson (ondemand) | 1031.57 | 0.216579 | 5843.5ms | 56369 | 640 | 8.15257e+06 | 52112.3 | 0.0861262 | 2.39879 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11013.1 | 0.115785 | 546.636ms | 56369 | 80 | 2555.38 | 4881.25 | 0.534896 | 0.22327 | 1(Win) | true |
| Glaze | 3068.97 | 0.166478 | 1786.98ms | 56369 | 2560 | 2.17696e+06 | 17516.5 | 1.34998 | 0.805219 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10856 | 0.384223 | 511.54ms | 56369 | 1280 | 463358 | 4951.88 | 0.292591 | 0.226828 | 1(Win) | true |
| Glaze | 3100.77 | 0.24299 | 1733.66ms | 56369 | 1280 | 2.27159e+06 | 17336.9 | 0.346378 | 0.797095 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1541.18 | 0.133297 | 5132.65ms | 83958 | 4890 | 2.3451e+07 | 51952.6 | 0.860585 | 1.60556 | 1(Win) | true |
| Jsonifier (two-stage) | 1425.63 | 0.102696 | 5725.16ms | 83958 | 4890 | 1.62677e+07 | 56163.8 | 0.858415 | 1.73577 | 2(Loss) | true |
| Glaze | 1285.32 | 0.15467 | 6304.93ms | 83958 | 2560 | 2.37659e+07 | 62294.8 | 0.137137 | 1.92536 | 3(Loss) | true |
| simdjson (ondemand) | 1123.71 | 0.106304 | 7105.12ms | 83958 | 4890 | 2.80556e+07 | 71253.8 | 0.742126 | 2.20232 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2049.06 | 0.316019 | 4421.87ms | 83958 | 640 | 9.75937e+06 | 39075.8 | 0.679152 | 1.20739 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1815.54 | 0.446464 | 4972.29ms | 83958 | 160 | 6.20308e+06 | 44101.9 | 0.925396 | 1.36275 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1801.93 | 0.446963 | 5094.82ms | 83958 | 160 | 6.31122e+06 | 44435 | 0.454969 | 1.37308 | 2(Tie) | true |
| simdjson (ondemand) | 1483.66 | 0.110601 | 5960.71ms | 83958 | 2560 | 9.12043e+06 | 53967.1 | 0.0586639 | 1.6679 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10804.7 | 0.616429 | 878.607ms | 94370 | 640 | 1.68728e+06 | 8329.53 | 0.554042 | 0.228367 | 1(Win) | true |
| Glaze | 3165.78 | 0.37913 | 2995.02ms | 94370 | 320 | 3.71734e+06 | 28428.4 | 0.478252 | 0.781376 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11119.5 | 0.649364 | 866.739ms | 94370 | 160 | 441973 | 8093.75 | 0.0308785 | 0.221968 | 1(Win) | true |
| Glaze | 3289.9 | 0.364078 | 2738.81ms | 94370 | 320 | 3.17426e+06 | 27355.9 | 0.0970054 | 0.751756 | 2(Loss) | true |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1621.59 | 0.0999868 | 3372.58ms | 56369 | 4890 | 5.37273e+06 | 33151.3 | 0.193342 | 1.52478 | 1(Win) | true |
| simdjson (ondemand) | 1486.17 | 0.305586 | 3753.72ms | 56369 | 640 | 7.81973e+06 | 36172 | 0.0445121 | 1.66401 | 2(Loss) | true |
| Jsonifier | 1258.66 | 0.169325 | 4442.91ms | 56369 | 1280 | 6.69455e+06 | 42710.4 | 0.316164 | 1.96506 | 3(Loss) | true |
| Glaze | 1051.99 | 0.134014 | 5179.47ms | 56369 | 2560 | 1.2006e+07 | 51100.8 | 0.37461 | 2.35136 | 4(Loss) | true |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2137.21 | 0.228924 | 3023.14ms | 56369 | 2560 | 8.48811e+06 | 25153.2 | 0.0796045 | 1.1571 | 1(Win) | true |
| simdjson (ondemand) | 2112.8 | 0.502463 | 3157.65ms | 56369 | 80 | 1.30756e+06 | 25443.8 | 0.784753 | 1.1703 | 2(Loss) | true |
| Jsonifier | 1437.76 | 1.246 | 4377.11ms | 56369 | 30 | 6.51128e+06 | 37390 | 0.28447 | 1.72062 | 3(Loss) | true |
| Glaze | 1312.44 | 0.118766 | 4633.61ms | 56369 | 4890 | 1.15722e+07 | 40960.1 | 0.0206669 | 1.8852 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2313.13 | 0.265812 | 3559.67ms | 83958 | 640 | 5.41817e+06 | 34614.8 | 0.198556 | 1.06905 | 1(Win) | true |
| simdjson (ondemand) | 2085.08 | 0.146497 | 3898.8ms | 83958 | 2560 | 8.10177e+06 | 38400.8 | 0.432764 | 1.18601 | 2(Loss) | true |
| Jsonifier | 1548.08 | 0.214925 | 5129.97ms | 83958 | 640 | 7.9084e+06 | 51721.1 | 0.774191 | 1.59802 | 3(Loss) | true |
| Glaze | 1383.91 | 0.196555 | 5843.79ms | 83958 | 4890 | 6.32392e+07 | 57856.8 | 1.0067 | 1.78771 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2838.74 | 0.163066 | 3342.18ms | 83958 | 2560 | 5.4155e+06 | 28205.7 | 0.119652 | 0.871239 | 1(Win) | true |
| simdjson (ondemand) | 2729.54 | 0.257436 | 3414.89ms | 83958 | 640 | 3.64976e+06 | 29334.1 | 0.202001 | 0.906224 | 2(Loss) | true |
| Jsonifier | 1811.82 | 0.219575 | 4914.54ms | 83958 | 640 | 6.02615e+06 | 44192.3 | 0.185259 | 1.36565 | 3(Loss) | true |
| Glaze | 1666.7 | 0.154732 | 5262.03ms | 83958 | 4890 | 2.70195e+07 | 48040.2 | 1.5939 | 1.48461 | 4(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1041.85 | 0.397847 | 4818.22ms | 53331 | 1280 | 4.82828e+07 | 48817.4 | 0.0821655 | 2.37469 | 1(Win) | true |
| Jsonifier (two-stage) | 992.689 | 1.0664 | 5248.62ms | 53331 | 40 | 1.19408e+07 | 51235 | 0.218426 | 2.49294 | 2(Loss) | true |
| Glaze | 942.656 | 0.303836 | 5418.77ms | 53331 | 4890 | 1.31413e+08 | 53954.4 | 1.72189 | 2.62478 | 3(Loss) | true |
| simdjson (ondemand) | 660.919 | 0.211934 | 7821.97ms | 53331 | 2560 | 6.80931e+07 | 76954.1 | 0.407691 | 3.74446 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1688.16 | 0.126469 | 3779.53ms | 53331 | 4890 | 7.09914e+06 | 30127.6 | 0.761559 | 1.46511 | 1(Win) | true |
| Jsonifier (two-stage) | 1422.75 | 0.180327 | 4381.69ms | 53331 | 2560 | 1.06382e+07 | 35748 | 0.726584 | 1.73853 | 2(Loss) | true |
| Glaze | 1332.06 | 0.596212 | 4626.02ms | 53331 | 160 | 8.29156e+06 | 38181.9 | 0.277404 | 1.85739 | 3(Loss) | true |
| simdjson (ondemand) | 799.154 | 0.327065 | 7132.36ms | 53331 | 640 | 2.77299e+07 | 63642.8 | 0.371606 | 3.09682 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11051.9 | 0.121397 | 531.432ms | 58581 | 80 | 3012.66 | 5055 | 0 | 0.222522 | 1(Win) | true |
| Glaze | 4657.54 | 0.312463 | 1252.62ms | 58581 | 80 | 112380 | 11995 | 0.332364 | 0.530238 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11280.6 | 0.369772 | 520.901ms | 58581 | 80 | 26829.1 | 4952.5 | 0.303797 | 0.21869 | 1(Win) | true |
| Glaze | 5248.63 | 0.244819 | 1082.27ms | 58581 | 2560 | 1.7384e+06 | 10644.1 | 0.217729 | 0.470238 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1226.53 | 0.600741 | 5344.18ms | 65103 | 160 | 1.47958e+07 | 50620 | 0.576197 | 2.01723 | 1(Win) | true |
| Jsonifier (two-stage) | 1133.84 | 0.2127 | 5570.14ms | 65103 | 1280 | 1.73639e+07 | 54758.4 | 0.362637 | 2.18235 | 2(Loss) | true |
| Glaze | 1064.79 | 0.424776 | 5825.27ms | 65103 | 1280 | 7.85235e+07 | 58309 | 0.199095 | 2.32389 | 3(Loss) | true |
| simdjson (ondemand) | 780.489 | 0.19725 | 7957.81ms | 65103 | 2560 | 6.30293e+07 | 79548.9 | 0.600952 | 3.17081 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1672.56 | 0.159746 | 4543.11ms | 65103 | 2560 | 9.002e+06 | 37121 | 0.287789 | 1.47878 | 1(Win) | true |
| Jsonifier (two-stage) | 1595.48 | 0.518644 | 4621.69ms | 65103 | 160 | 6.51747e+06 | 38914.4 | 0.320637 | 1.5504 | 2(Loss) | true |
| Glaze | 1500.77 | 1.12731 | 4893.05ms | 65103 | 30 | 6.52493e+06 | 41370 | 0.552885 | 1.64824 | 3(Loss) | true |
| simdjson (ondemand) | 967.067 | 0.090924 | 7196.4ms | 65103 | 4890 | 1.66631e+07 | 64201.4 | 0.425781 | 2.55904 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9089.96 | 0.110874 | 828.09ms | 78778 | 40 | 3358.97 | 8265 | 0.859656 | 0.27088 | 1(Win) | true |
| Glaze | 4324.76 | 0.39574 | 1736.26ms | 78778 | 640 | 3.02472e+06 | 17371.7 | 0.137806 | 0.571402 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9060.2 | 0.394857 | 780.549ms | 78778 | 2560 | 2.74444e+06 | 8292.15 | 0.886646 | 0.272318 | 1(Win) | true |
| Glaze | 4963.97 | 0.310946 | 1620.05ms | 78778 | 1280 | 2.83486e+06 | 15134.8 | 0.268217 | 0.497799 | 2(Loss) | true |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7976.02 | 0.162719 | 676.817ms | 53331 | 30 | 3229.89 | 6376.67 | 0.312663 | 0.308991 | 1(Win) | true |
| Jsonifier | 7158.86 | 0.201227 | 728.938ms | 53331 | 4890 | 999427 | 7104.54 | 0.300124 | 0.344543 | 2(Loss) | true |
| simdjson (ondemand) | 5030.7 | 0.128572 | 1046.13ms | 53331 | 30 | 5068.97 | 10110 | 0.295858 | 0.490723 | 3(Loss) | true |
| Glaze | 4797.37 | 0.402731 | 1096.21ms | 53331 | 640 | 1.16671e+06 | 10601.7 | 0.0811257 | 0.51472 | 4(Loss) | true |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8409.66 | 0.185576 | 647.228ms | 53331 | 4890 | 615963 | 6047.85 | 0.0432361 | 0.293081 | 1(Win) | true |
| Jsonifier | 8127.91 | 0.088882 | 715.08ms | 53331 | 80 | 2474.68 | 6257.5 | 0.079968 | 0.303602 | 2(Loss) | true |
| Glaze | 5727.52 | 0.113258 | 958.881ms | 53331 | 30 | 3034.48 | 8880 | 0.112486 | 0.431001 | 3(Loss) | true |
| simdjson (ondemand) | 5514.82 | 0.0909476 | 974.855ms | 53331 | 40 | 2814.1 | 9222.5 | 0.153374 | 0.447812 | 4(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8433.41 | 0.317956 | 742.949ms | 65103 | 1280 | 701356 | 7362.03 | 0.304691 | 0.292507 | 1(Win) | true |
| Jsonifier | 7559.49 | 0.352591 | 837.403ms | 65103 | 1280 | 1.07342e+06 | 8213.12 | 0.193673 | 0.326435 | 2(Loss) | true |
| simdjson (ondemand) | 5358.34 | 0.185741 | 1176.27ms | 65103 | 4890 | 2.26499e+06 | 11587 | 1.81613 | 0.460935 | 3(Loss) | true |
| Glaze | 5056.14 | 0.141113 | 1269.67ms | 65103 | 4890 | 1.46828e+06 | 12279.5 | 0.0921801 | 0.488592 | 4(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9006.83 | 0.154489 | 762.985ms | 65103 | 30 | 3402.3 | 6893.33 | 0 | 0.273565 | 1(Win) | true |
| Jsonifier | 8293.92 | 0.201454 | 801.035ms | 65103 | 4890 | 1.1121e+06 | 7485.85 | 0.435901 | 0.297443 | 2(Loss) | true |
| simdjson (ondemand) | 6057.27 | 0.112167 | 1055.78ms | 65103 | 30 | 3965.52 | 10250 | 0.0325309 | 0.407859 | 3(Loss) | true |
| Glaze | 5653.86 | 0.239423 | 1146.64ms | 65103 | 2560 | 1.76964e+06 | 10981.4 | 0.0629221 | 0.436796 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1406.93 | 0.188734 | 843.501ms | 11812 | 30 | 6850.57 | 8006.67 | 0.989283 | 1.75277 | 1(Win) | true |
| Jsonifier (two-stage) | 1144.86 | 0.210677 | 1065.99ms | 11812 | 4890 | 2.10127e+06 | 9839.43 | 0.308569 | 2.15585 | 2(Loss) | true |
| Glaze | 776.591 | 0.171657 | 1477.6ms | 11812 | 4890 | 3.03174e+06 | 14505.4 | 0.433762 | 3.1815 | 3(Loss) | true |
| simdjson (ondemand) | 655.947 | 0.240061 | 1866ms | 11812 | 30 | 50988.5 | 17173.3 | 0.251694 | 3.76689 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1578.91 | 0.370415 | 829.077ms | 11812 | 1280 | 893959 | 7134.53 | 0.111568 | 1.5618 | 1(Win) | true |
| Jsonifier (two-stage) | 1265.21 | 0.19683 | 985.57ms | 11812 | 4890 | 1.50181e+06 | 8903.54 | 1.03486 | 1.95069 | 2(Loss) | true |
| Glaze | 872.448 | 0.381118 | 1408.93ms | 11812 | 640 | 1.54977e+06 | 12911.7 | 0.360528 | 2.83156 | 3(Loss) | true |
| simdjson (ondemand) | 713.611 | 0.527144 | 1750.29ms | 11812 | 160 | 1.10791e+06 | 15785.6 | 0.960709 | 3.46364 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8632.03 | 0.267426 | 136.107ms | 11812 | 40 | 487.179 | 1305 | 0.381679 | 0.282831 | 1(Win) | true |
| Glaze | 2725.9 | 0.250932 | 428.044ms | 11812 | 40 | 4301.28 | 4132.5 | 0.421687 | 0.900821 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9892.25 | 0.339283 | 127.494ms | 11812 | 160 | 2388.36 | 1138.75 | 0.328228 | 0.245171 | 1(Win) | true |
| Glaze | 3186.65 | 0.313015 | 375.685ms | 11812 | 40 | 4897.44 | 3535 | 1.34884 | 0.769027 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2375.19 | 0.224588 | 1040.88ms | 25388 | 2560 | 1.34176e+06 | 10193.7 | 0.428719 | 1.03928 | 1(Win) | true |
| Jsonifier (two-stage) | 2232.2 | 0.137908 | 1183.24ms | 25388 | 30 | 6712.64 | 10846.7 | 0.153421 | 1.10709 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1304.37 | 0.557836 | 1926.57ms | 25388 | 320 | 3.43101e+06 | 18562.2 | 0.226761 | 1.89466 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1299.79 | 0.558427 | 1803.67ms | 25388 | 40 | 432814 | 18627.5 | 1.52863 | 1.90184 | 3(Tie) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2774.47 | 0.0940996 | 1018.12ms | 25388 | 30 | 2022.99 | 8726.67 | 0.114723 | 0.888617 | 1(Win) | true |
| Jsonifier (two-stage) | 2335.75 | 0.435355 | 1171.05ms | 25388 | 640 | 1.30338e+06 | 10365.8 | 0.246305 | 1.05684 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1436.03 | 0.497765 | 1817.53ms | 25388 | 320 | 2.25387e+06 | 16860.3 | 0.325412 | 1.72154 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1420.42 | 0.550097 | 1753.12ms | 25388 | 160 | 1.40677e+06 | 17045.6 | 0.947919 | 1.74008 | 3(Tie) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10606.7 | 0.278029 | 280.173ms | 31235 | 4890 | 298137 | 2808.43 | 0.585338 | 0.230725 | 1(Win) | true |
| Glaze | 3672.43 | 0.208053 | 828.241ms | 31235 | 80 | 22783.2 | 8111.25 | 0.0154131 | 0.672308 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11501.2 | 0.130319 | 262.869ms | 31235 | 80 | 911.392 | 2590 | 0.0966184 | 0.212727 | 1(Win) | true |
| Glaze | 4211.98 | 0.156097 | 717.625ms | 31235 | 4890 | 595945 | 7072.21 | 0.792507 | 0.585448 | 2(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2345.31 | 0.062388 | 498.927ms | 11812 | 160 | 1436.71 | 4803.12 | 0.37594 | 1.04941 | 1(Win) | true |
| Jsonifier | 1945.02 | 0.289244 | 594.507ms | 11812 | 2560 | 718401 | 5791.6 | 0.0519071 | 1.26646 | 2(Loss) | true |
| Glaze | 1304.56 | 0.168423 | 852.934ms | 11812 | 4890 | 1.03426e+06 | 8634.93 | 0.0116846 | 1.8918 | 3(Loss) | true |
| simdjson (ondemand) | 1238.06 | 0.0794025 | 988.868ms | 11812 | 80 | 4175.63 | 9098.75 | 0.205648 | 1.99396 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2523.85 | 0.20049 | 504.481ms | 11812 | 30 | 2402.3 | 4463.33 | 0.223547 | 0.975844 | 1(Win) | true |
| Glaze | 1452.12 | 0.102041 | 822.518ms | 11812 | 40 | 2506.41 | 7757.5 | 0.26928 | 1.69802 | 2(Loss) | true |
| Jsonifier | 1274.3 | 0.105622 | 600.077ms | 11812 | 40 | 3487.18 | 8840 | 0.0377216 | 1.93563 | 3(Loss) | true |
| simdjson (ondemand) | 1253.04 | 0.177225 | 969.129ms | 11812 | 40 | 10153.8 | 8990 | 0.111111 | 1.97007 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4284.46 | 0.667511 | 591.995ms | 25388 | 640 | 910672 | 5651.09 | 0.34125 | 0.574947 | 1(Win) | true |
| Jsonifier | 3422.17 | 0.121889 | 741.253ms | 25388 | 80 | 5949.37 | 7075 | 0.875657 | 0.721623 | 2(Loss) | true |
| Glaze | 2428.4 | 0.631449 | 1030.38ms | 25388 | 320 | 1.26836e+06 | 9970.31 | 1.1862 | 1.01662 | 3(Loss) | true |
| simdjson (ondemand) | 2282.11 | 0.213507 | 1055.15ms | 25388 | 4890 | 2.5091e+06 | 10609.4 | 0.164977 | 1.08201 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4336.86 | 0.47376 | 600.811ms | 25388 | 640 | 447717 | 5582.81 | 0.228974 | 0.568154 | 1(Win) | true |
| Jsonifier | 3685.22 | 0.124276 | 753.846ms | 25388 | 40 | 2666.67 | 6570 | 0 | 0.669663 | 2(Loss) | true |
| Glaze | 2589.12 | 0.494852 | 997.326ms | 25388 | 640 | 1.37051e+06 | 9351.41 | 1.08604 | 0.953555 | 3(Loss) | true |
| simdjson (ondemand) | 2529.98 | 0.119493 | 1056.72ms | 25388 | 40 | 5230.77 | 9570 | 0.490025 | 0.975891 | 4(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1578.84 | 0.133545 | 6640.58ms | 108313 | 2560 | 1.95426e+07 | 65425 | 0.417708 | 1.56745 | 1(Win) | true |
| Jsonifier (two-stage) | 1126.54 | 0.525965 | 9347.21ms | 108313 | 80 | 1.86068e+07 | 91692.5 | 0.581379 | 2.19708 | 2(Loss) | true |
| Glaze | 935.252 | 0.191039 | 5693ms | 108313 | 1280 | 5.69848e+07 | 110447 | 0.302538 | 2.64648 | 3(Loss) | true |
| simdjson (ondemand) | 810.255 | 0.513424 | 6617.62ms | 108313 | 80 | 3.42737e+07 | 127485 | 0.441205 | 3.05486 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1963.42 | 0.379368 | 5918.38ms | 108313 | 160 | 6.37348e+06 | 52610 | 0.859774 | 1.26036 | 1(Win) | true |
| Jsonifier (two-stage) | 1305.06 | 0.794286 | 8435.82ms | 108313 | 30 | 1.18571e+07 | 79150 | 0.661325 | 1.89624 | 2(Loss) | true |
| Glaze | 1060.42 | 0.223808 | 5162.99ms | 108313 | 640 | 3.04186e+07 | 97410 | 0.428044 | 2.33412 | 3(Loss) | true |
| simdjson (ondemand) | 951.943 | 0.801359 | 6054.83ms | 108313 | 40 | 3.0245e+07 | 108510 | 0.174793 | 2.60014 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14535.8 | 0.0494189 | 733.159ms | 108313 | 160 | 1973.27 | 7106.25 | 0.601663 | 0.169351 | 1(Win) | true |
| Glaze | 2952.88 | 0.127948 | 3512.33ms | 108313 | 2560 | 5.12835e+06 | 34981.2 | 0.0988111 | 0.837659 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14898.8 | 0.476297 | 714.225ms | 108313 | 640 | 697899 | 6933.12 | 0.524593 | 0.165553 | 1(Win) | true |
| Glaze | 3145.17 | 0.0771504 | 3302.68ms | 108313 | 4890 | 3.13949e+06 | 32842.6 | 0.237541 | 0.786501 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2053.82 | 0.134363 | 8615.97ms | 183677 | 1280 | 1.68095e+07 | 85289 | 0.143744 | 1.20504 | 1(Win) | true |
| Jsonifier (two-stage) | 1853.39 | 0.20749 | 9561.22ms | 183677 | 640 | 2.46121e+07 | 94512 | 0.0772654 | 1.33532 | 2(Loss) | true |
| Glaze | 1404.25 | 0.279501 | 6439.9ms | 183677 | 320 | 3.88985e+07 | 124741 | 0.382497 | 1.76261 | 3(Loss) | true |
| simdjson (ondemand) | 1320.95 | 0.142018 | 6923.42ms | 183677 | 1280 | 4.53973e+07 | 132607 | 0.115429 | 1.87383 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2332.56 | 0.128962 | 8025.76ms | 183677 | 1280 | 1.20054e+07 | 75097 | 0.209961 | 1.06103 | 1(Win) | true |
| Jsonifier (two-stage) | 2104.04 | 0.309295 | 8758.96ms | 183677 | 160 | 1.06088e+07 | 83253.1 | 0.466867 | 1.17629 | 2(Loss) | true |
| Glaze | 1570.13 | 0.467909 | 5990.92ms | 183677 | 40 | 1.08998e+07 | 111562 | 0.633127 | 1.57626 | 3(Loss) | true |
| simdjson (ondemand) | 1450.14 | 0.11818 | 6485.28ms | 183677 | 1280 | 2.60847e+07 | 120794 | 0.274071 | 1.7069 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13095.4 | 0.172676 | 1620.04ms | 213963 | 4890 | 3.54008e+06 | 15581.9 | 0.010583 | 0.188666 | 1(Win) | true |
| Glaze | 3510.07 | 0.221229 | 5893.06ms | 213963 | 640 | 1.05854e+07 | 58133 | 0.392219 | 0.70492 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13351.1 | 0.200434 | 1551.42ms | 213963 | 2560 | 2.40232e+06 | 15283.5 | 1.17202 | 0.185105 | 1(Win) | true |
| Glaze | 3767.19 | 0.109289 | 5496.36ms | 213963 | 2560 | 8.97085e+06 | 54165.3 | 0.159413 | 0.656858 | 2(Loss) | true |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4874.11 | 0.183952 | 2181.37ms | 108313 | 2560 | 3.89065e+06 | 21192.7 | 0.124446 | 0.507224 | 1(Win) | true |
| Jsonifier | 3877.04 | 0.421021 | 2773.6ms | 108313 | 320 | 4.02641e+06 | 26642.8 | 0.667599 | 0.637918 | 2(Loss) | true |
| simdjson (ondemand) | 3451.45 | 0.397943 | 3283.57ms | 108313 | 160 | 2.26946e+06 | 29928.1 | 0.65795 | 0.716762 | 3(Loss) | true |
| Glaze | 3262.21 | 0.250038 | 3203.16ms | 108313 | 640 | 4.01172e+06 | 31664.2 | 0.269196 | 0.758306 | 4(Loss) | true |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5349.84 | 0.304528 | 2028.59ms | 108313 | 1280 | 4.42533e+06 | 19308.1 | 0.270207 | 0.462069 | 1(Win) | true |
| Jsonifier | 4104.06 | 0.22062 | 2610.33ms | 108313 | 1280 | 3.94669e+06 | 25169.1 | 0.0917943 | 0.602589 | 2(Loss) | true |
| simdjson (ondemand) | 3982.66 | 0.358751 | 3096.2ms | 108313 | 640 | 5.54091e+06 | 25936.2 | 0.647617 | 0.621027 | 3(Loss) | true |
| Glaze | 3758.94 | 0.132565 | 2976.43ms | 108313 | 4890 | 6.48924e+06 | 27479.9 | 1.4567 | 0.657979 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7207.08 | 0.0464696 | 2646.35ms | 183677 | 40 | 5102.56 | 24305 | 0.0342983 | 0.343205 | 1(Win) | true |
| Jsonifier | 5286.55 | 0.300718 | 3555.86ms | 183677 | 320 | 3.17713e+06 | 33134.7 | 1.05312 | 0.46788 | 2(Loss) | true |
| simdjson (ondemand) | 5069.83 | 0.357739 | 3723.42ms | 183677 | 640 | 9.77768e+06 | 34551.1 | 0.477562 | 0.487946 | 3(Loss) | true |
| Glaze | 4338.01 | 0.167391 | 4171.72ms | 183677 | 2560 | 1.16959e+07 | 40379.8 | 0.370324 | 0.570332 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7710.79 | 0.112147 | 2431.49ms | 183677 | 4890 | 3.17393e+06 | 22717.3 | 0.174595 | 0.32066 | 1(Win) | true |
| simdjson (ondemand) | 5853.32 | 0.680355 | 3414.03ms | 183677 | 80 | 3.31639e+06 | 29926.2 | 0.196702 | 0.422531 | 2(Loss) | true |
| Jsonifier | 5721.26 | 0.196834 | 3356.56ms | 183677 | 1280 | 4.64873e+06 | 30617 | 0.016844 | 0.432341 | 3(Loss) | true |
| Glaze | 4833.11 | 0.0253891 | 3945.73ms | 183677 | 30 | 2540.23 | 36243.3 | 0.0368019 | 0.511808 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 635.488 | 0.828672 | 8553.2ms | 1834197 | 30 | 1.56086e+10 | 2.75257e+06 | 3.6026 | 3.89586 | -(Win) | false |
| Jsonifier (two-stage) | 561.337 | 0.28201 | 9658.29ms | 1834197 | 160 | 1.23564e+10 | 3.11618e+06 | 0.253513 | 4.41042 | 2(Loss) | true |
| simdjson (ondemand) | 217.252 | 0.547324 | 5768.31ms | 1834197 | 30 | 5.82606e+10 | 8.0516e+06 | 0.671966 | 11.3959 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 187.852 | 1.56182 | 6641.34ms | 1834197 | 30 | 6.34518e+11 | 9.31172e+06 | 3.01456 | 13.1793 | -(Loss) | false |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 729.576 | 0.150307 | 8504.58ms | 1834197 | 160 | 2.07791e+09 | 2.39759e+06 | 0.249857 | 3.39345 | 1(Win) | true |
| Jsonifier (two-stage) | 650.055 | 0.302513 | 9627.78ms | 1834197 | 80 | 5.30114e+09 | 2.69089e+06 | 0.572627 | 3.80857 | 2(Loss) | true |
| simdjson (ondemand) | 229.472 | 0.308259 | 5716.62ms | 1834197 | 40 | 2.20863e+10 | 7.62282e+06 | 2.09076 | 10.7892 | 3(Loss) | true |
| Glaze | 198.95 | 1.46308 | 6570.87ms | 1834197 | 40 | 6.61916e+11 | 8.79231e+06 | 1.28476 | 12.4443 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1175.43 | 0.278503 | 9999.57ms | 1922245 | 80 | 1.50928e+09 | 1.55959e+06 | 0.888995 | 2.10615 | 1(Win) | true |
| Glaze | 481.987 | 0.184997 | 5603.76ms | 1833577 | 80 | 3.6037e+09 | 3.62797e+06 | 0.422925 | 5.13657 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1680.5 | 0.0704139 | 7065.79ms | 1922245 | 320 | 1.88802e+08 | 1.09086e+06 | 0.230854 | 1.47321 | 1(Win) | true |
| Glaze | 570.679 | 0.294596 | 9653.92ms | 1833577 | 30 | 2.44449e+09 | 3.06413e+06 | 0.454822 | 4.33836 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2097.11 | 0.447479 | 5109.43ms | 7351818 | 80 | 1.79053e+10 | 3.34329e+06 | 1.79818 | 1.18053 | 1(Win) | true |
| Jsonifier | 1756.86 | 0.181252 | 6185.89ms | 7351818 | 40 | 2.09286e+09 | 3.99078e+06 | 0.000918776 | 1.40922 | 2(Loss) | true |
| simdjson (ondemand) | 868.526 | 0.737297 | 5697.06ms | 7351818 | 30 | 1.06275e+11 | 8.07258e+06 | 0.432309 | 2.85057 | 3(Loss) | true |
| Glaze | 701.665 | 0.385446 | 7140.24ms | 7351818 | 30 | 4.45019e+10 | 9.9923e+06 | 1.4684 | 3.5285 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2351.51 | 0.612866 | 10215.9ms | 7351818 | 30 | 1.00173e+10 | 2.98159e+06 | 0.784891 | 1.05285 | 1(Win) | true |
| Jsonifier | 1942.49 | 0.213824 | 6062.48ms | 7351818 | 40 | 2.38256e+09 | 3.6094e+06 | 0.509159 | 1.27454 | 2(Loss) | true |
| simdjson (ondemand) | 902.095 | 0.38713 | 5857.36ms | 7351818 | 30 | 2.71594e+10 | 7.77217e+06 | 0.494699 | 2.74445 | 3(Loss) | true |
| Glaze | 716.472 | 1.01684 | 7070.79ms | 7351818 | 40 | 3.96056e+11 | 9.78578e+06 | 0.154781 | 3.45557 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 2933.42 | 0.259108 | 5112.6ms | 10018896 | 80 | 5.69826e+09 | 3.25721e+06 | 5.41207 | 0.843989 | -(Win) | false |
| Glaze | 1089.58 | 1.26114 | 6242.34ms | 9930228 | 30 | 3.60451e+11 | 8.69162e+06 | 0.704459 | 2.27199 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6445.58 | 0.0832256 | 9676.22ms | 10018896 | 160 | 2.43528e+08 | 1.48237e+06 | 0.0624031 | 0.384098 | 1(Win) | true |
| Glaze | 2777.61 | 0.252008 | 5189.59ms | 9930228 | 40 | 2.95301e+09 | 3.40948e+06 | 0.807444 | 0.891339 | 2(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 35133 | 0.778293 | 5055.14ms | 1834197 | 320 | 4.80506e+07 | 49788.8 | 0.955543 | 0.0704245 | 1(Win) | true |
| Glaze | 21654.7 | 0.154744 | 8211.57ms | 1834197 | 2560 | 3.99993e+07 | 80778 | 0.179827 | 0.114289 | 2(Loss) | true |
| Jsonifier (two-stage) | 6852.5 | 0.225398 | 6603.44ms | 1834197 | 320 | 1.05936e+08 | 255268 | 0.327864 | 0.36124 | 3(Loss) | true |
| simdjson (ondemand) | 4776.4 | 0.379961 | 9558.48ms | 1834197 | 160 | 3.09805e+08 | 366222 | 0.171051 | 0.518285 | 4(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 33447.7 | 0.250766 | 5256.45ms | 1834197 | 2560 | 4.40288e+07 | 52297.4 | 0.000522848 | 0.0739695 | 1(Win) | true |
| Glaze | 22324.8 | 0.249176 | 8304.32ms | 1834197 | 320 | 1.21977e+07 | 78353.4 | 0.131044 | 0.110858 | 2(Loss) | true |
| Jsonifier (two-stage) | 6882.7 | 0.2682 | 6710.47ms | 1834197 | 160 | 7.43379e+07 | 254148 | 0.144637 | 0.359655 | 3(Loss) | true |
| simdjson (ondemand) | 4784.09 | 0.253956 | 9362.08ms | 1834197 | 160 | 1.37952e+08 | 365634 | 0.164711 | 0.517443 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 35341.4 | 0.265757 | 5207.79ms | 7351818 | 320 | 8.89488e+07 | 198386 | 1.41491 | 0.0700424 | 1(Win) | true |
| Glaze | 21644 | 0.421604 | 8354.78ms | 7351818 | 40 | 7.4608e+07 | 323935 | 0.30293 | 0.114375 | 2(Loss) | true |
| Jsonifier (two-stage) | 14417.5 | 0.584788 | 6123.33ms | 7351818 | 40 | 3.23494e+08 | 486300 | 0.441311 | 0.171702 | 3(Loss) | true |
| simdjson (ondemand) | 10002.3 | 0.293698 | 9289.94ms | 7351818 | 80 | 3.39062e+08 | 700960 | 0.141077 | 0.247512 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 35840.9 | 0.221207 | 5126.61ms | 7351818 | 320 | 5.9921e+07 | 195621 | 0.533413 | 0.0690676 | 1(Win) | true |
| Glaze | 22621 | 0.172133 | 8210.72ms | 7351818 | 320 | 9.10845e+07 | 309944 | 0.220721 | 0.109439 | 2(Loss) | true |
| Jsonifier (two-stage) | 14289.4 | 0.220959 | 6254.6ms | 7351818 | 160 | 1.88064e+08 | 490661 | 0.217218 | 0.173246 | 3(Loss) | true |
| simdjson (ondemand) | 10267.2 | 0.390319 | 8784.5ms | 7351818 | 40 | 2.84175e+08 | 682878 | 0.182107 | 0.241128 | 4(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1148.51 | 0.350612 | 6986.27ms | 650573 | 30 | 1.07621e+08 | 540207 | 0.0493395 | 2.15552 | 1(Win) | true |
| Jsonifier (two-stage) | 1099.24 | 0.358493 | 7419.89ms | 650573 | 80 | 3.27536e+08 | 564421 | 0.0307932 | 2.25212 | 2(Loss) | true |
| simdjson (ondemand) | 587.251 | 0.504448 | 6986.39ms | 650573 | 80 | 2.27231e+09 | 1.05651e+06 | 0.617726 | 4.21577 | 3(Loss) | true |
| Glaze | 484.467 | 0.291922 | 8308.27ms | 650573 | 40 | 5.59059e+08 | 1.28066e+06 | 1.24346 | 5.11024 | 4(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1231.68 | 0.139168 | 7002.95ms | 650573 | 640 | 3.14524e+08 | 503730 | 0.593946 | 2.00998 | 1(Win) | true |
| Jsonifier (two-stage) | 1181.39 | 0.345738 | 7415.15ms | 650573 | 30 | 9.89055e+07 | 525173 | 0.187591 | 2.09556 | 2(Loss) | true |
| simdjson (ondemand) | 596.854 | 0.134634 | 6887.39ms | 650573 | 160 | 3.13389e+08 | 1.03951e+06 | 0.618577 | 4.14802 | 3(Loss) | true |
| Glaze | 522.039 | 0.1198 | 7882.36ms | 650573 | 40 | 8.10887e+07 | 1.18848e+06 | 0.370594 | 4.74258 | 4(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1165.24 | 0.435886 | 7227.19ms | 657773 | 80 | 4.4051e+08 | 538344 | 0.491168 | 2.12443 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 715.995 | 0.146135 | 5418.21ms | 642692 | 320 | 5.00777e+08 | 856038 | 4.17686 | 3.45737 | -(Loss) | false |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1455.29 | 0.185684 | 5590.2ms | 657773 | 160 | 1.025e+08 | 431049 | 0.108284 | 1.70114 | 1(Win) | true |
| Glaze | 857.653 | 0.243978 | 9104.94ms | 642692 | 30 | 9.12026e+07 | 714647 | 0.541174 | 2.88669 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1639.95 | 0.149911 | 7969.93ms | 1066167 | 160 | 1.38222e+08 | 620005 | 0.355783 | 1.5096 | 1(Win) | true |
| Jsonifier | 1313.89 | 0.0926181 | 9871.66ms | 1066167 | 320 | 1.6439e+08 | 773867 | 0.915272 | 1.88425 | 2(Loss) | true |
| simdjson (ondemand) | 876.899 | 0.0994066 | 7414.6ms | 1066167 | 160 | 2.1257e+08 | 1.15951e+06 | 0.0925274 | 2.82327 | 3(Loss) | true |
| Glaze | 683.968 | 0.166815 | 9448.81ms | 1066167 | 30 | 1.84488e+08 | 1.48658e+06 | 0.199286 | 3.61974 | 4(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1755.69 | 0.134306 | 7971.63ms | 1066167 | 160 | 9.67985e+07 | 579132 | 0.198426 | 1.41007 | 1(Win) | true |
| Jsonifier | 1396.49 | 0.147144 | 9951.12ms | 1066167 | 160 | 1.83646e+08 | 728096 | 0.763597 | 1.7728 | 2(Loss) | true |
| simdjson (ondemand) | 946.047 | 0.0627266 | 7098.21ms | 1066167 | 320 | 1.45438e+08 | 1.07476e+06 | 0.318645 | 2.61694 | 3(Loss) | true |
| Glaze | 734.054 | 0.16159 | 9074.82ms | 1066167 | 80 | 4.00785e+08 | 1.38515e+06 | 0.747003 | 3.37277 | 4(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1623.95 | 0.310128 | 9762.37ms | 1241040 | 30 | 1.5326e+08 | 728807 | 0.203026 | 1.52435 | 1(Win) | true |
| Glaze | 1155.58 | 0.325683 | 6377.77ms | 1225970 | 80 | 8.68632e+08 | 1.01176e+06 | 0.0391797 | 2.14224 | 2(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2311.56 | 0.269299 | 6562.67ms | 1241040 | 160 | 3.04195e+08 | 512012 | 0.828318 | 1.07096 | 1(Win) | true |
| Glaze | 1520.8 | 0.136755 | 9901.37ms | 1225970 | 80 | 8.84276e+07 | 768789 | 0.219494 | 1.62792 | 2(Loss) | true |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3034.92 | 0.186202 | 5372.6ms | 650573 | 320 | 4.63678e+07 | 204432 | 0.126563 | 0.815625 | 1(Win) | true |
| Jsonifier (two-stage) | 2592.52 | 0.203683 | 6238.66ms | 650573 | 320 | 7.60339e+07 | 239318 | 0.265781 | 0.954777 | 2(Loss) | true |
| simdjson (ondemand) | 1827.33 | 0.556305 | 8824.09ms | 650573 | 40 | 1.42706e+08 | 339530 | 0.292432 | 1.35473 | 3(Loss) | true |
| Glaze | 1775.31 | 0.18514 | 8973.18ms | 650573 | 640 | 2.67932e+08 | 349480 | 0.121908 | 1.39442 | 4(Loss) | true |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3050.48 | 0.24125 | 5247.81ms | 650573 | 320 | 7.70444e+07 | 203389 | 0.0855003 | 0.811506 | 1(Win) | true |
| Jsonifier (two-stage) | 2581.84 | 0.546738 | 6202.56ms | 650573 | 40 | 6.90484e+07 | 240308 | 0.0392013 | 0.958767 | 2(Loss) | true |
| simdjson (ondemand) | 1916.51 | 0.320482 | 8407.88ms | 650573 | 80 | 8.61126e+07 | 323731 | 0.155366 | 1.29165 | 3(Loss) | true |
| Glaze | 1730.3 | 0.149015 | 9245.2ms | 650573 | 320 | 9.13602e+07 | 358570 | 0.107343 | 1.43075 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4052.05 | 0.102652 | 6471.73ms | 1066167 | 1280 | 8.49269e+07 | 250929 | 0.0610483 | 0.610881 | 1(Win) | true |
| Jsonifier | 3582.62 | 0.197663 | 7485.67ms | 1066167 | 320 | 1.00705e+08 | 283808 | 0.036323 | 0.69098 | 2(Loss) | true |
| simdjson (ondemand) | 2809.3 | 0.248017 | 9526.63ms | 1066167 | 160 | 1.28925e+08 | 361932 | 0.2288 | 0.88117 | 3(Loss) | true |
| Glaze | 2511.2 | 0.557308 | 5277.78ms | 1066167 | 30 | 1.52757e+08 | 404897 | 0.216986 | 0.985871 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4028.81 | 0.108818 | 6537.16ms | 1066167 | 1280 | 9.65396e+07 | 252376 | 0.0813784 | 0.614439 | 1(Win) | true |
| Jsonifier | 3584.46 | 0.325475 | 7289.34ms | 1066167 | 80 | 6.81915e+07 | 283662 | 0.196151 | 0.690619 | 2(Loss) | true |
| simdjson (ondemand) | 2928.05 | 0.593579 | 9062.59ms | 1066167 | 30 | 1.27459e+08 | 347253 | 0.115057 | 0.84547 | 3(Loss) | true |
| Glaze | 2599.02 | 0.131014 | 5066.65ms | 1066167 | 640 | 1.68129e+08 | 391215 | 0.0182491 | 0.952518 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 479.135 | 1.42957 | 5540.48ms | 8588350 | 30 | 1.79157e+12 | 1.70943e+07 | 10.7422 | 5.16704 | -(Win) | false |
| Glaze | 426.144 | 0.809659 | 5826.47ms | 8588350 | 30 | 7.26495e+11 | 1.922e+07 | 1.06492 | 5.8096 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 403.439 | 0.832968 | 6089.66ms | 8588350 | 30 | 8.57912e+11 | 2.03017e+07 | 2.27617 | 6.13654 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | 397.588 | 1.43099 | 10836.8ms | 8588350 | 40 | 3.47607e+12 | 2.06004e+07 | 18.9643 | 6.22667 | -(Tie) | false |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1298.86 | 0.356853 | 7654.09ms | 8588350 | 40 | 2.0255e+10 | 6.3059e+06 | 4.4855 | 1.90612 | -(Win) | false |
| Jsonifier (two-stage) DID NOT CONVERGE | 901.908 | 2.32908 | 5315.46ms | 8588350 | 30 | 1.3421e+12 | 9.08129e+06 | 11.3028 | 2.74496 | -(Loss) | false |
| Glaze STATISTICAL TIE | 830.864 | 2.03167 | 5257.28ms | 8588350 | 30 | 1.20334e+12 | 9.85779e+06 | 1.49919 | 2.97965 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 794.123 | 1.6884 | 5345.94ms | 8588350 | 30 | 9.09733e+11 | 1.03139e+07 | 1.17695 | 3.11751 | 3(Tie) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3643.14 | 0.729379 | 7244.64ms | 8588566 | 30 | 8.0671e+09 | 2.24825e+06 | 2.05425 | 0.679535 | 1(Win) | true |
| Glaze | 908.725 | 1.74573 | 5736.54ms | 8588562 | 30 | 7.42763e+11 | 9.01339e+06 | 1.10785 | 2.72426 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 7354.05 | 0.532692 | 9556.39ms | 8588566 | 30 | 1.056e+09 | 1.11377e+06 | 5.19925 | 0.336628 | -(Win) | false |
| Glaze | 2984.31 | 2.46915 | 8598.03ms | 8588562 | 80 | 3.67397e+11 | 2.74458e+06 | 0.183881 | 0.829552 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 711.38 | 1.72751 | 9626.3ms | 10377903 | 30 | 1.73291e+12 | 1.39126e+07 | 0.765081 | 3.48011 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 674.05 | 2.609 | 11212.3ms | 10377903 | 30 | 4.40255e+12 | 1.46831e+07 | 1.45751 | 3.67291 | 1(Tie) | true |
| simdjson (ondemand) DID NOT CONVERGE | 669.402 | 0.800654 | 11086.6ms | 10377903 | 40 | 5.60525e+11 | 1.47851e+07 | 2.89889 | 3.69839 | -(Loss) | false |
| Jsonifier (two-stage) DID NOT CONVERGE | 568.939 | 2.47512 | 11059.2ms | 10377903 | 30 | 5.56165e+12 | 1.73958e+07 | 6.93583 | 4.35152 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1523.89 | 0.584977 | 7810.6ms | 10377903 | 30 | 4.33025e+10 | 6.49467e+06 | 4.10251 | 1.62464 | -(Win) | false |
| Jsonifier (two-stage) DID NOT CONVERGE | 1215.25 | 1.5666 | 8926.28ms | 10377903 | 40 | 6.51129e+11 | 8.14413e+06 | 4.71789 | 2.03723 | -(Loss) | false |
| Glaze STATISTICAL TIE | 1139.87 | 0.670616 | 8627.59ms | 10377903 | 30 | 1.01713e+11 | 8.68269e+06 | 2.02286 | 2.17199 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1095.9 | 1.9372 | 8365.23ms | 10377903 | 30 | 9.18223e+11 | 9.03107e+06 | 1.02994 | 2.2591 | 3(Tie) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2058.24 | 2.56444 | 7150.99ms | 11078530 | 40 | 6.93134e+11 | 5.13318e+06 | 0.0812372 | 1.20285 | 1(Win) | true |
| Glaze | 1595.58 | 0.901186 | 10525.3ms | 11078526 | 40 | 1.42434e+11 | 6.6216e+06 | 1.47226 | 1.55161 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6262.96 | 0.486174 | 5325.02ms | 11078530 | 160 | 1.07624e+10 | 1.68695e+06 | 1.32397 | 0.395281 | 1(Win) | true |
| Glaze | 3997.64 | 0.990381 | 8546.07ms | 11078526 | 40 | 2.74044e+10 | 2.64288e+06 | 0.116309 | 0.619298 | 2(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4967.73 | 0.119224 | 5072.23ms | 8588350 | 40 | 1.54558e+08 | 1.64874e+06 | 0.238324 | 0.498373 | 1(Win) | true |
| Jsonifier | 4347.83 | 0.0942979 | 5946.02ms | 8588350 | 30 | 9.46671e+07 | 1.88381e+06 | 0.179279 | 0.56943 | 2(Loss) | true |
| simdjson (ondemand) | 4186.17 | 0.0945856 | 6205.38ms | 8588350 | 160 | 5.47969e+08 | 1.95656e+06 | 0.032604 | 0.59142 | 3(Loss) | true |
| Glaze | 3392.75 | 0.0857613 | 7834.96ms | 8588350 | 30 | 1.28594e+08 | 2.41411e+06 | 0.546679 | 0.729735 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5720.19 | 0.162778 | 9827.77ms | 8588350 | 160 | 8.6918e+08 | 1.43186e+06 | 0.804555 | 0.432809 | 1(Win) | true |
| Jsonifier | 4836.16 | 0.105544 | 5828.97ms | 8588350 | 40 | 1.27803e+08 | 1.69359e+06 | 0.269163 | 0.511933 | 2(Loss) | true |
| simdjson (ondemand) | 4655.56 | 0.216898 | 5919.98ms | 8588350 | 80 | 1.16487e+09 | 1.75929e+06 | 0.806134 | 0.531787 | 3(Loss) | true |
| Glaze | 3664.86 | 0.174746 | 7601.81ms | 8588350 | 30 | 4.57554e+08 | 2.23487e+06 | 0.169298 | 0.675546 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5828.8 | 0.123903 | 5357.5ms | 10377903 | 40 | 1.77046e+08 | 1.69797e+06 | 0.62898 | 0.424748 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 4462.01 | 0.625108 | 6878.25ms | 10377903 | 40 | 7.69002e+09 | 2.21809e+06 | 0.146271 | 0.554854 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4417.88 | 1.1344 | 6965.85ms | 10377903 | 160 | 1.03334e+11 | 2.24025e+06 | 1.22025 | 0.560376 | 2(Tie) | true |
| Glaze | 3822.42 | 0.127067 | 8312.61ms | 10377903 | 30 | 3.24737e+08 | 2.58924e+06 | 0.335973 | 0.647708 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6444.43 | 0.256719 | 5245.21ms | 10377903 | 40 | 6.21768e+08 | 1.53577e+06 | 0.287572 | 0.384162 | 1(Win) | true |
| simdjson (ondemand) | 5146.92 | 0.261212 | 6404.18ms | 10377903 | 80 | 2.01837e+09 | 1.92293e+06 | 0.0355451 | 0.481019 | 2(Loss) | true |
| Jsonifier | 5100.99 | 0.100805 | 6496.74ms | 10377903 | 80 | 3.06033e+08 | 1.94024e+06 | 0.399444 | 0.485357 | 3(Loss) | true |
| Glaze | 3911.32 | 0.109231 | 8274.44ms | 10377903 | 160 | 1.22231e+09 | 2.53038e+06 | 0.34598 | 0.632981 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1293.48 | 0.236376 | 8710.72ms | 466906 | 640 | 4.23763e+08 | 344246 | 0.194096 | 1.91381 | 1(Win) | true |
| Jsonifier (two-stage) | 1091.7 | 0.38134 | 5200.65ms | 466906 | 40 | 9.67682e+07 | 407872 | 0.21061 | 2.26753 | 2(Loss) | true |
| simdjson (ondemand) | 1069.26 | 0.284438 | 5495.27ms | 466906 | 80 | 1.12242e+08 | 416432 | 0.132851 | 2.31519 | 3(Loss) | true |
| Glaze | 1057.02 | 0.467778 | 5479.27ms | 466906 | 30 | 1.16492e+08 | 421257 | 0.245485 | 2.34197 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1807.5 | 0.0940421 | 7299.81ms | 466906 | 1280 | 6.86997e+07 | 246349 | 0.395915 | 1.36951 | 1(Win) | true |
| Jsonifier (two-stage) | 1436.02 | 0.403384 | 8910.65ms | 466906 | 30 | 4.6935e+07 | 310077 | 0.0236445 | 1.72386 | 2(Loss) | true |
| simdjson (ondemand) | 1377.76 | 0.288666 | 9244.12ms | 466906 | 160 | 1.3926e+08 | 323189 | 0.463751 | 1.79676 | 3(Loss) | true |
| Glaze | 1356.38 | 0.291993 | 9548.33ms | 466906 | 80 | 7.35077e+07 | 328284 | 0.238173 | 1.82514 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12034.3 | 0.138939 | 3840.46ms | 475954 | 4890 | 1.34289e+07 | 37717.5 | 0.0110668 | 0.205534 | 1(Win) | true |
| Glaze | 4611.42 | 0.148928 | 5121.8ms | 475954 | 1280 | 2.75059e+07 | 98430.7 | 0.142037 | 0.536606 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12197.4 | 0.541381 | 3785.88ms | 475954 | 640 | 2.59766e+07 | 37213.3 | 0.0239387 | 0.202789 | 1(Win) | true |
| Glaze | 5244.35 | 0.518128 | 8799.71ms | 475954 | 160 | 3.21766e+07 | 86551.2 | 1.1309 | 0.471874 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1440.24 | 0.324969 | 5338.73ms | 631514 | 80 | 1.47731e+08 | 418166 | 0.602352 | 1.71883 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1365.45 | 0.3818 | 5726.15ms | 631514 | 80 | 2.26869e+08 | 441069 | 0.0116209 | 1.81299 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1361.62 | 0.225686 | 5642.9ms | 631514 | 640 | 6.3774e+08 | 442310 | 0.0684378 | 1.81808 | 2(Tie) | true |
| Glaze | 1231.53 | 0.365763 | 6329.82ms | 631514 | 320 | 1.02383e+09 | 489035 | 0.0746286 | 2.01017 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1874.72 | 0.480647 | 9246.27ms | 631514 | 30 | 7.15267e+07 | 321253 | 0.447122 | 1.32051 | 1(Win) | true |
| simdjson (ondemand) | 1815.58 | 0.29789 | 9555.69ms | 631514 | 80 | 7.81159e+07 | 331718 | 0.334255 | 1.36352 | 2(Loss) | true |
| Jsonifier (two-stage) | 1756.94 | 0.258911 | 9828.18ms | 631514 | 320 | 2.52061e+08 | 342789 | 0.591762 | 1.40896 | 3(Loss) | true |
| Glaze | 1540.21 | 0.122472 | 5560.27ms | 631514 | 640 | 1.46778e+08 | 391024 | 0.41976 | 1.60733 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5236.47 | 0.344117 | 6750.32ms | 716365 | 320 | 6.44993e+07 | 130466 | 0.0258622 | 0.472673 | 1(Win) | true |
| Glaze | 2467.6 | 0.260474 | 7189.49ms | 716365 | 640 | 3.32835e+08 | 276860 | 0.167955 | 1.00284 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5297.23 | 0.0917135 | 6683.51ms | 716365 | 2560 | 3.5816e+07 | 128969 | 0.0733514 | 0.467254 | 1(Win) | true |
| Glaze | 5033.75 | 0.190944 | 7071.18ms | 716365 | 640 | 4.29813e+07 | 135720 | 0.258596 | 0.49169 | 2(Loss) | true |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9130.39 | 0.225353 | 5005.49ms | 466906 | 1280 | 1.54602e+07 | 48768.6 | 0.358516 | 0.270981 | 1(Win) | true |
| Jsonifier | 5828.84 | 0.254427 | 7760.91ms | 466906 | 320 | 1.20885e+07 | 76391.9 | 0.276586 | 0.424577 | 2(Loss) | true |
| simdjson (ondemand) | 5675.42 | 0.0877194 | 7939.54ms | 466906 | 4890 | 2.31613e+07 | 78457 | 0.062396 | 0.436022 | 3(Loss) | true |
| Glaze | 2795.72 | 0.274088 | 8284.39ms | 466906 | 640 | 1.21964e+08 | 159271 | 0.0847875 | 0.885371 | 4(Loss) | true |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9582.27 | 0.578821 | 4880.43ms | 466906 | 160 | 1.15752e+07 | 46468.8 | 0.324432 | 0.258246 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 6013.51 | 0.121152 | 7618.08ms | 466906 | 2560 | 2.06016e+07 | 74045.9 | 0.525544 | 0.411545 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 6010.14 | 0.388897 | 7649.77ms | 466906 | 160 | 1.32825e+07 | 74087.5 | 0.0607759 | 0.411718 | 2(Tie) | true |
| Glaze | 2899.9 | 0.402383 | 8151.64ms | 466906 | 80 | 3.05395e+07 | 153549 | 0.229853 | 0.853666 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9577.27 | 0.118791 | 6263.87ms | 631514 | 2560 | 1.42853e+07 | 62884.2 | 0.306996 | 0.258286 | 1(Win) | true |
| simdjson (ondemand) | 7010.61 | 0.193021 | 9100.56ms | 631514 | 640 | 1.75972e+07 | 85906.7 | 0.330116 | 0.352997 | 2(Loss) | true |
| Jsonifier | 6882.14 | 0.0765567 | 8869.06ms | 631514 | 4890 | 2.1948e+07 | 87510.4 | 0.524538 | 0.359608 | 3(Loss) | true |
| Glaze | 3352.9 | 0.817602 | 9367.81ms | 631514 | 30 | 6.47039e+07 | 179623 | 0.0241187 | 0.738248 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10070.4 | 0.112909 | 6235.46ms | 631514 | 2560 | 1.16727e+07 | 59804.8 | 0.243832 | 0.245619 | 1(Win) | true |
| Jsonifier | 7122.9 | 0.200386 | 8706.42ms | 631514 | 640 | 1.83724e+07 | 84552.5 | 0.240027 | 0.347467 | 2(Loss) | true |
| simdjson (ondemand) | 6873.11 | 0.211719 | 9024.66ms | 631514 | 640 | 2.20271e+07 | 87625.3 | 0.22382 | 0.360056 | 3(Loss) | true |
| Glaze | 3446.03 | 0.402996 | 9176.12ms | 631514 | 160 | 7.93686e+07 | 174769 | 0.416562 | 0.718319 | 4(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 684.629 | 0.183274 | 9515.01ms | 532959 | 160 | 2.96209e+08 | 742401 | 0.361113 | 3.6156 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 684.58 | 0.167139 | 9480.69ms | 532959 | 320 | 4.92772e+08 | 742455 | 0.716291 | 3.61635 | 1(Tie) | true |
| Jsonifier (two-stage) | 645.133 | 0.270947 | 5015.5ms | 532959 | 40 | 1.82271e+08 | 787852 | 0.214996 | 3.83748 | 3(Loss) | true |
| simdjson (ondemand) | 605.291 | 0.172342 | 5327.66ms | 532959 | 80 | 1.67544e+08 | 839710 | 0.219237 | 4.09009 | 4(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 879.286 | 0.102644 | 9237.08ms | 532959 | 640 | 2.25308e+08 | 578048 | 0.291535 | 2.81551 | 1(Win) | true |
| Jsonifier | 859.101 | 0.249335 | 9239.43ms | 532959 | 160 | 3.48165e+08 | 591629 | 0.0609174 | 2.88167 | 2(Loss) | true |
| Jsonifier (two-stage) | 797.752 | 0.397601 | 9845.54ms | 532959 | 30 | 1.92517e+08 | 637127 | 0.958096 | 3.10331 | 3(Loss) | true |
| simdjson (ondemand) | 759.621 | 0.215796 | 5043.58ms | 532959 | 80 | 1.66791e+08 | 669109 | 0.149489 | 3.25909 | 4(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3243.3 | 0.270992 | 8740.16ms | 565748 | 1280 | 2.60132e+08 | 166355 | 0.68901 | 0.762754 | 1(Win) | true |
| Glaze | 2092.43 | 0.238923 | 6741.79ms | 565748 | 640 | 2.42907e+08 | 257853 | 0.455143 | 1.1826 | 2(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9464.28 | 0.127893 | 5704.82ms | 565748 | 2560 | 1.36083e+07 | 57008 | 0.0295924 | 0.261434 | 1(Win) | true |
| Glaze | 3845.94 | 0.316632 | 7240.69ms | 565748 | 160 | 3.15699e+07 | 140288 | 0.132142 | 0.64353 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 850.349 | 0.265999 | 5180.02ms | 704785 | 40 | 1.76823e+08 | 790422 | 0.212619 | 2.9114 | 1(Win) | true |
| Jsonifier | 810.042 | 0.43251 | 5393.24ms | 704785 | 30 | 3.86378e+08 | 829753 | 0.0779956 | 3.05629 | 2(Loss) | true |
| Jsonifier (two-stage) | 789.275 | 0.0953354 | 5440.52ms | 704785 | 320 | 2.10919e+08 | 851586 | 0.0389866 | 3.13667 | 3(Loss) | true |
| simdjson (ondemand) | 776.651 | 0.139678 | 5564.07ms | 704785 | 160 | 2.33796e+08 | 865428 | 0.312521 | 3.1877 | 4(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1079.92 | 0.127974 | 9865.41ms | 704785 | 640 | 4.0603e+08 | 622395 | 0.0788907 | 2.29245 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 975.822 | 0.26156 | 5152.47ms | 704785 | 160 | 5.19318e+08 | 688789 | 0.83832 | 2.53699 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 973.982 | 0.296986 | 5355.8ms | 704785 | 30 | 1.2601e+08 | 690090 | 0.00965964 | 2.54177 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 973.07 | 0.252073 | 5323.11ms | 704785 | 30 | 9.09493e+07 | 690737 | 0.46305 | 2.5442 | 2(Tie) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4115.23 | 0.155016 | 10040ms | 824646 | 640 | 5.61667e+07 | 191106 | 0.155757 | 0.601464 | 1(Win) | true |
| Glaze | 2214.88 | 0.137428 | 9095.8ms | 824646 | 1280 | 3.04785e+08 | 355073 | 0.615947 | 1.11737 | 2(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4075.44 | 0.634596 | 9643.85ms | 824646 | 320 | 4.79876e+08 | 192971 | 0.432627 | 0.607371 | 1(Win) | true |
| Glaze | 3878.47 | 0.182573 | 5160.34ms | 824646 | 640 | 8.77139e+07 | 202772 | 0.0144846 | 0.638143 | 2(Loss) | true |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3555.65 | 0.115968 | 7275.84ms | 532959 | 1280 | 3.51753e+07 | 142947 | 0.369284 | 0.696131 | 1(Win) | true |
| simdjson (ondemand) | 2910.31 | 0.195826 | 8950.89ms | 532959 | 320 | 3.74284e+07 | 174644 | 0.0988698 | 0.850565 | 2(Loss) | true |
| Jsonifier | 2374.43 | 0.109831 | 5474.23ms | 532959 | 640 | 3.53751e+07 | 214060 | 0.183752 | 1.04257 | 3(Loss) | true |
| Glaze | 2322.19 | 0.457759 | 5532.05ms | 532959 | 40 | 4.01537e+07 | 218875 | 0.320077 | 1.06596 | 4(Loss) | true |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4203.99 | 0.2408 | 6974.64ms | 532959 | 320 | 2.71224e+07 | 120902 | 0.496124 | 0.588734 | 1(Win) | true |
| simdjson (ondemand) | 3393.05 | 0.10517 | 8368.29ms | 532959 | 1280 | 3.17687e+07 | 149797 | 0.166753 | 0.729535 | 2(Loss) | true |
| Glaze | 2639.49 | 0.211712 | 5356.72ms | 532959 | 320 | 5.31845e+07 | 192563 | 0.110232 | 0.937852 | 3(Loss) | true |
| Jsonifier | 2619.52 | 0.175836 | 5319.45ms | 532959 | 160 | 1.86242e+07 | 194031 | 0.0926826 | 0.945047 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4199.35 | 0.0867662 | 8289.08ms | 704785 | 2560 | 4.93732e+07 | 160057 | 0.0280095 | 0.589458 | 1(Win) | true |
| simdjson (ondemand) | 3558.97 | 0.165408 | 9716.08ms | 704785 | 640 | 6.24536e+07 | 188857 | 0.0496988 | 0.69552 | 2(Loss) | true |
| Jsonifier | 3008.49 | 0.177773 | 5753.75ms | 704785 | 320 | 5.04775e+07 | 223412 | 0.494516 | 0.822848 | 3(Loss) | true |
| Glaze | 2654.14 | 0.219246 | 6473.74ms | 704785 | 320 | 9.86459e+07 | 253240 | 0.2618 | 0.93271 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4847.1 | 0.0917862 | 7894.81ms | 704785 | 2560 | 4.1471e+07 | 138668 | 0.367952 | 0.510649 | 1(Win) | true |
| simdjson (ondemand) | 4112.37 | 0.105523 | 9251.01ms | 704785 | 1280 | 3.8074e+07 | 163442 | 0.933153 | 0.601925 | 2(Loss) | true |
| Jsonifier | 3305.29 | 0.210673 | 5652.33ms | 704785 | 160 | 2.9365e+07 | 203351 | 0.112977 | 0.748957 | 3(Loss) | true |
| Glaze | 2934.75 | 0.482524 | 6275.38ms | 704785 | 30 | 3.66379e+07 | 229027 | 0.0276609 | 0.843516 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1246.47 | 0.229404 | 209.345ms | 2632 | 80 | 1707.28 | 2013.75 | 0.0620347 | 1.9569 | 1(Win) | true |
| Jsonifier (two-stage) | 1096.97 | 0.324153 | 243.722ms | 2632 | 4890 | 269024 | 2288.18 | 0.10494 | 2.22851 | 2(Loss) | true |
| Glaze | 902.903 | 0.267188 | 295.23ms | 2632 | 30 | 1655.17 | 2780 | 0.477327 | 2.70241 | 3(Loss) | true |
| simdjson (ondemand) | 804.51 | 0.357106 | 320.025ms | 2632 | 30 | 3724.14 | 3120 | 0.106724 | 3.04485 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1604.68 | 0.349185 | 196.117ms | 2632 | 1280 | 38187 | 1564.22 | 0.04997 | 1.51498 | 1(Win) | true |
| Glaze | 1464.67 | 0.159362 | 203.973ms | 2632 | 160 | 1193.4 | 1713.75 | 0 | 1.66485 | 2(Loss) | true |
| Jsonifier (two-stage) | 1444.65 | 0.446168 | 205.509ms | 2632 | 40 | 2403.85 | 1737.5 | 0.240385 | 1.68646 | 3(Loss) | true |
| simdjson (ondemand) | 1292.19 | 0.407507 | 245.423ms | 2632 | 40 | 2506.41 | 1942.5 | 0.384615 | 1.88947 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3727.83 | 1.21957 | 37.9ms | 2632 | 30 | 2022.99 | 673.333 | 1.94175 | 0.633865 | 1(Win) | true |
| Glaze | 3421.06 | 0.705881 | 77.3181ms | 2632 | 2560 | 68667.7 | 733.711 | 0.229456 | 0.695115 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10128.9 | 1.12859 | 28.4064ms | 2632 | 320 | 2503.04 | 247.812 | 0.626566 | 0.217725 | 1(Win) | true |
| Glaze | 3985.23 | 0.287393 | 67.5585ms | 2632 | 640 | 2097 | 629.844 | 0.222772 | 0.591989 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1392.77 | 0.374192 | 235.073ms | 3370 | 2560 | 190865 | 2307.54 | 0.00169279 | 1.75363 | 1(Win) | true |
| Jsonifier (two-stage) | 1325.31 | 0.285928 | 250.188ms | 3370 | 40 | 1923.08 | 2425 | 0.206612 | 1.84488 | 2(Loss) | true |
| Glaze | 1040.41 | 0.07794 | 318.928ms | 3370 | 320 | 1854.92 | 3089.06 | 0.25355 | 2.35618 | 3(Loss) | true |
| simdjson (ondemand) | 1015.26 | 0.254216 | 318.986ms | 3370 | 4890 | 316682 | 3165.58 | 0.213836 | 2.4157 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1871.26 | 0.354256 | 204.771ms | 3370 | 40 | 1480.77 | 1717.5 | 0.0485437 | 1.30268 | 1(Win) | true |
| Jsonifier (two-stage) | 1756.22 | 0.400983 | 217.54ms | 3370 | 40 | 2153.85 | 1830 | 0.182482 | 1.38597 | 2(Loss) | true |
| simdjson (ondemand) | 1626.25 | 0.242268 | 228.917ms | 3370 | 80 | 1833.86 | 1976.25 | 0.190114 | 1.49865 | 3(Loss) | true |
| Glaze | 1480.68 | 0.168657 | 243.572ms | 3370 | 1280 | 17153.7 | 2170.55 | 0.490688 | 1.64952 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9891.06 | 0.796751 | 38.748ms | 3643 | 320 | 2506.27 | 351.25 | 0 | 0.23152 | 1(Win) | true |
| Glaze | 3231.38 | 1.05648 | 112.898ms | 3682 | 30 | 3954.02 | 1086.67 | 0 | 0.7499 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10395.1 | 0.561567 | 37.286ms | 3643 | 640 | 2254.47 | 334.219 | 1.18259 | 0.219665 | 1(Win) | true |
| Glaze | 3705.25 | 0.410525 | 108.567ms | 3682 | 4890 | 74014.9 | 947.689 | 0.27605 | 0.6479 | 2(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2487.53 | 0.244966 | 105.881ms | 2632 | 320 | 1955.23 | 1009.06 | 0.0929944 | 0.970724 | 1(Win) | true |
| Jsonifier | 2268.14 | 0.418559 | 117.994ms | 2632 | 30 | 643.678 | 1106.67 | 0.3003 | 1.06353 | 2(Loss) | true |
| Glaze | 1648.65 | 0.43919 | 169.519ms | 2632 | 40 | 1788.46 | 1522.5 | 0.0547046 | 1.47851 | 3(Loss) | true |
| simdjson (ondemand) | 1541.99 | 0.149591 | 167.421ms | 2632 | 640 | 3794.89 | 1627.81 | 0.579262 | 1.58065 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2668.66 | 0.384516 | 105.027ms | 2632 | 4890 | 63962 | 940.573 | 0.249975 | 0.901041 | 1(Win) | true |
| Jsonifier | 2606.17 | 0.280471 | 106.766ms | 2632 | 320 | 2335.03 | 963.125 | 0.195059 | 0.924069 | 2(Loss) | true |
| Glaze | 2340.39 | 0.666662 | 130.077ms | 2632 | 40 | 2044.87 | 1072.5 | 0.546875 | 1.03319 | 3(Loss) | true |
| simdjson (ondemand) | 2205.9 | 0.119209 | 125.675ms | 2632 | 1280 | 2355.2 | 1137.89 | 0.268484 | 1.09546 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2720.75 | 0.40022 | 123.46ms | 3370 | 1280 | 28608.3 | 1181.25 | 0.0396983 | 0.886648 | 1(Win) | true |
| Jsonifier | 2271.3 | 0.218867 | 160.097ms | 3370 | 160 | 1534.59 | 1415 | 0.443656 | 1.07001 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1853.72 | 0.239259 | 182.094ms | 3370 | 160 | 2753.14 | 1733.75 | 0.143988 | 1.31423 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1842.1 | 0.217577 | 185.01ms | 3370 | 320 | 4611.19 | 1744.69 | 0.693703 | 1.32242 | 3(Tie) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2959.33 | 0.406285 | 119.686ms | 3370 | 2560 | 49839.5 | 1086.02 | 0.0575167 | 0.814692 | 1(Win) | true |
| simdjson (ondemand) | 2695.43 | 0.439927 | 129.696ms | 3370 | 2560 | 70437.6 | 1192.34 | 1.09963 | 0.897419 | 2(Loss) | true |
| Glaze | 2598.83 | 0.723603 | 139.787ms | 3370 | 30 | 2402.3 | 1236.67 | 0 | 0.928892 | 3(Loss) | true |
| Jsonifier | 2508.4 | 0.286899 | 140.726ms | 3370 | 160 | 2161.95 | 1281.25 | 0.194742 | 0.964859 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 248.533 | 0.138099 | 1939.13ms | 4953 | 2560 | 1.76356e+06 | 19005.7 | 0.143666 | 9.94641 | 1(Win) | true |
| Jsonifier | 234.824 | 0.190032 | 2011.66ms | 4953 | 4890 | 7.14519e+06 | 20115.2 | 0.0114521 | 10.5289 | 2(Loss) | true |
| simdjson (ondemand) | 185.286 | 0.0966907 | 2615.6ms | 4953 | 4890 | 2.97119e+06 | 25493.3 | 0.48114 | 13.3477 | 3(Loss) | true |
| Glaze | 184.315 | 0.158516 | 2688.65ms | 4953 | 2560 | 4.22476e+06 | 25627.5 | 0.42059 | 13.4169 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 279.997 | 0.0859708 | 1895.77ms | 4953 | 30 | 6310.34 | 16870 | 0.0789733 | 8.82519 | 1(Win) | true |
| Jsonifier | 262.019 | 0.0931333 | 1925.88ms | 4953 | 40 | 11275.6 | 18027.5 | 1.1455 | 9.43592 | 2(Loss) | true |
| simdjson (ondemand) | 207.31 | 0.0459501 | 2548.98ms | 4953 | 40 | 4384.62 | 22785 | 0.00731422 | 11.93 | 3(Loss) | true |
| Glaze | 184.07 | 0.281368 | 2669.48ms | 4953 | 640 | 3.33658e+06 | 25661.7 | 0.475351 | 13.4364 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1010.41 | 0.194728 | 316.492ms | 4630 | 30 | 2172.41 | 4370 | 0.907029 | 2.42647 | 1(Win) | true |
| Glaze | 859.886 | 0.226484 | 521.448ms | 4630 | 40 | 5410.26 | 5135 | 0.0972763 | 2.86211 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1435.16 | 0.255277 | 317.025ms | 4630 | 30 | 1850.57 | 3076.67 | 0.323974 | 1.71106 | 1(Win) | true |
| Glaze | 912.266 | 0.676124 | 489.572ms | 4630 | 640 | 685412 | 4840.16 | 1.28499 | 2.69522 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 583.554 | 0.135505 | 2044.77ms | 11902 | 2560 | 1.7784e+06 | 19450.9 | 0.406421 | 4.23663 | 1(Win) | true |
| Jsonifier (two-stage) | 547.688 | 0.167382 | 2100.08ms | 11902 | 2560 | 3.08058e+06 | 20724.6 | 0.226882 | 4.51358 | 2(Loss) | true |
| simdjson (ondemand) | 415.679 | 0.699302 | 2711.92ms | 11902 | 80 | 2.91705e+06 | 27306.2 | 0.487427 | 5.94978 | 3(Loss) | true |
| Glaze | 403.188 | 0.279274 | 2872.7ms | 11902 | 640 | 3.95608e+06 | 28152.2 | 0.0366447 | 6.13332 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 625.839 | 0.0895843 | 2036.45ms | 11902 | 30 | 7919.54 | 18136.7 | 0.0551065 | 3.95126 | 1(Win) | true |
| Jsonifier | 604.507 | 0.0909397 | 2177.03ms | 11902 | 30 | 8747.13 | 18776.7 | 0.0888415 | 4.08997 | 2(Loss) | true |
| simdjson (ondemand) | 460.881 | 0.42104 | 2727.69ms | 11902 | 160 | 1.7204e+06 | 24628.1 | 0.301083 | 5.36595 | 3(Loss) | true |
| Glaze | 426.13 | 0.214419 | 2795.46ms | 11902 | 1280 | 4.17536e+06 | 26636.6 | 0.276464 | 5.80405 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4137.72 | 0.163368 | 394.812ms | 14795 | 30 | 931.034 | 3410 | 0.195122 | 0.593915 | 1(Win) | true |
| Glaze | 2508.24 | 0.297467 | 589.874ms | 14795 | 2560 | 716819 | 5625.31 | 0.429592 | 0.981961 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4172.03 | 0.309264 | 346.627ms | 14795 | 2560 | 280049 | 3381.95 | 0.122583 | 0.588437 | 1(Win) | true |
| Glaze | 2606.59 | 0.411565 | 545.418ms | 14795 | 1280 | 635287 | 5413.05 | 0.254808 | 0.944499 | 2(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17861.6 | 0.506103 | 31.4674ms | 4953 | 1280 | 2292.9 | 264.453 | 0.0295334 | 0.127599 | 1(Win) | true |
| Glaze | 12186.4 | 0.750018 | 42.0433ms | 4953 | 4890 | 41327.3 | 387.607 | 0.158963 | 0.189043 | 2(Loss) | true |
| Jsonifier (two-stage) | 10402.9 | 0.614498 | 51.4688ms | 4953 | 320 | 2491.28 | 454.062 | 0.206897 | 0.224373 | 3(Loss) | true |
| simdjson (ondemand) | 6303.32 | 0.373544 | 79.2347ms | 4953 | 320 | 2507.45 | 749.375 | 0.841043 | 0.378309 | 4(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20316.3 | 1.12791 | 28.5267ms | 4953 | 320 | 2200.63 | 232.5 | 0.540541 | 0.107607 | 1(Win) | true |
| Glaze | 13178.2 | 0.543917 | 39.9216ms | 4953 | 640 | 2432.61 | 358.438 | 0.08726 | 0.173779 | 2(Loss) | true |
| Jsonifier (two-stage) | 11384.2 | 0.240115 | 45.4947ms | 4953 | 1280 | 1270.52 | 414.922 | 0.244177 | 0.203441 | 3(Loss) | true |
| simdjson (ondemand) | 6606.36 | 0.56187 | 89.6114ms | 4953 | 80 | 1291.14 | 715 | 0 | 0.360161 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 28918.8 | 0.265468 | 55.1181ms | 11902 | 640 | 694.836 | 392.5 | 0.31746 | 0.0794047 | 1(Win) | true |
| Glaze | 18179.2 | 0.385003 | 69.0264ms | 11902 | 320 | 1849.14 | 624.375 | 0 | 0.130703 | 2(Loss) | true |
| Jsonifier (two-stage) | 15777.6 | 0.960328 | 74.4838ms | 11902 | 2560 | 122190 | 719.414 | 0.0922209 | 0.15103 | 3(Loss) | true |
| simdjson (ondemand) | 10128.6 | 0.36508 | 116.6ms | 11902 | 4890 | 81851.9 | 1120.65 | 0.1088 | 0.238772 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 31509 | 0.415151 | 39.4199ms | 11902 | 2560 | 5725.62 | 360.234 | 0.195567 | 0.0727961 | 1(Win) | true |
| Glaze | 18966.2 | 0.531379 | 63.4209ms | 11902 | 4890 | 49453.6 | 598.466 | 0.155169 | 0.124796 | 2(Loss) | true |
| Jsonifier (two-stage) | 17787.5 | 0.426149 | 67.8819ms | 11902 | 320 | 2366.38 | 638.125 | 0.0980392 | 0.133533 | 3(Loss) | true |
| simdjson (ondemand) | 10657.9 | 0.355175 | 123.096ms | 11902 | 160 | 2289.31 | 1065 | 0.350877 | 0.225607 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 628.567 | 0.272009 | 496.354ms | 3223 | 40 | 7076.92 | 4890 | 0 | 3.89191 | 1(Win) | true |
| Jsonifier (two-stage) | 579.942 | 0.178742 | 554.722ms | 3223 | 40 | 3589.74 | 5300 | 0.0628536 | 4.22226 | 2(Loss) | true |
| Glaze | 499.838 | 0.103971 | 658.635ms | 3223 | 160 | 6540.49 | 6149.38 | 0.515672 | 4.91612 | 3(Loss) | true |
| simdjson (ondemand) | 443.961 | 0.256175 | 698.054ms | 3223 | 30 | 9436.78 | 6923.33 | 0.144231 | 5.53719 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 812.609 | 0.14704 | 444.883ms | 3223 | 80 | 2474.68 | 3782.5 | 0.132013 | 3.02642 | 1(Win) | true |
| Jsonifier (two-stage) | 694.358 | 0.185507 | 530.634ms | 3223 | 30 | 2022.99 | 4426.67 | 0 | 3.54382 | 2(Loss) | true |
| Glaze | 595.677 | 0.167116 | 604.172ms | 3223 | 40 | 2974.36 | 5160 | 0.259067 | 4.13352 | 3(Loss) | true |
| simdjson (ondemand) | 548.547 | 0.200369 | 665.596ms | 3223 | 30 | 3781.61 | 5603.33 | 1.00118 | 4.49249 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7106.8 | 0.606334 | 47.4274ms | 3223 | 320 | 2200.63 | 432.5 | 0.1443 | 0.32605 | 1(Win) | true |
| Glaze | 2574.82 | 0.274793 | 123.917ms | 3223 | 160 | 1721.7 | 1193.75 | 0 | 0.936172 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8512.41 | 0.578245 | 39.138ms | 3223 | 4890 | 21318.1 | 361.084 | 0.0513738 | 0.27022 | 1(Win) | true |
| Glaze | 2992.79 | 0.255789 | 107.468ms | 3223 | 640 | 4416.84 | 1027.03 | 0.259304 | 0.803757 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1023.15 | 0.137804 | 556.166ms | 5839 | 80 | 4500 | 5442.5 | 0.0917852 | 2.39399 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1022.68 | 0.227321 | 563.904ms | 5839 | 40 | 6128.21 | 5445 | 0.337838 | 2.39872 | 1(Tie) | true |
| simdjson (ondemand) | 814.523 | 0.23515 | 699.999ms | 5839 | 2560 | 661608 | 6836.52 | 0.0394097 | 3.02081 | 3(Loss) | true |
| Glaze | 806.008 | 0.186023 | 737.21ms | 5839 | 80 | 13213.6 | 6908.75 | 0.342589 | 3.05089 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1269.36 | 0.0860405 | 525.672ms | 5839 | 160 | 2279.48 | 4386.88 | 0.128059 | 1.94036 | 1(Win) | true |
| Jsonifier (two-stage) | 1247.61 | 0.251547 | 527.85ms | 5839 | 30 | 3781.61 | 4463.33 | 0.297841 | 1.96693 | 2(Loss) | true |
| simdjson (ondemand) | 931.851 | 0.178873 | 672.319ms | 5839 | 4890 | 558704 | 5975.75 | 0.252917 | 2.64491 | 3(Loss) | true |
| Glaze | 891.317 | 0.546503 | 686.775ms | 5839 | 640 | 746066 | 6247.5 | 0.190438 | 2.76453 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6624.87 | 0.377576 | 92.2441ms | 6938 | 80 | 1137.66 | 998.75 | 0.868486 | 0.363525 | 1(Win) | true |
| Glaze | 3632.05 | 0.350633 | 193.547ms | 6960 | 80 | 3284.81 | 1827.5 | 0.688705 | 0.670537 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8375.43 | 0.608082 | 83.0008ms | 6938 | 40 | 923.077 | 790 | 0 | 0.286574 | 1(Win) | true |
| Glaze | 4636.09 | 0.13043 | 159.351ms | 6960 | 640 | 2231.78 | 1431.72 | 0.120192 | 0.52335 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5755.3 | 0.496841 | 56.5306ms | 3223 | 320 | 2253.04 | 534.062 | 0.529412 | 0.408822 | 1(Win) | true |
| Jsonifier | 5647.9 | 0.255175 | 59.9932ms | 3223 | 1280 | 2468.51 | 544.219 | 0.143349 | 0.41538 | 2(Loss) | true |
| simdjson (ondemand) | 4054.33 | 0.516083 | 85.2353ms | 3223 | 160 | 2449.29 | 758.125 | 0.57377 | 0.58579 | 3(Loss) | true |
| Glaze | 3665.98 | 0.32484 | 88.6046ms | 3223 | 320 | 2373.73 | 838.438 | 0.186012 | 0.654346 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6433.4 | 0.423193 | 51.5714ms | 3223 | 4890 | 19990.5 | 477.771 | 0.504868 | 0.36335 | 1(Win) | true |
| Jsonifier | 5774.73 | 0.24559 | 56.8208ms | 3223 | 1280 | 2187.2 | 532.266 | 0.365604 | 0.402983 | 2(Loss) | true |
| Glaze | 4181.01 | 0.256924 | 80.6141ms | 3223 | 640 | 2283.23 | 735.156 | 0.0212585 | 0.570934 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1523.04 | 23.005 | 121.263ms | 3223 | 640 | 1.3795e+08 | 2018.12 | 6.99139 | 1.53549 | -(Loss) | false |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 8517.79 | 0.604832 | 69.7608ms | 5839 | 160 | 2501.57 | 653.75 | 0 | 0.278571 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 8517.79 | 0.42701 | 68.379ms | 5839 | 320 | 2493.73 | 653.75 | 0.0956938 | 0.278574 | 1(Tie) | true |
| simdjson (ondemand) | 6232.4 | 0.637144 | 106.848ms | 5839 | 2560 | 82962.5 | 893.477 | 0.0131176 | 0.385535 | 3(Loss) | true |
| Glaze | 5406.31 | 0.383047 | 110.24ms | 5839 | 160 | 2490.57 | 1030 | 0.243309 | 0.444424 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8760.68 | 0.421832 | 66.6503ms | 5839 | 320 | 2300.55 | 635.625 | 0 | 0.270534 | 1(Win) | true |
| simdjson (ondemand) | 7030.32 | 0.663088 | 82.8073ms | 5839 | 2560 | 70617 | 792.07 | 0.280319 | 0.339966 | 2(Loss) | true |
| Glaze | 6136.09 | 0.464753 | 93.8585ms | 5839 | 40 | 711.538 | 907.5 | 0.274725 | 0.388264 | 3(Loss) | true |
| Jsonifier | 5033.68 | 3.11543 | 68.65ms | 5839 | 80 | 95023.7 | 1106.25 | 0.337838 | 0.478504 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1225.4 | 0.302525 | 418.53ms | 4857 | 40 | 5230.77 | 3780 | 0.0881057 | 1.99992 | 1(Win) | true |
| Jsonifier (two-stage) | 1024.49 | 0.224973 | 483.287ms | 4857 | 80 | 8276.9 | 4521.25 | 0.193906 | 2.40568 | 2(Loss) | true |
| Glaze | 798.448 | 0.787551 | 573.705ms | 4857 | 320 | 667961 | 5801.25 | 0.302572 | 3.084 | 3(Loss) | true |
| simdjson (ondemand) | 718.225 | 0.201288 | 645.238ms | 4857 | 4890 | 824059 | 6449.22 | 0.428299 | 3.43116 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1728.36 | 0.375273 | 335.075ms | 4857 | 30 | 3034.48 | 2680 | 0.985222 | 1.41979 | 1(Win) | true |
| Glaze | 1320.36 | 0.229764 | 406.576ms | 4857 | 4890 | 317703 | 3508.12 | 0.511979 | 1.86062 | 2(Loss) | true |
| Jsonifier (two-stage) | 1275.57 | 0.276158 | 408.273ms | 4857 | 4890 | 491756 | 3631.31 | 0.244122 | 1.92534 | 3(Loss) | true |
| simdjson (ondemand) | 990.859 | 0.52394 | 515.482ms | 4857 | 2560 | 1.53573e+06 | 4674.73 | 0.355537 | 2.48402 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8117.41 | 0.224033 | 61.8228ms | 4857 | 1280 | 2091.87 | 570.625 | 0.495322 | 0.291091 | 1(Win) | true |
| Glaze | 3036.99 | 0.502909 | 158.086ms | 4857 | 2560 | 150615 | 1525.2 | 0.0128041 | 0.799221 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9716.41 | 0.350704 | 52.4015ms | 4857 | 640 | 1788.9 | 476.719 | 0.294118 | 0.240674 | 1(Win) | true |
| Glaze | 3590.69 | 0.608112 | 132.258ms | 4857 | 40 | 2461.54 | 1290 | 0 | 0.676225 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1422.71 | 0.213556 | 461.24ms | 6701 | 4890 | 449964 | 4491.82 | 0.0898457 | 1.72898 | 1(Win) | true |
| Jsonifier (two-stage) | 1302.35 | 0.388947 | 505.224ms | 6701 | 1280 | 466246 | 4906.95 | 0.388556 | 1.89007 | 2(Loss) | true |
| Glaze | 1117.48 | 0.176224 | 606.51ms | 6701 | 80 | 8125 | 5718.75 | 0.328947 | 2.20287 | 3(Loss) | true |
| simdjson (ondemand) | 1019.97 | 0.401973 | 656.415ms | 6701 | 640 | 405958 | 6265.47 | 0.187388 | 2.41875 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1907.63 | 0.277157 | 401.664ms | 6701 | 30 | 2586.21 | 3350 | 0.0994036 | 1.28698 | 1(Win) | true |
| Jsonifier (two-stage) | 1684.41 | 0.281062 | 432.758ms | 6701 | 2560 | 291089 | 3793.95 | 0.18396 | 1.45938 | 2(Loss) | true |
| simdjson (ondemand) | 1402.5 | 0.163219 | 561.35ms | 6701 | 320 | 17699.7 | 4556.56 | 0.116726 | 1.75576 | 3(Loss) | true |
| Glaze | 993.096 | 0.138498 | 420.637ms | 6701 | 80 | 6354.43 | 6435 | 0.038835 | 2.4828 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6796.43 | 0.518486 | 97.7504ms | 7376 | 80 | 2303.8 | 1035 | 0.240964 | 0.358111 | 1(Win) | true |
| Glaze | 3040.76 | 0.400466 | 239.25ms | 7376 | 30 | 2574.71 | 2313.33 | 1.16618 | 0.803087 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7925.97 | 0.596703 | 91.2071ms | 7376 | 40 | 1121.79 | 887.5 | 0.280899 | 0.300129 | 1(Win) | true |
| Glaze | 3435.56 | 0.136555 | 214.389ms | 7376 | 320 | 2501.57 | 2047.5 | 0.459982 | 0.70895 | 2(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3305.62 | 0.36999 | 153.281ms | 4857 | 80 | 2150.32 | 1401.25 | 0.268336 | 0.732767 | 1(Win) | true |
| simdjson (ondemand) | 2412.5 | 0.3336 | 198.216ms | 4857 | 40 | 1641.03 | 1920 | 1.20069 | 1.01639 | 2(Loss) | true |
| Jsonifier | 2319.86 | 0.166945 | 211.939ms | 4857 | 30 | 333.333 | 1996.67 | 0 | 1.04919 | 3(Loss) | true |
| Glaze | 1966.88 | 0.338271 | 248.443ms | 4857 | 40 | 2538.46 | 2355 | 0.352609 | 1.24806 | 4(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3894.48 | 0.214414 | 142.464ms | 4857 | 320 | 2081.11 | 1189.38 | 0.052521 | 0.621948 | 1(Win) | true |
| simdjson (ondemand) | 3262.69 | 0.377912 | 166.966ms | 4857 | 640 | 18422.4 | 1419.69 | 0.131897 | 0.7435 | 2(Loss) | true |
| Jsonifier | 2706.79 | 0.109664 | 197.835ms | 4857 | 320 | 1126.96 | 1711.25 | 0.109689 | 0.900587 | 3(Loss) | true |
| Glaze | 2433.09 | 0.19698 | 210.148ms | 4857 | 80 | 1125 | 1903.75 | 0.327225 | 1.00395 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4209.95 | 0.483727 | 157.68ms | 6701 | 2560 | 138028 | 1517.97 | 0.0308896 | 0.577685 | 1(Win) | true |
| simdjson (ondemand) | 3260.5 | 0.295497 | 220.69ms | 6701 | 80 | 2683.54 | 1960 | 0.255754 | 0.751392 | 2(Loss) | true |
| Jsonifier | 2870.55 | 0.189641 | 267.469ms | 6701 | 320 | 5703.76 | 2226.25 | 0.0842933 | 0.85139 | 3(Loss) | true |
| Glaze | 2164.46 | 0.270835 | 293.707ms | 6701 | 40 | 2557.69 | 2952.5 | 0.0282167 | 1.13131 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4781.91 | 0.218959 | 168.11ms | 6701 | 640 | 5480.02 | 1336.41 | 0.128445 | 0.507459 | 1(Win) | true |
| simdjson (ondemand) | 4296.18 | 0.301953 | 169.412ms | 6701 | 80 | 1613.92 | 1487.5 | 0.506757 | 0.566119 | 2(Loss) | true |
| Jsonifier | 3007.33 | 0.22926 | 230.588ms | 6701 | 80 | 1898.73 | 2125 | 0 | 0.8145 | 3(Loss) | true |
| Glaze | 2775.49 | 0.115204 | 252.693ms | 6701 | 160 | 1125.79 | 2302.5 | 0.162602 | 0.881307 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1114.58 | 0.280302 | 154.449ms | 1691 | 160 | 2631.68 | 1446.88 | 0.215517 | 2.17834 | 1(Win) | true |
| Jsonifier | 1096.06 | 0.365614 | 150.141ms | 1691 | 4890 | 141505 | 1471.33 | 0.151636 | 2.21612 | 2(Loss) | true |
| Jsonifier (two-stage) | 1051.02 | 0.175697 | 159.674ms | 1691 | 320 | 2325.63 | 1534.38 | 0.163199 | 2.31477 | 3(Loss) | true |
| simdjson (ondemand) | 672.103 | 0.253026 | 243.801ms | 1691 | 4890 | 180241 | 2399.43 | 0.188128 | 3.64219 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1620.77 | 0.149424 | 126.297ms | 1691 | 640 | 1414.71 | 995 | 0.346675 | 1.48755 | 1(Win) | true |
| Glaze | 1409.21 | 0.243075 | 141.132ms | 1691 | 320 | 2476.1 | 1144.38 | 0.163577 | 1.71167 | 2(Loss) | true |
| Jsonifier (two-stage) | 1353.05 | 0.234917 | 147.847ms | 1691 | 160 | 1254.32 | 1191.88 | 0.0524109 | 1.79356 | 3(Loss) | true |
| simdjson (ondemand) | 807.341 | 0.334752 | 234.489ms | 1691 | 40 | 1788.46 | 1997.5 | 0.456811 | 3.03891 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9808.87 | 0.367984 | 22.8981ms | 1996 | 1280 | 652.756 | 194.062 | 0.97561 | 0.217631 | 1(Win) | true |
| Glaze | 3556.85 | 0.154242 | 57.8108ms | 1996 | 4890 | 3331.99 | 535.174 | 0.541199 | 0.65202 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12393.3 | 0.907897 | 18.6995ms | 1996 | 1280 | 2489.03 | 153.594 | 0.306122 | 0.165624 | 1(Win) | true |
| Glaze | 4439.73 | 0.591033 | 46.3329ms | 1996 | 320 | 2054.86 | 428.75 | 0.145985 | 0.51744 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1293.85 | 0.199407 | 169.648ms | 2158 | 160 | 1609.67 | 1590.62 | 0.0393082 | 1.87503 | 1(Win) | true |
| Jsonifier (two-stage) | 1261.96 | 0.364198 | 177.964ms | 2158 | 2560 | 90308 | 1630.82 | 0.403168 | 1.92799 | 2(Loss) | true |
| Jsonifier | 1189.18 | 0.3486 | 174.87ms | 2158 | 4890 | 177981 | 1730.63 | 0.778847 | 2.04868 | 3(Loss) | true |
| simdjson (ondemand) | 867.452 | 0.337045 | 244.652ms | 2158 | 40 | 2557.69 | 2372.5 | 0.0351124 | 2.82286 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1590.75 | 0.317855 | 158.504ms | 2158 | 80 | 1352.85 | 1293.75 | 0.480769 | 1.52842 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1583.1 | 0.289367 | 155.174ms | 2158 | 160 | 2264.15 | 1300 | 0.192678 | 1.53412 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1580.06 | 0.582341 | 161.083ms | 2158 | 40 | 2301.28 | 1302.5 | 0.0639386 | 1.53576 | 1(Tie) | true |
| simdjson (ondemand) | 1021.83 | 0.0789276 | 227.537ms | 2158 | 640 | 1617.27 | 2014.06 | 0.662762 | 2.39318 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9414.79 | 0.410189 | 33.4347ms | 2866 | 640 | 907.57 | 290.312 | 0.541126 | 0.238994 | 1(Win) | true |
| Glaze | 3392.68 | 0.192125 | 85.0084ms | 2866 | 640 | 1533.26 | 805.625 | 0.0387747 | 0.699974 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11271.1 | 1.14136 | 27.633ms | 2866 | 320 | 2451.41 | 242.5 | 0.258398 | 0.195993 | 1(Win) | true |
| Glaze | 2617.88 | 0.337665 | 78.833ms | 2866 | 320 | 3977.17 | 1044.06 | 0.33033 | 0.920818 | 2(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4246.03 | 1.00341 | 41.44ms | 1691 | 2560 | 37180.9 | 379.805 | 1.30938 | 0.530947 | 1(Win) | true |
| Jsonifier | 3426.64 | 0.767529 | 51.9191ms | 1691 | 160 | 2087.66 | 470.625 | 2.20779 | 0.680319 | 2(Loss) | true |
| simdjson (ondemand) | 2869.15 | 0.170933 | 60.195ms | 1691 | 2560 | 2363.04 | 562.07 | 0.394573 | 0.820469 | 3(Loss) | true |
| Glaze | 2716.06 | 0.386176 | 63.0541ms | 1691 | 160 | 841.195 | 593.75 | 0 | 0.869253 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4873.01 | 0.552545 | 49.9468ms | 1691 | 640 | 2139.96 | 330.938 | 0 | 0.46527 | 1(Win) | true |
| Jsonifier | 3773.69 | 0.291644 | 48.6268ms | 1691 | 1280 | 1988.25 | 427.344 | 0.18315 | 0.613737 | 2(Loss) | true |
| simdjson (ondemand) | 3512.95 | 0.607423 | 52.3959ms | 1691 | 320 | 2488.15 | 459.062 | 0.877193 | 0.667848 | 3(Loss) | true |
| Glaze | 3152.43 | 0.427064 | 56.8995ms | 1691 | 320 | 1527.33 | 511.562 | 0.306373 | 0.744201 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5006.23 | 0.213614 | 45.7088ms | 2158 | 1280 | 987.075 | 411.094 | 0.304994 | 0.46122 | 1(Win) | true |
| Jsonifier | 4080.36 | 0.243422 | 55.345ms | 2158 | 320 | 482.367 | 504.375 | 0.615764 | 0.576492 | 2(Loss) | true |
| simdjson (ondemand) | 3727.05 | 0.733937 | 67.4764ms | 2158 | 640 | 10511.6 | 552.188 | 0.394589 | 0.636541 | 3(Loss) | true |
| Glaze | 3178.42 | 0.611629 | 68.9747ms | 2158 | 160 | 2509.43 | 647.5 | 0.192678 | 0.745305 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5566.94 | 0.347631 | 55.1069ms | 2158 | 1280 | 2114.05 | 369.688 | 0.126636 | 0.412895 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 4437.8 | 0.580383 | 52.4034ms | 2158 | 320 | 2318.18 | 463.75 | 0 | 0.525433 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4344.12 | 1.17212 | 54.2126ms | 2158 | 80 | 2466.77 | 473.75 | 0.263158 | 0.537263 | 2(Tie) | true |
| Glaze | 3579.18 | 0.421636 | 63.6326ms | 2158 | 320 | 1880.88 | 575 | 0.327154 | 0.659222 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1341.33 | 0.158087 | 339.824ms | 4390 | 80 | 1947.78 | 3121.25 | 0.200642 | 1.82746 | 1(Win) | true |
| Jsonifier (two-stage) | 1109.04 | 0.46722 | 391.418ms | 4390 | 1280 | 398186 | 3775 | 0.227132 | 2.21558 | 2(Loss) | true |
| Glaze | 841.111 | 0.196838 | 527.487ms | 4390 | 40 | 3839.74 | 4977.5 | 0.0167448 | 2.92824 | 3(Loss) | true |
| simdjson (ondemand) | 653.48 | 0.166224 | 648.632ms | 4390 | 30 | 3402.3 | 6406.67 | 0.362882 | 3.77816 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1587.85 | 0.339389 | 319.758ms | 4390 | 30 | 2402.3 | 2636.67 | 0.126582 | 1.53946 | 1(Win) | true |
| Jsonifier (two-stage) | 1282.64 | 0.669423 | 370.006ms | 4390 | 640 | 305561 | 3264.06 | 0.00957304 | 1.9138 | 2(Loss) | true |
| Glaze | 973.635 | 0.11776 | 490.597ms | 4390 | 40 | 1025.64 | 4300 | 0.154799 | 2.52505 | 3(Loss) | true |
| simdjson (ondemand) | 743.629 | 0.257607 | 649.523ms | 4390 | 30 | 6310.34 | 5630 | 0.118273 | 3.31245 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8756.35 | 0.84315 | 52.9958ms | 4390 | 160 | 2600.24 | 478.125 | 1.72872 | 0.267926 | 1(Win) | true |
| Glaze | 2905.81 | 0.140909 | 149.89ms | 4390 | 640 | 2637.89 | 1440.78 | 0.250054 | 0.834965 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9437.98 | 0.221332 | 48.0034ms | 4390 | 2560 | 2467.74 | 443.594 | 0.0703977 | 0.247232 | 1(Win) | true |
| Glaze | 3133.87 | 0.345071 | 136.993ms | 4390 | 4890 | 103918 | 1335.93 | 0.164 | 0.771381 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2255.56 | 0.20547 | 410.426ms | 9378 | 4890 | 324575 | 3965.11 | 0.0641128 | 1.08998 | 1(Win) | true |
| Jsonifier (two-stage) | 2046.58 | 0.167917 | 445.526ms | 9378 | 40 | 2153.85 | 4370 | 0.0763359 | 1.20178 | 2(Loss) | true |
| Glaze | 1416.17 | 0.528137 | 644.751ms | 9378 | 640 | 711972 | 6315.31 | 0.193356 | 1.74144 | 3(Loss) | true |
| simdjson (ondemand) | 1357.14 | 0.222472 | 685.838ms | 9378 | 30 | 6448.28 | 6590 | 0.25227 | 1.81834 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2633.04 | 0.0981354 | 400.008ms | 9378 | 30 | 333.333 | 3396.67 | 0 | 0.934762 | 1(Win) | true |
| Jsonifier (two-stage) | 2425.92 | 0.215015 | 432.202ms | 9378 | 30 | 1885.06 | 3686.67 | 0 | 1.01497 | 2(Loss) | true |
| Glaze | 1547.33 | 0.128509 | 610ms | 9378 | 30 | 1655.17 | 5780 | 0.115473 | 1.59396 | 3(Loss) | true |
| simdjson (ondemand) | 1383.35 | 0.309651 | 708.182ms | 9378 | 2560 | 1.02599e+06 | 6465.16 | 0.123409 | 1.78248 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10968.2 | 0.440038 | 115.36ms | 11521 | 4890 | 95016.4 | 1001.74 | 0.0409317 | 0.219679 | 1(Win) | true |
| Glaze | 3882.43 | 0.590551 | 299.139ms | 11521 | 30 | 8379.31 | 2830 | 0.117925 | 0.632856 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12443.6 | 0.464879 | 92.0556ms | 11521 | 2560 | 43133 | 882.969 | 0.596351 | 0.193054 | 1(Win) | true |
| Glaze | 4362.2 | 0.200931 | 271.628ms | 11521 | 80 | 2049.05 | 2518.75 | 0.148662 | 0.561534 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2228.04 | 0.12123 | 194.06ms | 4390 | 320 | 1660.56 | 1879.06 | 0.049867 | 1.09329 | 1(Win) | true |
| Jsonifier | 1891.55 | 0.2852 | 228.941ms | 4390 | 30 | 1195.4 | 2213.33 | 0 | 1.29683 | 2(Loss) | true |
| Glaze | 1332.53 | 0.246017 | 320.498ms | 4390 | 320 | 19118.7 | 3141.88 | 0.159394 | 1.84281 | 3(Loss) | true |
| simdjson (ondemand) | 1170.06 | 0.216695 | 361.532ms | 4390 | 4890 | 293978 | 3578.12 | 0.207676 | 2.09963 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2426.15 | 0.200632 | 192.818ms | 4390 | 160 | 1917.85 | 1725.62 | 0.180766 | 1.00755 | 1(Win) | true |
| Jsonifier | 2032.34 | 0.441611 | 224.315ms | 4390 | 30 | 2482.76 | 2060 | 0.322581 | 1.21056 | 2(Loss) | true |
| Glaze | 1428.88 | 0.250443 | 312.257ms | 4390 | 40 | 2153.85 | 2930 | 0.113636 | 1.71915 | 3(Loss) | true |
| simdjson (ondemand) | 1282.07 | 0.240192 | 340.761ms | 4390 | 4890 | 300836 | 3265.52 | 0.153656 | 1.91513 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4010.56 | 0.381598 | 241.929ms | 9378 | 30 | 2172.41 | 2230 | 0.149701 | 0.608715 | 1(Win) | true |
| Jsonifier | 3211.33 | 0.14425 | 300.87ms | 9378 | 80 | 1291.14 | 2785 | 0.446828 | 0.763185 | 2(Loss) | true |
| Glaze | 2400.55 | 0.0959273 | 382.448ms | 9378 | 160 | 2043.63 | 3725.62 | 0.284376 | 1.02349 | 3(Loss) | true |
| simdjson (ondemand) | 2339.71 | 0.154174 | 396.652ms | 9378 | 80 | 2778.48 | 3822.5 | 0.065445 | 1.05002 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4362.71 | 0.452915 | 233.452ms | 9378 | 30 | 2586.21 | 2050 | 0.162866 | 0.56104 | 1(Win) | true |
| Jsonifier | 3309.36 | 0.208963 | 287.386ms | 9378 | 40 | 1275.64 | 2702.5 | 0.216316 | 0.74031 | 2(Loss) | true |
| Glaze | 2590.46 | 0.231612 | 367.192ms | 9378 | 40 | 2557.69 | 3452.5 | 0.0241313 | 0.95032 | 3(Loss) | true |
| simdjson (ondemand) | 2535.98 | 0.301968 | 385.948ms | 9378 | 30 | 3402.3 | 3526.67 | 0.0944287 | 0.9709 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1565.1 | 0.28001 | 295.906ms | 4669 | 40 | 2538.46 | 2845 | 0.058548 | 1.57855 | 1(Win) | true |
| Jsonifier (two-stage) | 1088.98 | 0.242713 | 413.536ms | 4669 | 4890 | 481619 | 4088.88 | 0.263733 | 2.2578 | 2(Loss) | true |
| Glaze | 902.499 | 0.0593582 | 502.343ms | 4669 | 320 | 2744.51 | 4933.75 | 0.189657 | 2.728 | 3(Loss) | true |
| simdjson (ondemand) | 793.709 | 0.139833 | 590.251ms | 4669 | 40 | 2461.54 | 5610 | 0.118694 | 3.10728 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1657.3 | 0.282028 | 285.156ms | 4669 | 4890 | 280763 | 2686.73 | 0.551492 | 1.47842 | 1(Win) | true |
| Jsonifier (two-stage) | 1174.08 | 0.173767 | 403.076ms | 4669 | 40 | 1737.18 | 3792.5 | 0.109745 | 2.09515 | 2(Loss) | true |
| Glaze | 1003.62 | 0.201695 | 469.456ms | 4669 | 30 | 2402.3 | 4436.67 | 0 | 2.44723 | 3(Loss) | true |
| simdjson (ondemand) | 859.362 | 0.315053 | 538.701ms | 4669 | 1280 | 341093 | 5181.41 | 0.290337 | 2.86591 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11523.4 | 0.350871 | 42.7651ms | 4669 | 640 | 1176.42 | 386.406 | 0.201776 | 0.199809 | 1(Win) | true |
| Glaze | 2726.15 | 0.535945 | 166.314ms | 4669 | 30 | 2298.85 | 1633.33 | 0 | 0.882444 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13423.1 | 0.277334 | 37.4815ms | 4669 | 2560 | 2166.64 | 331.719 | 0.236072 | 0.169663 | 1(Win) | true |
| Glaze | 3234.22 | 0.381942 | 140.829ms | 4669 | 4890 | 135211 | 1376.75 | 0.23537 | 0.750386 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1906.63 | 0.209474 | 400.435ms | 7932 | 40 | 2762.82 | 3967.5 | 0.0210084 | 1.28688 | 1(Win) | true |
| Jsonifier (two-stage) | 1803.23 | 0.225016 | 435.244ms | 7932 | 40 | 3564.1 | 4195 | 0.0397141 | 1.36546 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1291.98 | 0.136059 | 597.873ms | 7932 | 40 | 2538.46 | 5855 | 0.0853242 | 1.90443 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1291.86 | 0.461653 | 600.495ms | 7932 | 1280 | 935356 | 5855.55 | 0.0574037 | 1.90776 | 3(Tie) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2099.32 | 0.0925069 | 391.827ms | 7932 | 30 | 333.333 | 3603.33 | 0.368664 | 1.17171 | 1(Win) | true |
| Jsonifier (two-stage) | 1889.56 | 0.145866 | 423.003ms | 7932 | 30 | 1022.99 | 4003.33 | 0.250417 | 1.29702 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1427.65 | 0.361287 | 549.285ms | 7932 | 1280 | 469068 | 5298.59 | 0.208934 | 1.72496 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1418.57 | 0.140647 | 564.475ms | 7932 | 40 | 2250 | 5332.5 | 0.264963 | 1.7352 | 3(Tie) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10089.6 | 0.449007 | 91.232ms | 9249 | 2560 | 39444.5 | 874.219 | 0.0983988 | 0.238157 | 1(Win) | true |
| Glaze | 3411.32 | 0.357071 | 273.952ms | 9249 | 2560 | 218220 | 2585.66 | 0.155848 | 0.717665 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11300.5 | 0.141803 | 82.5151ms | 9249 | 1280 | 1568.11 | 780.547 | 0.130287 | 0.211575 | 1(Win) | true |
| Glaze | 3853.87 | 0.173689 | 243.655ms | 9249 | 80 | 1264.24 | 2288.75 | 0.0546448 | 0.63524 | 2(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4909.1 | 0.121705 | 95.6491ms | 4669 | 640 | 779.905 | 907.031 | 0.571726 | 0.487613 | 1(Win) | true |
| Jsonifier | 4002.43 | 0.248862 | 116.333ms | 4669 | 160 | 1226.42 | 1112.5 | 0.678733 | 0.602778 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 3217.49 | 0.299307 | 142.49ms | 4669 | 1280 | 21961.3 | 1383.91 | 0.0225759 | 0.753339 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 3200.51 | 0.268309 | 142.112ms | 4669 | 4890 | 68137.7 | 1391.25 | 0.16293 | 0.757103 | 3(Tie) | true |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5328.09 | 0.659402 | 87.8847ms | 4669 | 2560 | 77740 | 835.703 | 0.084065 | 0.449402 | 1(Win) | true |
| Jsonifier | 4309.94 | 0.180221 | 109.216ms | 4669 | 640 | 2218.7 | 1033.12 | 0.0302389 | 0.559269 | 2(Loss) | true |
| simdjson (ondemand) | 3914.47 | 0.68151 | 124.534ms | 4669 | 40 | 2403.85 | 1137.5 | 0.219298 | 0.622815 | 3(Loss) | true |
| Glaze | 3655.38 | 0.250798 | 139.511ms | 4669 | 160 | 1493.32 | 1218.12 | 0.154162 | 0.661841 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7353.14 | 0.174041 | 107.584ms | 7932 | 640 | 2051.64 | 1028.75 | 0.0912131 | 0.326967 | 1(Win) | true |
| Jsonifier | 5578.67 | 0.451761 | 140.112ms | 7932 | 2560 | 96064.3 | 1355.98 | 0.129467 | 0.434911 | 2(Loss) | true |
| simdjson (ondemand) | 4809.54 | 0.353108 | 163.719ms | 7932 | 4890 | 150828 | 1572.82 | 0.370551 | 0.504752 | 3(Loss) | true |
| Glaze | 4444.83 | 0.0970758 | 186.544ms | 7932 | 160 | 436.714 | 1701.88 | 0.0367107 | 0.54778 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7677.91 | 0.387412 | 115.474ms | 7932 | 1280 | 18648.1 | 985.234 | 0.630386 | 0.310771 | 1(Win) | true |
| Jsonifier | 5883.94 | 0.216417 | 133.381ms | 7932 | 160 | 1238.6 | 1285.62 | 0.243665 | 0.411462 | 2(Loss) | true |
| simdjson (ondemand) | 5757.98 | 0.29492 | 141.972ms | 7932 | 80 | 1200.95 | 1313.75 | 0.095057 | 0.42104 | 3(Loss) | true |
| Glaze | 4802.89 | 0.440238 | 169.762ms | 7932 | 40 | 1923.08 | 1575 | 0.531915 | 0.50724 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 243.169 | 0.658239 | 1850.85ms | 4604 | 80 | 1.13009e+06 | 18056.2 | 0.0207641 | 10.1702 | 1(Win) | true |
| Jsonifier (two-stage) | 224.349 | 0.294002 | 1967.29ms | 4604 | 640 | 2.11887e+06 | 19570.9 | 0.0239571 | 11.0195 | 2(Loss) | true |
| simdjson (ondemand) | 190.673 | 0.464196 | 2347.51ms | 4604 | 160 | 1.82817e+06 | 23027.5 | 0.243678 | 12.9714 | 3(Loss) | true |
| Glaze | 158.649 | 0.34776 | 2844.6ms | 4604 | 320 | 2.96417e+06 | 27675.6 | 0.027107 | 15.5883 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 274.156 | 0.230214 | 1761.18ms | 4604 | 1280 | 1.73999e+06 | 16015.4 | 0.109878 | 9.01528 | 1(Win) | true |
| Jsonifier (two-stage) | 252.549 | 0.237726 | 1891.11ms | 4604 | 1280 | 2.18647e+06 | 17385.6 | 0.387642 | 9.78854 | 2(Loss) | true |
| simdjson (ondemand) | 207.866 | 0.260365 | 2246.06ms | 4604 | 1280 | 3.87149e+06 | 21122.8 | 0.195669 | 11.8963 | 3(Loss) | true |
| Glaze | 169.323 | 0.156472 | 2761.87ms | 4604 | 2560 | 4.21454e+06 | 25931 | 0.095899 | 14.606 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2297.7 | 0.241249 | 218.964ms | 4918 | 320 | 7760.19 | 2041.25 | 0.183374 | 1.06476 | 1(Win) | true |
| Glaze | 750.309 | 0.077217 | 603.589ms | 4604 | 160 | 3266.9 | 5851.88 | 0.33219 | 3.28444 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2440.41 | 0.120434 | 200.275ms | 4918 | 320 | 1714.34 | 1921.88 | 0.0325309 | 1.00083 | 1(Win) | true |
| Glaze | 792.654 | 0.280951 | 565.668ms | 4604 | 2560 | 620017 | 5539.26 | 0.0628017 | 3.10819 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 867.308 | 0.145871 | 2019.09ms | 18245 | 2560 | 2.1924e+06 | 20061.8 | 0.237917 | 2.85035 | 1(Win) | true |
| Jsonifier | 801.935 | 0.155394 | 2177.99ms | 18245 | 2560 | 2.91015e+06 | 21697.3 | 0.0359939 | 3.08334 | 2(Loss) | true |
| simdjson (ondemand) | 716.006 | 0.201954 | 2478.38ms | 18245 | 1280 | 3.08298e+06 | 24301.2 | 0.0247483 | 3.45398 | 3(Loss) | true |
| Glaze | 576.527 | 0.129134 | 3067.79ms | 18245 | 2560 | 3.88842e+06 | 30180.4 | 0.595309 | 4.29055 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 968.943 | 0.0866551 | 1965.61ms | 18245 | 40 | 9685.9 | 17957.5 | 0.0789523 | 2.55272 | 1(Win) | true |
| Jsonifier | 922.076 | 0.241645 | 2093.19ms | 18245 | 1280 | 2.66145e+06 | 18870.2 | 0.304394 | 2.68116 | 2(Loss) | true |
| simdjson (ondemand) | 796.022 | 0.187466 | 2381.62ms | 18245 | 1280 | 2.14928e+06 | 21858.4 | 0.0485846 | 3.10636 | 3(Loss) | true |
| Glaze | 602.903 | 0.253104 | 3052.65ms | 18245 | 640 | 3.41483e+06 | 28860 | 0.134449 | 4.10235 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7150.55 | 0.266291 | 343.237ms | 24893 | 30 | 2344.83 | 3320 | 0.201207 | 0.342059 | 1(Win) | true |
| Glaze | 2967.13 | 0.121383 | 808.535ms | 24579 | 30 | 2758.62 | 7900 | 0.0421763 | 0.831012 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7676.77 | 0.446655 | 333.938ms | 24893 | 1280 | 244204 | 3092.42 | 0.0025264 | 0.319784 | 1(Win) | true |
| Glaze | 3434.49 | 0.101593 | 706.365ms | 24579 | 40 | 1923.08 | 6825 | 0.466143 | 0.717699 | 2(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7184.41 | 0.502268 | 64.7251ms | 4604 | 4890 | 46075.4 | 611.145 | 0.253 | 0.327264 | 1(Win) | true |
| Glaze | 5903.48 | 0.528962 | 81.8291ms | 4604 | 160 | 2476.42 | 743.75 | 0.16835 | 0.403697 | 2(Loss) | true |
| Jsonifier (two-stage) | 4974.42 | 0.354151 | 95.5657ms | 4604 | 4890 | 47782.7 | 882.658 | 0.286584 | 0.482675 | 3(Loss) | true |
| simdjson (ondemand) | 4071.96 | 0.390673 | 111.947ms | 4604 | 2560 | 45428.9 | 1078.28 | 0.166921 | 0.592358 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8308.87 | 0.477969 | 58.1627ms | 4604 | 320 | 2041.44 | 528.438 | 0.529412 | 0.283217 | 1(Win) | true |
| Glaze | 6456.94 | 0.94193 | 72.8483ms | 4604 | 40 | 1641.03 | 680 | 0 | 0.369011 | 2(Loss) | true |
| Jsonifier (two-stage) | 5212.5 | 0.232048 | 91.2246ms | 4604 | 640 | 2445.2 | 842.344 | 0.535055 | 0.459111 | 3(Loss) | true |
| simdjson (ondemand) | 4304.88 | 0.415059 | 107.467ms | 4604 | 4890 | 87634.7 | 1019.94 | 0.0399596 | 0.560828 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17094.6 | 0.266697 | 105.802ms | 18245 | 2560 | 18864.5 | 1017.85 | 0.0345277 | 0.141078 | 1(Win) | true |
| Glaze | 13384.5 | 0 | 139.125ms | 18245 | 30 | 0 | 1300 | 0 | 0.1815 | 2(Loss) | true |
| Jsonifier (two-stage) | 12700.6 | 0.265271 | 144.498ms | 18245 | 160 | 2113.21 | 1370 | 0.642792 | 0.190535 | 3(Loss) | true |
| simdjson (ondemand) | 8529.31 | 0.384541 | 229.838ms | 18245 | 40 | 2461.54 | 2040 | 0 | 0.286174 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18445 | 0.975463 | 100.76ms | 18245 | 30 | 2540.23 | 943.333 | 0.352113 | 0.131336 | 1(Win) | true |
| Glaze | 13989.8 | 0.223317 | 144.774ms | 18245 | 320 | 2468.65 | 1243.75 | 0.200602 | 0.172986 | 2(Loss) | true |
| Jsonifier (two-stage) | 13260.1 | 0.139587 | 157.125ms | 18245 | 320 | 1073.57 | 1312.19 | 0.49763 | 0.182564 | 3(Loss) | true |
| simdjson (ondemand) | 8729.9 | 0.172991 | 220.298ms | 18245 | 160 | 1902.12 | 1993.12 | 0.093985 | 0.279716 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 303.532 | 0.191593 | 400.428ms | 1219 | 40 | 2153.85 | 3830 | 0 | 8.09364 | 1(Win) | true |
| Jsonifier (two-stage) | 289.907 | 0.138924 | 409.291ms | 1219 | 30 | 931.034 | 4010 | 0.165975 | 8.47536 | 2(Loss) | true |
| simdjson (ondemand) | 196.042 | 0.202072 | 595.831ms | 1219 | 40 | 5743.59 | 5930 | 0.112296 | 12.5531 | 3(Loss) | true |
| Glaze | 181.173 | 0.107851 | 644.121ms | 1219 | 30 | 1436.78 | 6416.67 | 0.259067 | 13.6114 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 389.457 | 0.134585 | 335.054ms | 1219 | 80 | 1291.14 | 2985 | 0.083682 | 6.29811 | 1(Win) | true |
| Jsonifier (two-stage) | 360.614 | 0.148517 | 349.272ms | 1219 | 80 | 1833.86 | 3223.75 | 0.19425 | 6.819 | 2(Loss) | true |
| simdjson (ondemand) | 327.819 | 0.110782 | 382.716ms | 1219 | 320 | 4938.87 | 3546.25 | 0.0528448 | 7.49563 | 3(Loss) | true |
| Glaze | 265.342 | 0.100231 | 467.457ms | 1219 | 80 | 1542.72 | 4381.25 | 0.0285388 | 9.26871 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1543.83 | 0.264717 | 89.499ms | 1251 | 4890 | 20463.7 | 772.781 | 0.21376 | 1.54959 | 1(Win) | true |
| Glaze | 742.659 | 0.185724 | 157.662ms | 1181 | 640 | 5077.37 | 1516.56 | 0.0618557 | 3.27062 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1608.15 | 0.527387 | 77.9703ms | 1251 | 160 | 2449.29 | 741.875 | 0.0841751 | 1.48445 | 1(Win) | true |
| Glaze | 761.764 | 0.277684 | 151.133ms | 1181 | 4890 | 82427 | 1478.53 | 0.17814 | 3.18988 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 520.779 | 0.142416 | 410.968ms | 2157 | 80 | 2531.65 | 3950 | 0.253807 | 4.72682 | 1(Win) | true |
| Jsonifier | 483.875 | 0.138744 | 439.601ms | 2157 | 80 | 2783.23 | 4251.25 | 0.205399 | 5.08329 | 2(Loss) | true |
| simdjson (ondemand) | 339.102 | 0.127635 | 615.693ms | 2157 | 80 | 4795.89 | 6066.25 | 0.0206101 | 7.26073 | 3(Loss) | true |
| Glaze | 317.45 | 0.176473 | 667.298ms | 2157 | 40 | 5230.77 | 6480 | 0.0514668 | 7.7596 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 656.983 | 0.440351 | 338.133ms | 2157 | 1280 | 243333 | 3131.09 | 0.124913 | 3.73716 | 1(Win) | true |
| Jsonifier | 591.273 | 0.271363 | 368.633ms | 2157 | 2560 | 228174 | 3479.06 | 0.0944032 | 4.15564 | 2(Loss) | true |
| simdjson (ondemand) | 575.808 | 0.200139 | 389.366ms | 2157 | 40 | 2044.87 | 3572.5 | 0.445173 | 4.26038 | 3(Loss) | true |
| Glaze | 465.929 | 0.129507 | 522.441ms | 2157 | 40 | 1307.69 | 4415 | 0.113122 | 5.28281 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2402.09 | 0.431053 | 106.267ms | 2566 | 80 | 1542.72 | 1018.75 | 0.122549 | 1.00343 | 1(Win) | true |
| Glaze | 1403.45 | 0.309363 | 173.284ms | 2507 | 4890 | 135819 | 1703.56 | 0.109732 | 1.73788 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2636.71 | 0.405865 | 96.4765ms | 2566 | 4890 | 69384.2 | 928.098 | 0.525969 | 0.90997 | 1(Win) | true |
| Glaze | 1472.43 | 0.294862 | 163.64ms | 2507 | 80 | 1833.86 | 1623.75 | 0.230415 | 1.65636 | 2(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1941.59 | 0.255956 | 63.2509ms | 1219 | 160 | 375.786 | 598.75 | 0 | 1.21591 | 1(Win) | true |
| Jsonifier (two-stage) | 1923.27 | 0.10054 | 64.7552ms | 1219 | 1280 | 472.726 | 604.453 | 0.527128 | 1.23088 | 2(Loss) | true |
| Glaze | 1086.35 | 0.411195 | 120.66ms | 1219 | 4890 | 94682.9 | 1070.12 | 0.684668 | 2.21962 | 3(Loss) | true |
| simdjson (ondemand) | 1063.83 | 0.363166 | 122.005ms | 1219 | 2560 | 40319 | 1092.77 | 0.34554 | 2.27134 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3412.93 | 0.807285 | 37.1562ms | 1219 | 320 | 2419.67 | 340.625 | 0.365631 | 0.669729 | 1(Win) | true |
| Jsonifier (two-stage) | 3160.32 | 0.313355 | 40.5055ms | 1219 | 2560 | 3401.4 | 367.852 | 0.28754 | 0.728715 | 2(Loss) | true |
| simdjson (ondemand) | 2516.98 | 0.833949 | 50.8384ms | 1219 | 160 | 2373.82 | 461.875 | 0.681199 | 0.928902 | 3(Loss) | true |
| Glaze | 2322.21 | 0.368633 | 55.5338ms | 1219 | 4890 | 16653.3 | 500.613 | 0.165884 | 1.00916 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3155.63 | 0.755778 | 68.0478ms | 2157 | 2560 | 62137.9 | 651.875 | 0.0598874 | 0.752679 | 1(Win) | true |
| Jsonifier | 2913.96 | 0.187434 | 75.5139ms | 2157 | 320 | 560.247 | 705.938 | 0.0442478 | 0.819809 | 2(Loss) | true |
| simdjson (ondemand) | 1829.53 | 0.302827 | 117.155ms | 2157 | 160 | 1854.95 | 1124.38 | 0.717439 | 1.32249 | 3(Loss) | true |
| Glaze | 1807.37 | 0.360553 | 118.034ms | 2157 | 4890 | 82348 | 1138.16 | 0.188807 | 1.33697 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5032.6 | 0.777766 | 45.0115ms | 2157 | 80 | 808.544 | 408.75 | 0.306748 | 0.463844 | 1(Win) | true |
| Jsonifier | 4421.59 | 0.286224 | 49.918ms | 2157 | 1280 | 2269.69 | 465.234 | 0.61749 | 0.527993 | 2(Loss) | true |
| simdjson (ondemand) | 3953.74 | 0.744103 | 55.0784ms | 2157 | 4890 | 73292.6 | 520.286 | 0.341489 | 0.594049 | 3(Loss) | true |
| Glaze | 3723.21 | 1.01691 | 60.1967ms | 2157 | 80 | 2525.32 | 552.5 | 0.454545 | 0.628865 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1620.78 | 0.535998 | 210.227ms | 3450 | 30 | 3551.72 | 2030 | 0.827815 | 1.50043 | 1(Win) | true |
| Jsonifier (two-stage) | 1427.1 | 0.304854 | 243.048ms | 3450 | 4890 | 241559 | 2305.5 | 0.032476 | 1.71367 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1090.37 | 0.262331 | 297.646ms | 3450 | 40 | 2506.41 | 3017.5 | 0.192944 | 2.24825 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1084.08 | 0.277933 | 320.908ms | 3450 | 40 | 2846.15 | 3035 | 0.0548847 | 2.26235 | 3(Tie) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1976.6 | 0.361407 | 204.012ms | 3450 | 4890 | 176970 | 1664.56 | 0.323397 | 1.23113 | 1(Win) | true |
| Jsonifier (two-stage) | 1650.25 | 0.300514 | 235.522ms | 3450 | 80 | 2871.84 | 1993.75 | 0.808458 | 1.47963 | 2(Loss) | true |
| Glaze | 1441.08 | 0.471301 | 274.153ms | 3450 | 1280 | 148206 | 2283.12 | 0.00684416 | 1.69842 | 3(Loss) | true |
| simdjson (ondemand) | 1249.43 | 0.332421 | 315.248ms | 3450 | 30 | 2298.85 | 2633.33 | 0 | 1.96688 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12169.2 | 0.739761 | 30.344ms | 3450 | 4890 | 19561.5 | 270.368 | 0.281416 | 0.184808 | 1(Win) | true |
| Glaze | 4295.62 | 0.253142 | 80.9258ms | 3450 | 640 | 2406.01 | 765.938 | 0.203583 | 0.553718 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15850.3 | 0.356493 | 24.1603ms | 3450 | 1280 | 700.932 | 207.578 | 0.0376223 | 0.137106 | 1(Win) | true |
| Glaze | 5414.19 | 0.565255 | 65.581ms | 3450 | 2560 | 30206.5 | 607.695 | 0.0321295 | 0.434085 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1731.44 | 0.343066 | 240.602ms | 4321 | 40 | 2666.67 | 2380 | 0.280899 | 1.41082 | 1(Win) | true |
| Jsonifier (two-stage) | 1640.97 | 0.364186 | 267.82ms | 4321 | 2560 | 214118 | 2511.21 | 0.00155555 | 1.4928 | 2(Loss) | true |
| simdjson (ondemand) | 1327.73 | 0.368025 | 318.558ms | 4321 | 1280 | 167000 | 3103.67 | 0.082998 | 1.84994 | 3(Loss) | true |
| Glaze | 1300.36 | 0.409711 | 316.671ms | 4321 | 1280 | 215777 | 3168.98 | 0.0862111 | 1.88771 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2029.96 | 0.419194 | 240.98ms | 4321 | 30 | 2172.41 | 2030 | 0.490196 | 1.20301 | 1(Win) | true |
| Jsonifier (two-stage) | 1949.53 | 0.185174 | 262.824ms | 4321 | 160 | 2451.26 | 2113.75 | 0.177725 | 1.25229 | 2(Loss) | true |
| Glaze | 1648.33 | 0.142314 | 309.791ms | 4321 | 80 | 1012.66 | 2500 | 0.695134 | 1.48636 | 3(Loss) | true |
| simdjson (ondemand) | 1499.85 | 0.144142 | 326.539ms | 4321 | 160 | 2509.43 | 2747.5 | 0.0909091 | 1.63452 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7765.38 | 0.455275 | 71.7792ms | 4654 | 320 | 2166.83 | 571.562 | 0.494505 | 0.308072 | 1(Win) | true |
| Glaze | 4161 | 0.935702 | 103.646ms | 4654 | 30 | 2988.51 | 1066.67 | 0.628931 | 0.581922 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11016.4 | 0.173432 | 43.9453ms | 4654 | 1280 | 624.945 | 402.891 | 0.444015 | 0.209851 | 1(Win) | true |
| Glaze | 5015.14 | 0.496453 | 88.5084ms | 4654 | 80 | 1544.3 | 885 | 0 | 0.477356 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5304.06 | 0.183098 | 65.4401ms | 3450 | 1280 | 1651.19 | 620.312 | 0.404654 | 0.44358 | 1(Win) | true |
| simdjson (ondemand) | 3814.7 | 0.631514 | 93.2201ms | 3450 | 80 | 2373.42 | 862.5 | 0.58309 | 0.622543 | 2(Loss) | true |
| Jsonifier | 3421.7 | 0.283245 | 104.006ms | 3450 | 320 | 2373.73 | 961.562 | 0.226978 | 0.702826 | 3(Loss) | true |
| Glaze | 2596.59 | 0.32634 | 129.51ms | 3450 | 4890 | 83614.7 | 1267.12 | 0.136396 | 0.933026 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6200.57 | 0.500461 | 63.434ms | 3450 | 320 | 2256.66 | 530.625 | 0 | 0.377833 | 1(Win) | true |
| Jsonifier | 3780.45 | 0.207672 | 98.5875ms | 3450 | 640 | 2090.67 | 870.312 | 0.535714 | 0.635786 | 2(Loss) | true |
| Glaze | 2860.25 | 0.243361 | 133.657ms | 3450 | 320 | 2507.74 | 1150.31 | 0.243902 | 0.844876 | 3(Loss) | true |
| simdjson (ondemand) | 2485.5 | 0.287998 | 91.6638ms | 3450 | 160 | 2325.47 | 1323.75 | 0.094518 | 0.973656 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5977.63 | 0.398443 | 73.8081ms | 4321 | 160 | 1207.15 | 689.375 | 0.638686 | 0.396056 | 1(Win) | true |
| simdjson (ondemand) | 4606.69 | 0.132077 | 95.9611ms | 4321 | 640 | 893.364 | 894.531 | 0.19251 | 0.521271 | 2(Loss) | true |
| Jsonifier | 3849.97 | 0.56097 | 110.1ms | 4321 | 2560 | 92293.7 | 1070.35 | 0.519169 | 0.627881 | 3(Loss) | true |
| Glaze | 2810.15 | 0.539846 | 146.904ms | 4321 | 1280 | 80215.4 | 1466.41 | 0.0853151 | 0.863598 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6954.98 | 0.583346 | 71.0352ms | 4321 | 80 | 955.696 | 592.5 | 0 | 0.339629 | 1(Win) | true |
| simdjson (ondemand) | 5470.5 | 0.1852 | 90.0434ms | 4321 | 1280 | 2491.18 | 753.281 | 0.0622665 | 0.437294 | 2(Loss) | true |
| Jsonifier | 4059.93 | 0.563322 | 119.778ms | 4321 | 40 | 1307.69 | 1015 | 0.163934 | 0.591449 | 3(Loss) | true |
| Glaze | 3403.88 | 0.142517 | 131.858ms | 4321 | 320 | 952.586 | 1210.62 | 0.513611 | 0.710801 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1660.36 | 0.165714 | 167.577ms | 2889 | 320 | 2419.67 | 1659.38 | 0.18797 | 1.46725 | 1(Win) | true |
| simdjson (ondemand) | 1558.79 | 0.424328 | 181.774ms | 2889 | 40 | 2250 | 1767.5 | 0.236295 | 1.55556 | 2(Loss) | true |
| Glaze | 1361.7 | 0.388173 | 206.95ms | 2889 | 30 | 1850.57 | 2023.33 | 0 | 1.79148 | 3(Loss) | true |
| Jsonifier (two-stage) | 1345.42 | 0.138274 | 219.845ms | 2889 | 320 | 2565.73 | 2047.81 | 0.167581 | 1.81521 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2010.15 | 0.263543 | 164.918ms | 2889 | 160 | 2087.66 | 1370.62 | 0.59633 | 1.20569 | 1(Win) | true |
| simdjson (ondemand) | 1730.09 | 0.152986 | 176.901ms | 2889 | 160 | 949.686 | 1592.5 | 0.234926 | 1.40933 | 2(Loss) | true |
| Glaze | 1551.39 | 0.13705 | 196.804ms | 2889 | 320 | 1895.67 | 1775.94 | 0.333216 | 1.57293 | 3(Loss) | true |
| Jsonifier (two-stage) | 1538.66 | 0.177135 | 198.377ms | 2889 | 160 | 1609.67 | 1790.62 | 0.244927 | 1.58511 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5689.4 | 0.671141 | 39.5485ms | 2963 | 30 | 333.333 | 496.667 | 0 | 0.387513 | 1(Win) | true |
| Glaze | 4182.16 | 0.836107 | 70.8753ms | 2963 | 4890 | 156061 | 675.665 | 0.0576974 | 0.56566 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10158.5 | 0.293598 | 31.3725ms | 2963 | 2560 | 1707.45 | 278.164 | 0.295775 | 0.220645 | 1(Win) | true |
| Glaze | 4990.26 | 0.662252 | 60.2388ms | 2963 | 160 | 2250 | 566.25 | 0 | 0.47322 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1944.11 | 0.233476 | 191.202ms | 3808 | 4890 | 93013.2 | 1868 | 0.153056 | 1.25414 | 1(Win) | true |
| Jsonifier | 1820.35 | 0.124125 | 206.076ms | 3808 | 160 | 981.132 | 1995 | 0.125156 | 1.34424 | 2(Loss) | true |
| Jsonifier (two-stage) | 1658.25 | 0.289806 | 222.869ms | 3808 | 4890 | 196980 | 2190.02 | 0.0578934 | 1.4738 | 3(Loss) | true |
| Glaze | 1573.82 | 0.105582 | 251.004ms | 3808 | 160 | 949.686 | 2307.5 | 0.431499 | 1.55393 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2158.45 | 0.283469 | 184.77ms | 3808 | 320 | 7279 | 1682.5 | 0.0743494 | 1.12693 | 1(Win) | true |
| Jsonifier | 2037.36 | 0.23983 | 197.047ms | 3808 | 80 | 1462.03 | 1782.5 | 0.422535 | 1.19625 | 2(Loss) | true |
| Jsonifier (two-stage) | 1898.04 | 0.484187 | 211.016ms | 3808 | 30 | 2574.71 | 1913.33 | 0.173913 | 1.28743 | 3(Loss) | true |
| Glaze | 1740.73 | 0.221432 | 235.43ms | 3808 | 80 | 1707.28 | 2086.25 | 0.059952 | 1.40469 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6912.07 | 0.21104 | 63.5824ms | 4300 | 640 | 1003.3 | 593.281 | 0.0789474 | 0.342936 | 1(Win) | true |
| Glaze | 3764.11 | 0.465957 | 122.853ms | 4300 | 4890 | 126013 | 1089.45 | 0.482292 | 0.641319 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7368.08 | 0.49864 | 66.5776ms | 4300 | 320 | 2464.64 | 556.562 | 0.613839 | 0.320919 | 1(Win) | true |
| Glaze | 4780.53 | 0.322341 | 89.9895ms | 4300 | 320 | 2446.61 | 857.812 | 0.109409 | 0.500896 | 2(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6689.32 | 0.43975 | 44.9546ms | 2889 | 320 | 1049.76 | 411.875 | 0.151976 | 0.345354 | 1(Win) | true |
| simdjson (ondemand) | 4951.71 | 0.2492 | 59.683ms | 2889 | 1280 | 2460.88 | 556.406 | 0.502934 | 0.477141 | 2(Loss) | true |
| Jsonifier | 3823.3 | 0.445278 | 84.0079ms | 2889 | 160 | 1647.41 | 720.625 | 0.431779 | 0.624935 | 3(Loss) | true |
| Glaze | 2932 | 0.291509 | 100.847ms | 2889 | 320 | 2401.16 | 939.688 | 0.166003 | 0.82139 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7222.06 | 0.533673 | 42.3885ms | 2889 | 4890 | 20269 | 381.493 | 0.354895 | 0.318632 | 1(Win) | true |
| simdjson (ondemand) | 5317.57 | 0.416279 | 83.6926ms | 2889 | 320 | 1488.64 | 518.125 | 0.240674 | 0.440159 | 2(Loss) | true |
| Jsonifier | 4095.95 | 0.272246 | 72.8534ms | 2889 | 640 | 2146.3 | 672.656 | 0.0696379 | 0.581114 | 3(Loss) | true |
| Glaze | 3142.59 | 0.13479 | 96.3156ms | 2889 | 1280 | 1787.5 | 876.719 | 0.124911 | 0.763572 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7245.07 | 0.192055 | 54.046ms | 3808 | 640 | 593.114 | 501.25 | 0.124533 | 0.323877 | 1(Win) | true |
| simdjson (ondemand) | 5830.96 | 0.266534 | 80.6772ms | 3808 | 640 | 1763.6 | 622.812 | 0.150754 | 0.406531 | 2(Loss) | true |
| Jsonifier | 4355.73 | 0.449775 | 89.8628ms | 3808 | 160 | 2250 | 833.75 | 0 | 0.550676 | 3(Loss) | true |
| Glaze | 3502.44 | 0.369013 | 120.451ms | 3808 | 160 | 2342.37 | 1036.88 | 0.539568 | 0.68867 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8019.91 | 0.44365 | 49.6705ms | 3808 | 4890 | 19735.3 | 452.822 | 0.531137 | 0.291003 | 1(Win) | true |
| simdjson (ondemand) | 6027.54 | 0.252761 | 66.6877ms | 3808 | 160 | 371.069 | 602.5 | 0.413223 | 0.394617 | 2(Loss) | true |
| Jsonifier | 4600.59 | 0.329339 | 90.3042ms | 3808 | 160 | 1081.37 | 789.375 | 0.238095 | 0.520547 | 3(Loss) | true |
| Glaze | 3698.63 | 0.228731 | 104.244ms | 3808 | 320 | 1614.03 | 981.875 | 0 | 0.65192 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1495.82 | 0.393071 | 300.144ms | 4557 | 2560 | 333871 | 2905.35 | 0.311547 | 1.63739 | 1(Win) | true |
| Jsonifier | 1478.13 | 0.252995 | 297.066ms | 4557 | 4890 | 270560 | 2940.12 | 0.0144251 | 1.65986 | 2(Loss) | true |
| Jsonifier (two-stage) | 1375.28 | 0.272885 | 341.756ms | 4557 | 40 | 2974.36 | 3160 | 0.105374 | 1.78623 | 3(Loss) | true |
| simdjson (ondemand) | 1199.69 | 0.184587 | 379.729ms | 4557 | 40 | 1788.46 | 3622.5 | 0.34626 | 2.04713 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1899.2 | 0.191611 | 265.761ms | 4557 | 640 | 12303.8 | 2288.28 | 0.0478207 | 1.28844 | 1(Win) | true |
| Glaze | 1836.29 | 0.369877 | 271.802ms | 4557 | 30 | 2298.85 | 2366.67 | 0.141044 | 1.33164 | 2(Loss) | true |
| Jsonifier (two-stage) | 1705.11 | 0.220645 | 315.677ms | 4557 | 80 | 2530.06 | 2548.75 | 0.245821 | 1.43662 | 3(Loss) | true |
| simdjson (ondemand) | 1376.37 | 0.275153 | 354.489ms | 4557 | 40 | 3019.23 | 3157.5 | 0.664187 | 1.78166 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9248.87 | 0.260433 | 62.6475ms | 4743 | 640 | 1038.24 | 489.062 | 0.384862 | 0.253027 | 1(Win) | true |
| Glaze | 4955.32 | 0.286359 | 93.6729ms | 4743 | 320 | 2186.42 | 912.812 | 0.0342231 | 0.482905 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18905.5 | 0.403466 | 27.3089ms | 4743 | 2560 | 2385.54 | 239.258 | 0.503574 | 0.116643 | 1(Win) | true |
| Glaze | 6771.69 | 0.321853 | 80.5634ms | 4743 | 1280 | 5916.12 | 667.969 | 0 | 0.350608 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1571.13 | 0.0817853 | 339.637ms | 5312 | 320 | 2225.31 | 3224.38 | 0.135501 | 1.56129 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1505.82 | 0.677779 | 349.094ms | 5312 | 640 | 332755 | 3364.22 | 0.208565 | 1.63086 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1487.57 | 0.334035 | 345.052ms | 5312 | 2560 | 331275 | 3405.51 | 0.129448 | 1.65088 | 2(Tie) | true |
| simdjson (ondemand) | 1430.04 | 0.164837 | 373.958ms | 5312 | 80 | 2727.85 | 3542.5 | 0.211268 | 1.71945 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1884.12 | 0.161978 | 313.859ms | 5312 | 80 | 1517.41 | 2688.75 | 0.139276 | 1.30066 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1881.49 | 0.278552 | 311.268ms | 5312 | 40 | 2250 | 2692.5 | 0.0929368 | 1.29876 | 1(Tie) | true |
| Jsonifier (two-stage) | 1829.34 | 0.218635 | 316.545ms | 5312 | 4890 | 179258 | 2769.26 | 0.409983 | 1.34054 | 3(Loss) | true |
| simdjson (ondemand) | 1650.14 | 0.239023 | 352.66ms | 5312 | 40 | 2153.85 | 3070 | 0 | 1.48487 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8047.91 | 0.621724 | 73.4289ms | 5865 | 80 | 1493.67 | 695 | 0 | 0.295281 | 1(Win) | true |
| Glaze | 5102.84 | 0.325306 | 113.244ms | 5865 | 4890 | 62173.5 | 1096.11 | 0.212606 | 0.47374 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11186.6 | 0 | 54.2858ms | 5865 | 40 | 0 | 500 | 0 | 0.20954 | 1(Win) | true |
| Glaze | 6319.6 | 0.382829 | 92.7473ms | 5865 | 4890 | 56140.4 | 885.072 | 0.207122 | 0.37964 | 2(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7354.24 | 0.291893 | 63.2116ms | 4557 | 320 | 952.096 | 590.938 | 0.473684 | 0.319205 | 1(Win) | true |
| Jsonifier | 5208.17 | 0.345912 | 87.481ms | 4557 | 4890 | 40740.6 | 834.438 | 0.137426 | 0.459518 | 2(Loss) | true |
| simdjson (ondemand) | 5101.56 | 0.232027 | 87.7725ms | 4557 | 640 | 2500.39 | 851.875 | 0.510949 | 0.467679 | 3(Loss) | true |
| Glaze | 4867.64 | 0.153384 | 94.6594ms | 4557 | 640 | 1200.22 | 892.812 | 0.104895 | 0.493781 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8523.97 | 0.235183 | 58.9059ms | 4557 | 640 | 920.163 | 509.844 | 0.33598 | 0.275652 | 1(Win) | true |
| simdjson (ondemand) | 6219.53 | 0.475861 | 76.0493ms | 4557 | 80 | 884.494 | 698.75 | 0.178571 | 0.383525 | 2(Loss) | true |
| Jsonifier | 5823.64 | 0.164432 | 81.9658ms | 4557 | 2560 | 3854.63 | 746.25 | 0.0209424 | 0.41015 | 3(Loss) | true |
| Glaze | 5273.74 | 0.290431 | 90.2205ms | 4557 | 320 | 1832.97 | 824.062 | 0.0379363 | 0.453881 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7503.81 | 0.274662 | 70.4107ms | 5312 | 4890 | 16813.5 | 675.112 | 0.598832 | 0.316294 | 1(Win) | true |
| simdjson (ondemand) | 6163.85 | 0.198982 | 87.1837ms | 5312 | 640 | 1711.66 | 821.875 | 0.15186 | 0.389132 | 2(Loss) | true |
| Jsonifier | 5563.12 | 0.26837 | 95.1417ms | 5312 | 160 | 955.582 | 910.625 | 0.0685871 | 0.432507 | 3(Loss) | true |
| Glaze | 4813.22 | 0.376275 | 111.1ms | 5312 | 160 | 2509.43 | 1052.5 | 0.477327 | 0.502772 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8734.34 | 0.386133 | 65.4024ms | 5312 | 320 | 1605.02 | 580 | 0 | 0.26991 | 1(Win) | true |
| simdjson (ondemand) | 6850.38 | 0.552976 | 80.6658ms | 5312 | 4890 | 81772.7 | 739.509 | 0.267123 | 0.35006 | 2(Loss) | true |
| Jsonifier | 6066.97 | 0.642674 | 98.2123ms | 5312 | 80 | 2303.8 | 835 | 0 | 0.392875 | 3(Loss) | true |
| Glaze | 5123.56 | 0.440473 | 110.136ms | 5312 | 80 | 1517.41 | 988.75 | 0.126263 | 0.469856 | 4(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24630.7 | 0.210119 | 1869.92ms | 466906 | 2560 | 3.6938e+06 | 18078.1 | 0.0620524 | 0.100341 | 1(Win) | true |
| simdjson (ondemand) | 23058.3 | 0.141776 | 1964.11ms | 466906 | 4890 | 3.66536e+06 | 19310.9 | 0.11574 | 0.107119 | 2(Loss) | true |
| Glaze | 1912.35 | 0.240093 | 6047.88ms | 466906 | 160 | 5.00038e+07 | 232842 | 0.300459 | 1.29446 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24743.8 | 0.17358 | 1804.52ms | 466906 | 2560 | 2.49784e+06 | 17995.5 | 0.317054 | 0.099807 | 1(Win) | true |
| simdjson (ondemand) | 21597.7 | 0.709075 | 2096.75ms | 466906 | 160 | 3.4194e+06 | 20616.9 | 0.269077 | 0.114491 | 2(Loss) | true |
| Glaze | 1942.26 | 0.0965766 | 5919.21ms | 466906 | 1280 | 6.2748e+07 | 229257 | 0.78845 | 1.27457 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 3252.73 | 0.533529 | 5228.51ms | 699405 | 30 | 3.59087e+07 | 205060 | 0.290128 | 0.76103 | 1(Win) | true |
| Jsonifier | 2522.76 | 0.482631 | 6778.22ms | 699405 | 320 | 5.21056e+08 | 264394 | 0.142983 | 0.981 | 2(Loss) | true |
| simdjson (ondemand) | 1839.02 | 0.462526 | 5253.34ms | 767297 | 40 | 1.35483e+08 | 397902 | 0.30005 | 1.34601 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4575.89 | 0.36594 | 7567ms | 699405 | 80 | 2.27623e+07 | 145765 | 0.238967 | 0.540947 | 1(Win) | true |
| Glaze | 3338.75 | 0.136385 | 5189.91ms | 699405 | 640 | 4.75123e+07 | 199777 | 1.05699 | 0.741448 | 2(Loss) | true |
| simdjson (ondemand) | 1760.55 | 0.989548 | 5280.24ms | 767297 | 40 | 6.76648e+08 | 415638 | 0.197073 | 1.40589 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4550.84 | 0.82138 | 6937.67ms | 631514 | 40 | 4.7264e+07 | 132340 | 0.115998 | 0.543908 | 1(Win) | true |
| Glaze | 2544.78 | 0.177239 | 6237.08ms | 631514 | 320 | 5.63035e+07 | 236664 | 0.635554 | 0.972806 | 2(Loss) | true |
