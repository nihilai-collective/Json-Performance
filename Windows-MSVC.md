# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512)
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26100 using the MSVC 19.52.37029.0 compiler).  

Latest results: (Dec 05, 2026)
#### Here are the commits we used:
----
| Jsonifier: [37d34a6](https://github.com/nihilai-collective/Jsonifier/commit/37d34a6)  
| Glaze: [bc55f19d](https://github.com/stephenberry/glaze/commit/bc55f19d)  
| simdjson: [63f98b70f](https://github.com/simdjson/simdjson/commit/63f98b70f)  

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
* **Key Traversal Order:** Standard tests go in key order, `Reverse` tests go backwards, which hits single-pass forward-only decoders (simdjson On Demand) with an $O(N^2)$ penalty that hash/DOM-indexed ones dodge.

##### A Few Details
* **simdjson (ondemand):** Includes the harness mapping layer (`include/common.hpp`). On MSVC it uses `find_field` / `find_field_unordered` instead, because of some pretty severe compiler overhead when instantiating `object::for_each`.
* **simdjson (reflection):** Not in this run, since this toolchain does not support P2996 static reflection yet.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. The Partial tests always use two-stage parsing.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 509.189 | 0.254925 | 178.933ms | 905 | 80 | 1493.67 | 1695 | 0.14771 | 4.76691 | 1(Win) | true |
| Glaze | 417.528 | 0.430999 | 212.304ms | 905 | 1280 | 101599 | 2067.11 | 0.322287 | 5.83911 | 2(Loss) | true |
| simdjson (ondemand) | 140.48 | 0.0908455 | 647.033ms | 905 | 80 | 2492.09 | 6143.75 | 0.101626 | 17.5094 | 3(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 608.544 | 0.464903 | 144.477ms | 905 | 4890 | 212591 | 1418.26 | 0.391254 | 3.9798 | 1(Win) | true |
| Glaze | 509.941 | 0.204214 | 175.665ms | 905 | 80 | 955.696 | 1692.5 | 0.147929 | 4.76834 | 2(Loss) | true |
| simdjson (ondemand) | 145.483 | 0.126422 | 614.868ms | 905 | 40 | 2250 | 5932.5 | 0.154755 | 16.8785 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 810.518 | 0.177378 | 110.472ms | 905 | 640 | 2283.23 | 1064.84 | 0.456958 | 2.96809 | 1(Win) | true |
| Glaze | 64.6574 | 1.23803 | 1408.89ms | 905 | 2560 | 6.9914e+07 | 13348.4 | 0.212907 | 38.1841 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1460.01 | 0.511041 | 77.3877ms | 905 | 4890 | 44628.1 | 591.145 | 0.41905 | 1.60926 | 1(Win) | true |
| Glaze | 447.189 | 0.440913 | 209.472ms | 905 | 30 | 2172.41 | 1930 | 0.17301 | 5.44803 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 629.11 | 0.106521 | 276.16ms | 1811 | 320 | 2736.58 | 2745.31 | 0.3064 | 3.89439 | 1(Win) | true |
| Glaze | 392.691 | 0.0438036 | 452.871ms | 1811 | 320 | 1187.7 | 4398.12 | 0.170237 | 6.25835 | 2(Loss) | true |
| simdjson (ondemand) | 162.271 | 0.294311 | 709.251ms | 1811 | 30 | 29436.8 | 10643.3 | 0.471995 | 15.1951 | 3(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 817.242 | 0.375088 | 238.256ms | 1811 | 30 | 1885.06 | 2113.33 | 0 | 2.98088 | 1(Win) | true |
| Glaze | 447.002 | 0.0742217 | 390.41ms | 1811 | 320 | 2631.66 | 3863.75 | 0.306402 | 5.48695 | 2(Loss) | true |
| simdjson (ondemand) | 316.157 | 0.269361 | 559.228ms | 1811 | 2560 | 554295 | 5462.81 | 0.0200257 | 7.7894 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 451.484 | 0.427207 | 431.748ms | 1997 | 1280 | 415678 | 4218.28 | 0.256239 | 5.41704 | 1(Win) | true |
| Glaze | 102.484 | 0.898574 | 1694.33ms | 1798 | 4890 | 1.10531e+08 | 16731.5 | 0.869701 | 24.1047 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 698.462 | 0.264157 | 283.122ms | 1997 | 4890 | 253689 | 2726.69 | 0.144212 | 3.50331 | 1(Win) | true |
| Glaze | 338.04 | 0.140955 | 552.49ms | 1798 | 40 | 2044.87 | 5072.5 | 0.213115 | 7.28051 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 822.109 | 0.15499 | 160.199ms | 1313 | 320 | 1783.31 | 1523.12 | 0.0820008 | 2.95147 | 1(Win) | true |
| Glaze | 327.634 | 0.0888634 | 377.856ms | 1313 | 160 | 1845.52 | 3821.88 | 0.0816993 | 7.46634 | 2(Loss) | true |
| simdjson (ondemand) | 255.041 | 0.201402 | 503.553ms | 1313 | 4890 | 478131 | 4909.69 | 0.141939 | 9.63822 | 3(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1327.69 | 0.416445 | 98.0878ms | 1313 | 160 | 2468.16 | 943.125 | 0.066313 | 1.80666 | 1(Win) | true |
| Glaze | 403.927 | 0 | 319.212ms | 1313 | 30 | 0 | 3100 | 0.107411 | 6.04422 | 2(Loss) | true |
| simdjson (ondemand) | 289.102 | 0.120402 | 448.01ms | 1313 | 80 | 2175.63 | 4331.25 | 0.144509 | 8.48786 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 575.051 | 0.30708 | 222.857ms | 1313 | 40 | 1788.46 | 2177.5 | 0.191718 | 4.21927 | 1(Win) | true |
| Glaze | 104.95 | 0.817609 | 1240.01ms | 1313 | 4890 | 4.65338e+07 | 11931.2 | 2.11955 | 23.5208 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1315.27 | 0.146732 | 108.686ms | 1313 | 1280 | 2497.83 | 952.031 | 0.016415 | 1.82802 | 1(Win) | true |
| Glaze | 659.039 | 0.326407 | 203.91ms | 1313 | 40 | 1538.46 | 1900 | 0.175131 | 3.70493 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 612.24 | 0.430514 | 680.946ms | 4215 | 640 | 511336 | 6565.62 | 0.0619136 | 4.01743 | 1(Win) | true |
| Glaze | 446.307 | 0.225435 | 856.651ms | 4215 | 30 | 12367.8 | 9006.67 | 0.221566 | 5.53207 | 2(Loss) | true |
| simdjson (ondemand) | 367.099 | 0.427599 | 1120.02ms | 4215 | 40 | 87692.3 | 10950 | 0.121618 | 6.71586 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1003.26 | 0.204952 | 509.954ms | 4215 | 30 | 2022.99 | 4006.67 | 0.417711 | 2.44784 | 1(Win) | true |
| Glaze | 716.89 | 0.281637 | 674.662ms | 4215 | 1280 | 319213 | 5607.19 | 0.142319 | 3.43536 | 2(Loss) | true |
| simdjson (ondemand) | 476.202 | 0.45415 | 981.995ms | 4215 | 160 | 235143 | 8441.25 | 0.0148104 | 5.18145 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 435.508 | 0.195403 | 896.96ms | 4215 | 30 | 9758.62 | 9230 | 0.216216 | 5.66181 | 1(Win) | true |
| Glaze | 325.452 | 1.79571 | 1277.43ms | 4215 | 1280 | 6.29655e+07 | 12351.2 | 2.03428 | 7.5903 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3893.21 | 0.359753 | 125.578ms | 4215 | 160 | 2207.55 | 1032.5 | 1.43198 | 0.617153 | 1(Win) | true |
| Glaze | 1615.16 | 0.128392 | 274.085ms | 4215 | 160 | 1633.65 | 2488.75 | 0.352823 | 1.51805 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 713.803 | 0.226221 | 170.294ms | 1213 | 160 | 2150.55 | 1620.62 | 0.11583 | 3.38812 | 1(Win) | true |
| Glaze | 293.967 | 0.479975 | 396.54ms | 1213 | 1280 | 456636 | 3935.16 | 0.0079406 | 8.31459 | 2(Loss) | true |
| simdjson (ondemand) | 228.644 | 0.285623 | 508.575ms | 1213 | 2560 | 534597 | 5059.41 | 0.315225 | 10.7604 | 3(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1154.19 | 0.349613 | 103.888ms | 1213 | 4890 | 60041.9 | 1002.27 | 0.113584 | 2.07847 | 1(Win) | true |
| Glaze | 347.389 | 0.255544 | 342.142ms | 1213 | 30 | 2172.41 | 3330 | 0.1002 | 7.00478 | 2(Loss) | true |
| simdjson (ondemand) | 262.092 | 0.0877828 | 454.992ms | 1213 | 80 | 1200.95 | 4413.75 | 0.198638 | 9.38427 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 560.65 | 0.433694 | 222.16ms | 1213 | 30 | 2402.3 | 2063.33 | 0.324149 | 4.34831 | 1(Win) | true |
| Glaze | 107.844 | 0.17273 | 1088.85ms | 1213 | 30 | 10298.9 | 10726.7 | 0.525502 | 22.872 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1422.67 | 0.232511 | 92.483ms | 1213 | 320 | 1143.81 | 813.125 | 0.0769231 | 1.6773 | 1(Win) | true |
| Glaze | 601.329 | 0.24888 | 210.278ms | 1213 | 80 | 1833.86 | 1923.75 | 0.0650195 | 4.05138 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 676.901 | 1.09543 | 6881.4ms | 94653 | 640 | 1.36573e+09 | 133355 | 0.00210908 | 3.65647 | 1(Win) | true |
| Jsonifier (two-stage) | 645.084 | 0.61719 | 7135.53ms | 94653 | 2560 | 1.90947e+09 | 139932 | 0.169966 | 3.83686 | 2(Loss) | true |
| simdjson (ondemand) | 605.26 | 0.737218 | 7673.26ms | 94653 | 1280 | 1.54734e+09 | 149139 | 0.521939 | 4.08951 | 3(Loss) | true |
| Glaze | 569.578 | 0.402387 | 8112.12ms | 94653 | 2560 | 1.0411e+09 | 158483 | 0.874795 | 4.34579 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1200.89 | 0.137906 | 9617.25ms | 94653 | 1280 | 1.37544e+07 | 75167.9 | 0.897132 | 2.06084 | 1(Win) | true |
| Jsonifier (two-stage) | 1131.3 | 0.510899 | 5074.82ms | 94653 | 80 | 1.32945e+07 | 79791.2 | 0.423196 | 2.1874 | 2(Loss) | true |
| simdjson (ondemand) | 1011.33 | 0.229364 | 5616.54ms | 94653 | 640 | 2.68234e+07 | 89256.9 | 0.311165 | 2.44723 | 3(Loss) | true |
| Glaze | 926.766 | 0.494716 | 5835.68ms | 94653 | 80 | 1.85751e+07 | 97401.2 | 0.659119 | 2.67064 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9666.99 | 0.450736 | 946.126ms | 94653 | 2560 | 4.53494e+06 | 9337.77 | 0.199978 | 0.255003 | 1(Win) | true |
| Glaze | 4147.4 | 0.543153 | 2202.59ms | 94653 | 4890 | 6.83395e+07 | 21765 | 0.265835 | 0.596046 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10035.4 | 0.0555864 | 939.392ms | 94653 | 80 | 2000 | 8995 | 0.552792 | 0.245876 | 1(Win) | true |
| Glaze | 4680.97 | 0.374967 | 1936.2ms | 94653 | 640 | 3.34629e+06 | 19284.1 | 0.897646 | 0.528073 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 870.329 | 0.558401 | 7092.56ms | 124597 | 1280 | 7.43963e+08 | 136529 | 0.499112 | 2.84371 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 838.769 | 1.37682 | 7300.15ms | 124597 | 320 | 1.2174e+09 | 141666 | 1.0384 | 2.95093 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 820.253 | 0.798883 | 7492.07ms | 124597 | 640 | 8.57168e+08 | 144864 | 1.2395 | 3.01748 | 2(Tie) | true |
| Glaze | 707.9 | 0.804627 | 8730.61ms | 124597 | 640 | 1.16746e+09 | 167856 | 0.58199 | 3.49659 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1339.53 | 0.123795 | 5642.38ms | 124597 | 1280 | 1.54356e+07 | 88706.5 | 0.465918 | 1.84761 | 1(Win) | true |
| Jsonifier (two-stage) | 1301.54 | 0.227073 | 5774.09ms | 124597 | 320 | 1.37526e+07 | 91295.9 | 0.0661063 | 1.90154 | 2(Loss) | true |
| simdjson (ondemand) | 1290.87 | 0.26881 | 5750.58ms | 124597 | 320 | 1.95924e+07 | 92050 | 0.34441 | 1.91716 | 3(Loss) | true |
| Glaze | 1139.23 | 0.485658 | 6610.17ms | 124597 | 40 | 1.02638e+07 | 104302 | 1.05066 | 2.17237 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9761.45 | 0.508239 | 1355.8ms | 136037 | 1280 | 5.84025e+06 | 13290.5 | 0.398362 | 0.253009 | 1(Win) | true |
| Glaze | 3515.91 | 0.930157 | 3656.72ms | 136076 | 40 | 4.71477e+06 | 36910 | 0.190011 | 0.703442 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10130.6 | 0.371567 | 1332.33ms | 136037 | 640 | 1.4491e+06 | 12806.2 | 0.0830362 | 0.2438 | 1(Win) | true |
| Glaze | 3889.11 | 0.3013 | 3387.6ms | 136076 | 320 | 3.23453e+06 | 33368.1 | 0.490196 | 0.635994 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 481.596 | 1.30581 | 6801.08ms | 2251027 | 30 | 1.01642e+11 | 4.45757e+06 | 0.22458 | 5.14078 | 1(Win) | true |
| Jsonifier (two-stage) | 417.846 | 1.06327 | 7715.47ms | 2251027 | 30 | 8.95228e+10 | 5.13765e+06 | 0.65646 | 5.92512 | 2(Loss) | true |
| simdjson (ondemand) | 181.936 | 0.975087 | 8328.63ms | 2251027 | 30 | 3.9713e+11 | 1.17995e+07 | 1.45273 | 13.608 | 3(Loss) | true |
| Glaze | 159.39 | 0.364068 | 9316.69ms | 2251027 | 30 | 7.21318e+10 | 1.34685e+07 | 1.34382 | 15.5332 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 585.972 | 1.22678 | 6633.71ms | 2251027 | 30 | 6.05985e+10 | 3.66357e+06 | 0.946485 | 4.22514 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 578.576 | 0.776242 | 6685.68ms | 2251027 | 80 | 6.63628e+10 | 3.7104e+06 | 0.435875 | 4.27912 | 1(Tie) | true |
| simdjson (ondemand) | 187.836 | 0.223726 | 8583.81ms | 2251027 | 30 | 1.96135e+10 | 1.14288e+07 | 0.420733 | 13.1807 | 3(Loss) | true |
| Glaze | 169.967 | 1.22621 | 9449.76ms | 2251027 | 30 | 7.19592e+11 | 1.26304e+07 | 0.335046 | 14.5665 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1067.88 | 0.177404 | 5757.77ms | 2090326 | 30 | 3.29025e+08 | 1.86677e+06 | 0.371893 | 2.31831 | 1(Win) | true |
| Glaze | 618.029 | 0.315688 | 10222.8ms | 2090234 | 40 | 4.14713e+09 | 3.22542e+06 | 0.131592 | 4.00583 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1315.16 | 0.185713 | 9449.63ms | 2090326 | 40 | 3.16968e+08 | 1.51578e+06 | 0.502032 | 1.88246 | 1(Win) | true |
| Glaze | 773.419 | 0.292273 | 8003.86ms | 2090234 | 160 | 9.07944e+09 | 2.57739e+06 | 0.0188453 | 3.20109 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1114.68 | 1.15524 | 6884.48ms | 5373214 | 80 | 2.25634e+11 | 4.59711e+06 | 0.402134 | 2.22107 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1112.47 | 1.05968 | 6822.11ms | 5373214 | 80 | 1.90605e+11 | 4.60625e+06 | 1.66148 | 2.2255 | 1(Tie) | true |
| simdjson (ondemand) | 427.607 | 1.01948 | 8316.75ms | 5373214 | 30 | 4.47773e+11 | 1.19836e+07 | 0.69849 | 5.78996 | 3(Loss) | true |
| Glaze | 371.671 | 0.289259 | 9608.87ms | 5373214 | 40 | 6.3619e+10 | 1.37872e+07 | 0.711079 | 6.66129 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 1371.14 | 0.686928 | 6797.77ms | 5373214 | 80 | 5.27254e+10 | 3.73726e+06 | 0.0804712 | 1.80565 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | 1350.04 | 1.23906 | 6764.3ms | 5373214 | 40 | 8.84749e+10 | 3.79566e+06 | 2.75046 | 1.83386 | -(Tie) | false |
| simdjson (ondemand) | 457.751 | 0.27472 | 8365.31ms | 5373214 | 30 | 2.83734e+10 | 1.11945e+07 | 1.83684 | 5.40869 | 3(Loss) | true |
| Glaze | 387.631 | 1.01717 | 9622.3ms | 5373214 | 30 | 5.42421e+11 | 1.32195e+07 | 0.0692435 | 6.38707 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2367.21 | 0.158978 | 8261.83ms | 6661989 | 80 | 1.45645e+09 | 2.6839e+06 | 0.569782 | 1.04583 | 1(Win) | true |
| Glaze | 1158.27 | 1.0906 | 8366.46ms | 6661897 | 40 | 1.43142e+11 | 5.48515e+06 | 0.663502 | 2.13744 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3618.61 | 0.694102 | 5441.16ms | 6661989 | 160 | 2.37625e+10 | 1.75575e+06 | 0.0575584 | 0.684181 | 1(Win) | true |
| Glaze | 2432.14 | 0.173347 | 8377.13ms | 6661897 | 40 | 8.20188e+08 | 2.61222e+06 | 0.502619 | 1.01795 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1426.9 | 0.243727 | 8430.95ms | 500299 | 160 | 1.06267e+08 | 334376 | 0.96511 | 1.73485 | 1(Win) | true |
| Jsonifier (two-stage) | 1085.5 | 0.262699 | 5768.03ms | 500299 | 40 | 5.33302e+07 | 439540 | 1.48305 | 2.28055 | 2(Loss) | true |
| Glaze | 601.231 | 0.321067 | 5099.17ms | 500299 | 80 | 5.19349e+08 | 793576 | 1.01085 | 4.11765 | 3(Loss) | true |
| simdjson (ondemand) | 511.191 | 0.358128 | 5923.86ms | 500299 | 40 | 4.46921e+08 | 933355 | 0.331624 | 4.84286 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1756.31 | 0.2116 | 8219.54ms | 500299 | 160 | 5.28694e+07 | 271661 | 0.647329 | 1.40949 | 1(Win) | true |
| Jsonifier (two-stage) | 1213.82 | 0.300383 | 5689.88ms | 500299 | 160 | 2.23059e+08 | 393074 | 0.998066 | 2.03948 | 2(Loss) | true |
| Glaze | 653.89 | 0.495348 | 9712.7ms | 500299 | 40 | 5.22555e+08 | 729668 | 0.351275 | 3.78615 | 3(Loss) | true |
| simdjson (ondemand) | 491.086 | 0.362432 | 6252.08ms | 500299 | 30 | 3.7198e+08 | 971567 | 0.020924 | 5.04142 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6643.2 | 0.163859 | 7242.1ms | 500299 | 1280 | 1.77277e+07 | 71821.2 | 0.390826 | 0.372509 | 1(Win) | true |
| Glaze | 2692.37 | 0.449298 | 8917.33ms | 500299 | 320 | 2.02865e+08 | 177212 | 0.214675 | 0.919336 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6559.85 | 0.298364 | 7587.36ms | 500299 | 320 | 1.50701e+07 | 72733.8 | 0.141124 | 0.377224 | 1(Win) | true |
| Glaze | 3169.72 | 0.166858 | 7798.51ms | 500299 | 320 | 2.01865e+07 | 150525 | 0.0033216 | 0.780899 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2330.07 | 0.694658 | 5969.38ms | 1151920 | 30 | 3.21789e+08 | 471470 | 0.851355 | 1.06244 | 1(Win) | true |
| Jsonifier | 2258.61 | 0.192928 | 6083.56ms | 1151920 | 160 | 1.40888e+08 | 486387 | 0.268482 | 1.09606 | 2(Loss) | true |
| Glaze | 1195.6 | 0.21389 | 5888.96ms | 1151920 | 320 | 1.23596e+09 | 918832 | 0.346418 | 2.07068 | 3(Loss) | true |
| simdjson (ondemand) | 1166.56 | 0.186616 | 6049.87ms | 1151920 | 80 | 2.47066e+08 | 941702 | 1.1393 | 2.12222 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2730.67 | 0.539835 | 5914.29ms | 1151920 | 80 | 3.77326e+08 | 402302 | 0.217026 | 0.906599 | 1(Win) | true |
| Jsonifier (two-stage) | 2646.64 | 0.434716 | 6058.42ms | 1151920 | 30 | 9.76763e+07 | 415077 | 0.298019 | 0.935363 | 2(Loss) | true |
| Glaze | 1298.93 | 0.262686 | 5757.33ms | 1151920 | 30 | 1.48069e+08 | 845737 | 0.245728 | 1.90597 | 3(Loss) | true |
| simdjson (ondemand) | 1082.21 | 0.297484 | 6657.53ms | 1151920 | 30 | 2.7357e+08 | 1.0151e+06 | 0.698702 | 2.28765 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3331.79 | 0.674067 | 5310.14ms | 1439562 | 30 | 2.31438e+08 | 412053 | 0.288007 | 0.742812 | 1(Win) | true |
| Glaze | 1751.7 | 0.433187 | 9838.23ms | 1439584 | 40 | 4.6107e+08 | 783750 | 1.28673 | 1.41311 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9874.59 | 0.220001 | 7266.44ms | 1439562 | 320 | 2.99379e+07 | 139031 | 0.183975 | 0.250645 | 1(Win) | true |
| Glaze | 5369 | 0.39784 | 6510.88ms | 1439584 | 40 | 4.13966e+07 | 255708 | 0.253862 | 0.461066 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1097.82 | 0.170924 | 4963.36ms | 56369 | 1280 | 8.96673e+06 | 48967.6 | 0.148952 | 2.25373 | 1(Win) | true |
| Jsonifier (two-stage) | 876.411 | 0.280743 | 6105.95ms | 56369 | 320 | 9.48927e+06 | 61338.4 | 0.633177 | 2.82316 | 2(Loss) | true |
| Glaze | 823.143 | 0.10048 | 6587.04ms | 56369 | 4890 | 2.1057e+07 | 65307.8 | 0.709665 | 3.00627 | 3(Loss) | true |
| simdjson (ondemand) | 691.3 | 0.396018 | 7844.94ms | 56369 | 160 | 1.51739e+07 | 77763.1 | 0.290903 | 3.58 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1577.45 | 0.105991 | 4003.57ms | 56369 | 4890 | 6.37999e+06 | 34078.9 | 0.144194 | 1.56801 | 1(Win) | true |
| Jsonifier (two-stage) | 1211.42 | 0.11652 | 4992.45ms | 56369 | 2560 | 6.84425e+06 | 44375.6 | 0.00677762 | 2.04218 | 2(Loss) | true |
| Glaze | 1133.89 | 0.215203 | 5380.23ms | 56369 | 1280 | 1.33243e+07 | 47409.9 | 0.423141 | 2.18198 | 3(Loss) | true |
| simdjson (ondemand) | 894.545 | 0.305196 | 6565.19ms | 56369 | 320 | 1.07642e+07 | 60095 | 0.253123 | 2.76649 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9039.97 | 0.155787 | 617.525ms | 56369 | 30 | 2574.71 | 5946.67 | 0.337458 | 0.272566 | 1(Win) | true |
| Glaze | 2727.43 | 0.1124 | 2045.67ms | 56369 | 30 | 14724.1 | 19710 | 0.236207 | 0.905873 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9804.01 | 0.233355 | 558.874ms | 56369 | 4890 | 800602 | 5483.23 | 0.139622 | 0.251094 | 1(Win) | true |
| Glaze | 2861.53 | 0.216421 | 1915.41ms | 56369 | 1280 | 2.11588e+06 | 18786.3 | 0.284056 | 0.863859 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1408.41 | 0.151813 | 5775.58ms | 83958 | 1280 | 9.53446e+06 | 56850.4 | 0.117634 | 1.75695 | 1(Win) | true |
| Jsonifier (two-stage) | 1323.52 | 0.0763996 | 6104.35ms | 83958 | 4890 | 1.04462e+07 | 60496.9 | 0.448393 | 1.86963 | 2(Loss) | true |
| Glaze | 1173.7 | 0.268113 | 6900.15ms | 83958 | 320 | 1.07052e+07 | 68219.1 | 0.19522 | 2.10839 | 3(Loss) | true |
| simdjson (ondemand) | 997.36 | 0.149119 | 7882.93ms | 83958 | 4890 | 7.00802e+07 | 80280.5 | 0.0846136 | 2.48132 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1829.63 | 0.119787 | 5012.36ms | 83958 | 2560 | 7.03492e+06 | 43762.1 | 0.376936 | 1.35224 | 1(Win) | true |
| Jsonifier (two-stage) | 1795.1 | 0.238858 | 5140.78ms | 83958 | 640 | 7.26448e+06 | 44603.9 | 0.266591 | 1.37822 | 2(Loss) | true |
| Glaze | 1572.17 | 0.231813 | 5643.23ms | 83958 | 640 | 8.92033e+06 | 50928.8 | 0.155483 | 1.5739 | 3(Loss) | true |
| simdjson (ondemand) | 1293.35 | 0.398414 | 6928.84ms | 83958 | 160 | 9.73383e+06 | 61908.1 | 0.262803 | 1.91345 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9093.03 | 0.0766354 | 1014.01ms | 94370 | 40 | 2301.28 | 9897.5 | 0.126135 | 0.27131 | 1(Win) | true |
| Glaze | 2606.76 | 0.125634 | 3498.63ms | 94370 | 40 | 75256.4 | 34525 | 0.168675 | 0.948957 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9569.19 | 0.100366 | 964.836ms | 94370 | 40 | 3564.1 | 9405 | 0.123894 | 0.257858 | 1(Win) | true |
| Glaze | 2779.76 | 0.256539 | 3278.96ms | 94370 | 640 | 4.41508e+06 | 32376.2 | 0.0694471 | 0.889662 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 989.251 | 0.302975 | 5199.43ms | 53331 | 4890 | 1.1865e+08 | 51413 | 0.312941 | 2.50053 | 1(Win) | true |
| Jsonifier (two-stage) | 916.908 | 0.251884 | 5580.32ms | 53331 | 2560 | 4.99747e+07 | 55469.5 | 0.614734 | 2.69839 | 2(Loss) | true |
| Glaze | 814.271 | 0.228534 | 6135.29ms | 53331 | 4890 | 9.96395e+07 | 62461.3 | 1.33082 | 3.03861 | 3(Loss) | true |
| simdjson (ondemand) | 627.108 | 0.408672 | 8094.7ms | 53331 | 160 | 1.7577e+07 | 81103.1 | 0.0640027 | 3.94601 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1568.23 | 0.137239 | 4080.02ms | 53331 | 4890 | 9.68725e+06 | 32431.7 | 0.140686 | 1.57708 | 1(Win) | true |
| Jsonifier (two-stage) | 1338.26 | 0.385342 | 4540.27ms | 53331 | 320 | 6.86317e+06 | 38005 | 0.085442 | 1.84838 | 2(Loss) | true |
| Glaze | 1196.87 | 0.132158 | 5161.74ms | 53331 | 2560 | 8.07407e+06 | 42494.6 | 0.560084 | 2.06698 | 3(Loss) | true |
| simdjson (ondemand) | 771.387 | 0.200314 | 7431.02ms | 53331 | 640 | 1.11639e+07 | 65933.8 | 0.34767 | 3.20811 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9801.26 | 0.15387 | 586.464ms | 58581 | 40 | 3076.92 | 5700 | 0.116822 | 0.251019 | 1(Win) | true |
| Glaze | 4313.24 | 0.153884 | 1326.71ms | 58581 | 40 | 15891 | 12952.5 | 0.365385 | 0.572696 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9977.41 | 0.302703 | 572.765ms | 58581 | 4890 | 1.40482e+06 | 5599.37 | 0.124871 | 0.24677 | 1(Win) | true |
| Glaze | 4732.32 | 0.138298 | 1196.32ms | 58581 | 4890 | 1.30348e+06 | 11805.5 | 0.222112 | 0.521585 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1034.97 | 0.459842 | 6036.17ms | 65103 | 320 | 2.43507e+07 | 59989.1 | 0.213644 | 2.39048 | 1(Win) | true |
| Jsonifier (two-stage) | 1016.01 | 0.532279 | 6016.42ms | 65103 | 160 | 1.6928e+07 | 61108.8 | 0.1185 | 2.43534 | 2(Loss) | true |
| Glaze | 985.695 | 0.357765 | 6274.61ms | 65103 | 320 | 1.62504e+07 | 62988.1 | 0.53469 | 2.50989 | 3(Loss) | true |
| simdjson (ondemand) | 741.469 | 0.121887 | 8410.34ms | 65103 | 4890 | 5.09376e+07 | 83735.2 | 0.412399 | 3.33755 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 1519.74 | 0.33656 | 4995.26ms | 65103 | 160 | 3.02489e+06 | 40853.8 | 0.247223 | 1.62771 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1515.75 | 0.387542 | 4942.72ms | 65103 | 320 | 8.0637e+06 | 40961.2 | 0.0198319 | 1.63207 | 1(Tie) | true |
| Glaze | 1372.99 | 0.15625 | 5450.5ms | 65103 | 1280 | 6.39023e+06 | 45220.4 | 0.260368 | 1.80196 | 3(Loss) | true |
| simdjson (ondemand) | 931.34 | 0.193715 | 7596.19ms | 65103 | 640 | 1.06731e+07 | 66664.2 | 0.188565 | 2.65709 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9073.5 | 0.151044 | 861.061ms | 78778 | 40 | 6256.41 | 8280 | 0.0804505 | 0.271706 | 1(Win) | true |
| Glaze | 3961.78 | 0.391272 | 1913.38ms | 78778 | 30 | 165161 | 18963.3 | 0.0878117 | 0.624328 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9371.9 | 0.2002 | 809.105ms | 78778 | 4890 | 1.25948e+06 | 8016.36 | 0.0312671 | 0.263179 | 1(Win) | true |
| Glaze | 4364.12 | 0.135103 | 1723.92ms | 78778 | 4890 | 2.6452e+06 | 17215.1 | 0.776758 | 0.566192 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1190.13 | 0.189448 | 957.557ms | 11812 | 4890 | 1.57236e+06 | 9465.21 | 0.829951 | 2.07315 | 1(Win) | true |
| Jsonifier (two-stage) | 1030.95 | 0.227726 | 1140.87ms | 11812 | 30 | 18574.7 | 10926.7 | 0.0914355 | 2.39001 | 2(Loss) | true |
| Glaze | 739.403 | 0.144017 | 1593.88ms | 11812 | 40 | 19256.4 | 15235 | 0.576463 | 3.34047 | 3(Loss) | true |
| simdjson (ondemand) | 534.067 | 0.154083 | 2173.81ms | 11812 | 40 | 42250 | 21092.5 | 0.256148 | 4.63023 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1355.04 | 0.541705 | 943.328ms | 11812 | 640 | 1.29793e+06 | 8313.28 | 0.163252 | 1.81972 | 1(Win) | true |
| Jsonifier (two-stage) | 1102.97 | 0.277635 | 1134.23ms | 11812 | 4890 | 3.93164e+06 | 10213.1 | 0.0361854 | 2.23775 | 2(Loss) | true |
| Glaze | 812.848 | 0.190258 | 1507.18ms | 11812 | 2560 | 1.77973e+06 | 13858.4 | 0.153663 | 3.03906 | 3(Loss) | true |
| simdjson (ondemand) | 606.495 | 0.342007 | 2006.12ms | 11812 | 640 | 2.58251e+06 | 18573.6 | 0.186262 | 4.07568 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7467.86 | 0.122266 | 161.45ms | 11812 | 320 | 1088.46 | 1508.44 | 0.103477 | 0.325163 | 1(Win) | true |
| Glaze | 2573.34 | 0.223818 | 435.004ms | 11812 | 40 | 3839.74 | 4377.5 | 0.586677 | 0.956951 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7875.76 | 0.179913 | 148.25ms | 11812 | 320 | 2119.02 | 1430.31 | 0.0218531 | 0.307761 | 1(Win) | true |
| Glaze | 2940.62 | 0.252157 | 393.015ms | 11812 | 4890 | 456268 | 3830.76 | 0.142319 | 0.835523 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2144.78 | 0.321083 | 1154.51ms | 25388 | 1280 | 1.68166e+06 | 11288.8 | 0.0845027 | 1.15072 | 1(Win) | true |
| Jsonifier (two-stage) | 2023.49 | 0.184432 | 1220.03ms | 25388 | 4890 | 2.38142e+06 | 11965.4 | 0.139618 | 1.22019 | 2(Loss) | true |
| Glaze | 1292.85 | 0.148082 | 1874.32ms | 25388 | 40 | 30762.8 | 18727.5 | 0.200642 | 1.91137 | 3(Loss) | true |
| simdjson (ondemand) | 1177.08 | 0.116276 | 2089.15ms | 25388 | 4890 | 2.79729e+06 | 20569.5 | 0.447586 | 2.1002 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2369.4 | 0.205812 | 1146.39ms | 25388 | 2560 | 1.1323e+06 | 10218.6 | 0.358705 | 1.04196 | 1(Win) | true |
| Jsonifier (two-stage) | 2220.13 | 1.00244 | 1209.29ms | 25388 | 160 | 1.91223e+06 | 10905.6 | 1.36517 | 1.11204 | 2(Loss) | true |
| Glaze | 1466.5 | 0.131006 | 1763.65ms | 25388 | 30 | 14034.5 | 16510 | 0.425791 | 1.68599 | 3(Loss) | true |
| simdjson (ondemand) | 1290.71 | 0.231369 | 1984.56ms | 25388 | 1280 | 2.41111e+06 | 18758.5 | 0.257629 | 1.91497 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11764.5 | 0.0734204 | 263.159ms | 31235 | 640 | 2211.83 | 2532.03 | 0.278465 | 0.208092 | 1(Win) | true |
| Glaze | 3680.59 | 0.233529 | 818.219ms | 31235 | 2560 | 914476 | 8093.28 | 1.26664 | 0.670069 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12394.5 | 0.242975 | 254.492ms | 31235 | 30 | 1022.99 | 2403.33 | 0 | 0.197139 | 1(Win) | true |
| Glaze | 4042.39 | 0.379481 | 747.557ms | 31235 | 640 | 500456 | 7368.91 | 0.00636078 | 0.61015 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1410.59 | 0.177307 | 7394.96ms | 108313 | 1280 | 2.15786e+07 | 73228.4 | 0.000533431 | 1.75433 | 1(Win) | true |
| Jsonifier (two-stage) | 1023.12 | 0.17401 | 5154.93ms | 108313 | 1280 | 3.95061e+07 | 100961 | 0.0502728 | 2.41894 | 2(Loss) | true |
| Glaze | 900.151 | 0.630574 | 5941.27ms | 108313 | 30 | 1.57081e+07 | 114753 | 0.405401 | 2.74959 | 3(Loss) | true |
| simdjson (ondemand) | 767.959 | 0.233055 | 7008.59ms | 108313 | 320 | 3.14451e+07 | 134506 | 0.456068 | 3.22305 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1675.4 | 0.283225 | 6747.99ms | 108313 | 320 | 9.75748e+06 | 61654.1 | 0.612066 | 1.47697 | 1(Win) | true |
| Jsonifier (two-stage) | 1192.79 | 0.402533 | 9294.89ms | 108313 | 30 | 3.64552e+06 | 86600 | 0.011546 | 2.07501 | 2(Loss) | true |
| Glaze | 977.996 | 0.247357 | 5587.91ms | 108313 | 160 | 1.09208e+07 | 105619 | 0.0230835 | 2.53086 | 3(Loss) | true |
| simdjson (ondemand) | 852.908 | 0.290431 | 6362.22ms | 108313 | 640 | 7.91814e+07 | 121110 | 0.240293 | 2.90209 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12263.9 | 0.32395 | 855.546ms | 108313 | 1280 | 952954 | 8422.73 | 0.0231941 | 0.200997 | 1(Win) | true |
| Glaze | 2740.43 | 0.273226 | 3870.11ms | 108313 | 320 | 3.39406e+06 | 37693.1 | 0.107662 | 0.902692 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13005.4 | 0.0996641 | 815.593ms | 108313 | 40 | 2506.41 | 7942.5 | 0.219849 | 0.189335 | 1(Win) | true |
| Glaze | 2889.2 | 0.0855907 | 3628.13ms | 108313 | 4890 | 4.57898e+06 | 35752.2 | 0.0566923 | 0.856201 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1735.4 | 0.370929 | 5276.19ms | 183677 | 160 | 2.24292e+07 | 100938 | 0.498444 | 1.42614 | 1(Win) | true |
| Jsonifier | 1685.69 | 0.547001 | 5223.82ms | 183677 | 40 | 1.29239e+07 | 103915 | 0.14574 | 1.46818 | 2(Loss) | true |
| simdjson (ondemand) | 1264.85 | 0.110704 | 7024.78ms | 183677 | 1280 | 3.00861e+07 | 138489 | 0.154051 | 1.95686 | 3(Loss) | true |
| Glaze | 1236.81 | 0.215753 | 7186.3ms | 183677 | 2560 | 2.39033e+08 | 141629 | 0.398603 | 2.00124 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1971.96 | 0.158006 | 9012.47ms | 183677 | 4890 | 9.63328e+07 | 88829.6 | 0.104243 | 1.25504 | 1(Win) | true |
| Jsonifier (two-stage) | 1951.96 | 0.421839 | 9167.35ms | 183677 | 160 | 2.29287e+07 | 89739.4 | 0.131805 | 1.26787 | 2(Loss) | true |
| simdjson (ondemand) | 1447.02 | 0.168657 | 6351.55ms | 183677 | 640 | 2.66775e+07 | 121054 | 0.739082 | 1.71058 | 3(Loss) | true |
| Glaze | 1397.57 | 0.184875 | 6653.43ms | 183677 | 320 | 1.71819e+07 | 125338 | 0.124259 | 1.77104 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12000.5 | 0.438778 | 1712.52ms | 213963 | 640 | 3.56248e+06 | 17003.6 | 0.083692 | 0.205851 | 1(Win) | true |
| Glaze | 3382.94 | 0.167268 | 6121.49ms | 213963 | 640 | 6.51466e+06 | 60317.7 | 0.209129 | 0.731427 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12292.5 | 0.498921 | 1764.85ms | 213963 | 320 | 2.19489e+06 | 16599.7 | 0.193529 | 0.201063 | 1(Win) | true |
| Glaze | 3597.39 | 0.194933 | 5870.88ms | 213963 | 640 | 7.82444e+06 | 56722 | 0.0504357 | 0.687889 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 563.355 | 0.590177 | 9837.48ms | 1834197 | 80 | 2.68647e+10 | 3.10502e+06 | 0.743818 | 4.39472 | 1(Win) | true |
| Jsonifier (two-stage) | 519.916 | 1.08549 | 5150.75ms | 1834197 | 30 | 4.00129e+10 | 3.36444e+06 | 0.102549 | 4.76181 | 2(Loss) | true |
| Glaze | 173.052 | 0.518938 | 7167.98ms | 1834197 | 40 | 1.10061e+11 | 1.01081e+07 | 0.294448 | 14.3068 | 3(Loss) | true |
| simdjson (ondemand) | 112.377 | 1.08083 | 10896.7ms | 1834197 | 30 | 8.49139e+11 | 1.55657e+07 | 0.0593474 | 22.0315 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 650.583 | 0.348839 | 9506.56ms | 1834197 | 160 | 1.40753e+10 | 2.68871e+06 | 3.34473 | 3.80549 | -(Win) | false |
| Jsonifier (two-stage) DID NOT CONVERGE | 563.195 | 0.649942 | 5344.66ms | 1834197 | 40 | 1.62998e+10 | 3.1059e+06 | 3.00577 | 4.39599 | -(Loss) | false |
| Glaze | 177.45 | 0.885917 | 7142.36ms | 1834197 | 40 | 3.05062e+11 | 9.85758e+06 | 0.262635 | 13.9522 | 3(Loss) | true |
| simdjson (ondemand) | 117.599 | 1.89488 | 10548ms | 1834197 | 30 | 2.38323e+12 | 1.48745e+07 | 0.620219 | 21.0531 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1052.35 | 0.19853 | 5407.65ms | 1922245 | 160 | 1.91366e+09 | 1.74199e+06 | 1.32285 | 2.35245 | 1(Win) | true |
| Glaze | 456.212 | 0.138217 | 5689.27ms | 1833577 | 30 | 8.41988e+08 | 3.83294e+06 | 0.360024 | 5.42677 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1287 | 0.299276 | 9280.09ms | 1922245 | 80 | 1.45377e+09 | 1.4244e+06 | 0.340124 | 1.92365 | 1(Win) | true |
| Glaze | 547.241 | 0.466435 | 9798.52ms | 1833577 | 160 | 3.55423e+10 | 3.19537e+06 | 1.15147 | 4.52415 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1917.29 | 0.479258 | 5455.12ms | 7351818 | 80 | 2.45722e+10 | 3.65685e+06 | 0.853128 | 1.29129 | 1(Win) | true |
| Jsonifier | 1853.66 | 0.405861 | 5667.22ms | 7351818 | 80 | 1.88527e+10 | 3.78238e+06 | 1.42332 | 1.33562 | 2(Loss) | true |
| Glaze | 649.256 | 0.517663 | 7741.71ms | 7351818 | 40 | 1.25001e+11 | 1.07989e+07 | 1.07457 | 3.81327 | 3(Loss) | true |
| simdjson (ondemand) | 424.929 | 1.49582 | 11284.9ms | 7351818 | 40 | 2.43654e+12 | 1.64998e+07 | 1.33418 | 5.82629 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2093.26 | 0.258385 | 5596.8ms | 7351818 | 80 | 5.99196e+09 | 3.34944e+06 | 2.23563 | 1.18274 | 1(Win) | true |
| Jsonifier | 2050.13 | 0.534986 | 5744.3ms | 7351818 | 40 | 1.33898e+10 | 3.41991e+06 | 0.16316 | 1.20764 | 2(Loss) | true |
| Glaze | 701.189 | 0.837192 | 7330.77ms | 7351818 | 40 | 2.80304e+11 | 9.99907e+06 | 0.0545836 | 3.53088 | 3(Loss) | true |
| simdjson (ondemand) | 459.7 | 0.965488 | 11005.1ms | 7351818 | 30 | 6.50511e+11 | 1.52518e+07 | 1.73987 | 5.38571 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2254.74 | 0.480688 | 6372.04ms | 10018896 | 30 | 1.24479e+10 | 4.23763e+06 | 0.133192 | 1.09801 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 1386.25 | 0.248092 | 5068.53ms | 9930228 | 40 | 1.14901e+10 | 6.83153e+06 | 12.0082 | 1.78595 | -(Loss) | false |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3728.58 | 0.172243 | 8234.7ms | 10018896 | 40 | 7.79286e+08 | 2.56258e+06 | 0.285839 | 0.664005 | 1(Win) | true |
| Glaze | 2457.54 | 1.46041 | 5706.17ms | 9930228 | 40 | 1.26685e+11 | 3.85354e+06 | 1.32012 | 1.00742 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 579.333 | 0.454338 | 9368.73ms | 1834197 | 160 | 3.01102e+10 | 3.01938e+06 | 2.73064 | 4.27348 | -(Win) | false |
| Jsonifier (two-stage) | 529.918 | 0.318728 | 5017.29ms | 1834197 | 30 | 3.32074e+09 | 3.30094e+06 | 1.53417 | 4.67201 | 2(Loss) | true |
| simdjson (ondemand) | 192.701 | 0.778082 | 6209.43ms | 1834197 | 40 | 1.99542e+11 | 9.0774e+06 | 0.130017 | 12.8477 | 3(Loss) | true |
| Glaze | 171.053 | 1.06533 | 7140.55ms | 1834197 | 30 | 3.56053e+11 | 1.02262e+07 | 1.39062 | 14.4738 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 653.815 | 0.995983 | 9263.14ms | 1834197 | 30 | 2.13014e+10 | 2.67542e+06 | 0.399157 | 3.78662 | 1(Win) | true |
| Jsonifier (two-stage) | 604.035 | 0.258764 | 5110.3ms | 1834197 | 30 | 1.68459e+09 | 2.8959e+06 | 0.503341 | 4.09868 | 2(Loss) | true |
| simdjson (ondemand) | 205.099 | 0.819112 | 6220.33ms | 1834197 | 40 | 1.95215e+11 | 8.5287e+06 | 1.26053 | 12.0713 | 3(Loss) | true |
| Glaze | 178.591 | 0.702803 | 7133.58ms | 1834197 | 40 | 1.89541e+11 | 9.79462e+06 | 0.940906 | 13.8632 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1011.85 | 0.875623 | 5619.38ms | 1922245 | 160 | 4.02662e+10 | 1.81173e+06 | 0.00338086 | 2.44661 | 1(Win) | true |
| Glaze | 428.777 | 0.693375 | 6088.85ms | 1833577 | 80 | 6.3968e+10 | 4.0782e+06 | 1.2415 | 5.77395 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1256.3 | 0.172023 | 9351.78ms | 1922245 | 30 | 1.89029e+08 | 1.45921e+06 | 0.151453 | 1.97067 | 1(Win) | true |
| Glaze | 514.655 | 0.121772 | 5201.01ms | 1833577 | 80 | 1.36946e+09 | 3.39768e+06 | 0.469139 | 4.81063 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1925.53 | 0.304639 | 5588.43ms | 7351818 | 80 | 9.84352e+09 | 3.64121e+06 | 0.528778 | 1.28575 | 1(Win) | true |
| Jsonifier | 1780.32 | 0.528947 | 5943.09ms | 7351818 | 40 | 1.73571e+10 | 3.93819e+06 | 0.762348 | 1.39065 | 2(Loss) | true |
| simdjson (ondemand) | 749.439 | 1.75097 | 6473.11ms | 7351818 | 30 | 8.04999e+11 | 9.35532e+06 | 0.611256 | 3.30354 | 3(Loss) | true |
| Glaze | 617.965 | 0.905239 | 7894.95ms | 7351818 | 40 | 4.21938e+11 | 1.13457e+07 | 1.05187 | 4.00632 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2134.99 | 0.352315 | 5572.21ms | 7351818 | 40 | 5.35453e+09 | 3.28398e+06 | 0.106946 | 1.15959 | 1(Win) | true |
| Jsonifier | 2035.37 | 0.209753 | 5764.36ms | 7351818 | 30 | 1.56617e+09 | 3.44469e+06 | 1.50552 | 1.21638 | 2(Loss) | true |
| simdjson (ondemand) | 775.411 | 0.940593 | 6370.38ms | 7351818 | 40 | 2.89327e+11 | 9.04196e+06 | 1.09498 | 3.19287 | 3(Loss) | true |
| Glaze | 629.565 | 1.37622 | 8060.33ms | 7351818 | 30 | 7.04707e+11 | 1.11366e+07 | 0.0210161 | 3.93254 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2685.97 | 0.307087 | 5606.96ms | 10018896 | 80 | 9.54668e+09 | 3.55729e+06 | 0.08977 | 0.921724 | 1(Win) | true |
| Glaze | 1006.19 | 0.90271 | 6695.35ms | 9930228 | 30 | 2.16559e+11 | 9.41194e+06 | 0.234471 | 2.46041 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4485.24 | 0.192648 | 6635.52ms | 10018896 | 40 | 6.73685e+08 | 2.13027e+06 | 0.316648 | 0.551986 | 1(Win) | true |
| Glaze | 2416.94 | 0.129261 | 5893.56ms | 9930228 | 30 | 7.69567e+08 | 3.91827e+06 | 0.731915 | 1.02436 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 783.62 | 0.187441 | 7241.94ms | 461466 | 160 | 1.77303e+08 | 561609 | 1.05151 | 3.15916 | 1(Win) | true |
| Jsonifier (two-stage) | 711.514 | 0.271277 | 8150.37ms | 461466 | 80 | 2.25232e+08 | 618524 | 0.624787 | 3.47941 | 2(Loss) | true |
| Glaze | 561.407 | 0.159262 | 10062.9ms | 461466 | 640 | 9.97541e+08 | 783903 | 0.579266 | 4.40977 | 3(Loss) | true |
| simdjson (ondemand) | 428.901 | 0.202589 | 6448.99ms | 461466 | 80 | 3.45692e+08 | 1.02608e+06 | 0.997303 | 5.77219 | 4(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1079.6 | 0.254348 | 6491.19ms | 461466 | 80 | 8.60009e+07 | 407641 | 0.429592 | 2.29309 | 1(Win) | true |
| Jsonifier (two-stage) | 889.435 | 0.0985676 | 7656.91ms | 461466 | 640 | 1.5223e+08 | 494795 | 0.0847343 | 2.78333 | 2(Loss) | true |
| Glaze | 697.539 | 0.301754 | 9224.45ms | 461466 | 160 | 5.79922e+08 | 630916 | 0.294187 | 3.54909 | 3(Loss) | true |
| simdjson (ondemand) | 521.018 | 0.448247 | 5801.62ms | 461466 | 30 | 4.30061e+08 | 844670 | 0.641865 | 4.75172 | 4(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2909.18 | 0.302501 | 7935.68ms | 461466 | 1280 | 2.6804e+08 | 151276 | 0.870854 | 0.850201 | 1(Win) | true |
| Glaze | 2419.48 | 0.171016 | 9406.52ms | 461466 | 320 | 3.0964e+07 | 181893 | 0.351815 | 1.02305 | 2(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9124.49 | 0.368496 | 4882.36ms | 461466 | 320 | 1.01083e+07 | 48231.6 | 0.0226822 | 0.271122 | 1(Win) | true |
| Glaze | 2586.3 | 0.401523 | 8690.26ms | 461466 | 80 | 3.73449e+07 | 170161 | 0.110801 | 0.957051 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1062.49 | 0.2335 | 8546.41ms | 728486 | 40 | 9.32463e+07 | 653880 | 0.399086 | 2.33002 | 1(Win) | true |
| Jsonifier (two-stage) | 1025.93 | 0.474714 | 8780.08ms | 728486 | 160 | 1.65344e+09 | 677178 | 1.92297 | 2.41305 | 2(Loss) | true |
| Glaze | 833.716 | 0.285867 | 5361.12ms | 728486 | 160 | 9.07938e+08 | 833304 | 0.175664 | 2.96943 | 3(Loss) | true |
| simdjson (ondemand) | 700.23 | 0.127326 | 6430.79ms | 728486 | 160 | 2.55336e+08 | 992157 | 1.59053 | 3.53553 | 4(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1398.02 | 0.194075 | 7677.55ms | 728486 | 80 | 7.44126e+07 | 496945 | 0.852424 | 1.77082 | 1(Win) | true |
| Jsonifier (two-stage) | 1309.65 | 0.334869 | 8335.53ms | 728486 | 30 | 9.46681e+07 | 530477 | 2.40757 | 1.89026 | 2(Loss) | true |
| Glaze | 1007.42 | 0.107768 | 5046.47ms | 728486 | 320 | 1.76746e+08 | 689621 | 0.464035 | 2.45741 | 3(Loss) | true |
| simdjson (ondemand) | 835.644 | 0.146567 | 5951.67ms | 728486 | 160 | 2.37569e+08 | 831381 | 0.043245 | 2.9626 | 4(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3330.39 | 0.287608 | 6319.61ms | 837491 | 640 | 3.04477e+08 | 239820 | 1.63237 | 0.742965 | 1(Win) | true |
| Glaze | 1836.08 | 0.633621 | 5468.5ms | 837491 | 80 | 6.07753e+08 | 435000 | 0.7475 | 1.34795 | 2(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10902.7 | 0.407579 | 7553.6ms | 837491 | 160 | 1.42637e+07 | 73256.2 | 0.614624 | 0.226969 | 1(Win) | true |
| Glaze | 3256.9 | 0.113405 | 6266.38ms | 837491 | 640 | 4.94992e+07 | 245231 | 0.165296 | 0.760053 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7386.1 | 0.081687 | 6089.06ms | 466906 | 4890 | 1.18589e+07 | 60285.7 | 0.629019 | 0.335004 | 1(Win) | true |
| Jsonifier (two-stage) | 7283.48 | 0.161197 | 6156.37ms | 466906 | 1280 | 1.2431e+07 | 61135.1 | 0.0917972 | 0.339708 | 2(Loss) | true |
| simdjson (ondemand) | 3254.15 | 0.496324 | 7100.39ms | 466906 | 30 | 1.38368e+07 | 136833 | 0.480023 | 0.760652 | 3(Loss) | true |
| Glaze | 2612.77 | 0.13266 | 8799.7ms | 466906 | 640 | 3.27126e+07 | 170423 | 0.695591 | 0.947376 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7712.83 | 0.53074 | 5931ms | 466906 | 160 | 1.50216e+07 | 57731.9 | 0.132982 | 0.320837 | 1(Win) | true |
| Jsonifier (two-stage) | 7578.63 | 0.231525 | 6028.76ms | 466906 | 640 | 1.18428e+07 | 58754.2 | 0.488787 | 0.326517 | 2(Loss) | true |
| simdjson (ondemand) | 3256.41 | 0.169096 | 7157.24ms | 466906 | 320 | 1.71079e+07 | 136738 | 0.449335 | 0.760099 | 3(Loss) | true |
| Glaze | 2711.54 | 0.208059 | 8438.8ms | 466906 | 2560 | 2.98842e+08 | 164215 | 0.237546 | 0.912909 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8418.42 | 0.269711 | 7428.55ms | 631514 | 320 | 1.19138e+07 | 71540.6 | 0.0584989 | 0.293928 | 1(Win) | true |
| Jsonifier (two-stage) | 7921.3 | 0.680912 | 7514.54ms | 631514 | 320 | 8.57641e+07 | 76030.3 | 0.597728 | 0.312382 | 2(Loss) | true |
| simdjson (ondemand) | 3811.52 | 0.349508 | 8216.34ms | 631514 | 80 | 2.43991e+07 | 158010 | 0.290379 | 0.649419 | 3(Loss) | true |
| Glaze | 3220.78 | 0.180162 | 9670.75ms | 631514 | 320 | 3.63178e+07 | 186992 | 0.7153 | 0.768566 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 8500.33 | 0.157949 | 7386.32ms | 631514 | 1280 | 1.60302e+07 | 70851.2 | 0.219388 | 0.291118 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 8470.1 | 0.21734 | 7501.49ms | 631514 | 640 | 1.52844e+07 | 71104.1 | 0.967819 | 0.292164 | 1(Tie) | true |
| simdjson (ondemand) | 4056.29 | 0.0991355 | 7760.83ms | 631514 | 1280 | 2.77316e+07 | 148475 | 0.0536468 | 0.61019 | 3(Loss) | true |
| Glaze | 3240.74 | 0.248241 | 9633.97ms | 631514 | 160 | 3.40521e+07 | 185840 | 0.0920643 | 0.763867 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1247.69 | 0.330768 | 9584.76ms | 466906 | 40 | 5.57381e+07 | 356880 | 1.08101 | 1.98408 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 979.646 | 0.566703 | 5734.33ms | 466906 | 640 | 4.24632e+09 | 454528 | 1.16531 | 2.52695 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 964.404 | 0.704183 | 5797.5ms | 466906 | 320 | 3.38269e+09 | 461712 | 0.773255 | 2.56686 | 2(Tie) | true |
| simdjson (ondemand) | 872.355 | 0.370526 | 6577.46ms | 466906 | 40 | 1.43077e+08 | 510430 | 0.54944 | 2.83771 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1665.41 | 0.339862 | 8066.26ms | 466906 | 80 | 6.60559e+07 | 267368 | 0.13014 | 1.48638 | 1(Win) | true |
| Jsonifier (two-stage) | 1328.66 | 0.166258 | 9873.45ms | 466906 | 320 | 9.93454e+07 | 335132 | 0.228491 | 1.86312 | 2(Loss) | true |
| Glaze | 1287.12 | 0.179531 | 5016.2ms | 466906 | 320 | 1.23438e+08 | 345948 | 0.57846 | 1.9233 | 3(Loss) | true |
| simdjson (ondemand) | 1117.71 | 0.43295 | 5501.85ms | 466906 | 40 | 1.18997e+08 | 398382 | 0.346552 | 2.21486 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 4429.45 | 0.322111 | 5453.83ms | 475954 | 160 | 1.74326e+07 | 102474 | 0.4354 | 0.55869 | 1(Win) | true |
| Jsonifier | 3280.44 | 0.30074 | 7096.63ms | 475954 | 2560 | 4.43291e+08 | 138367 | 0.546617 | 0.754104 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11999.4 | 0.227552 | 4047.31ms | 475954 | 1280 | 9.48378e+06 | 37827.3 | 0.560552 | 0.206119 | 1(Win) | true |
| Glaze | 4923.52 | 0.504357 | 5001.06ms | 475954 | 80 | 1.7296e+07 | 92191.2 | 0.228619 | 0.502607 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 1279.55 | 0.894338 | 6383.94ms | 631514 | 160 | 2.83516e+09 | 470682 | 0.966675 | 1.93466 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1278.01 | 2.52388 | 6204.32ms | 631514 | 30 | 4.24382e+09 | 471247 | 2.16287 | 1.937 | 1(Tie) | true |
| Glaze | 1209.76 | 0.679839 | 6833.19ms | 631514 | 320 | 3.66545e+09 | 497832 | 0.702164 | 2.04634 | 3(Loss) | true |
| simdjson (ondemand) | 1174.21 | 0.443073 | 6573.24ms | 631514 | 640 | 3.30524e+09 | 512905 | 0.0349846 | 2.10827 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1709.97 | 0.300951 | 5365.12ms | 631514 | 40 | 4.4941e+07 | 352205 | 0.437733 | 1.44771 | 1(Win) | true |
| Jsonifier | 1687.98 | 0.287161 | 5439.12ms | 631514 | 80 | 8.39794e+07 | 356792 | 0.0280354 | 1.46657 | 2(Loss) | true |
| simdjson (ondemand) | 1491.65 | 0.128564 | 5603.5ms | 631514 | 640 | 1.72445e+08 | 403753 | 0.737122 | 1.6596 | 3(Loss) | true |
| Glaze | 1428.75 | 0.289391 | 6097.61ms | 631514 | 80 | 1.19046e+08 | 421528 | 0.41344 | 1.7327 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3310.63 | 0.449174 | 5397.49ms | 716365 | 320 | 2.74932e+08 | 206359 | 0.478206 | 0.747206 | 1(Win) | true |
| Glaze | 2386.47 | 0.264288 | 7452.79ms | 716365 | 320 | 1.83173e+08 | 286272 | 0.0818293 | 1.03687 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7956.73 | 0.135456 | 8613.52ms | 716365 | 1280 | 1.73144e+07 | 85861.8 | 0.120524 | 0.311018 | 1(Win) | true |
| Glaze | 4646.57 | 0.157923 | 7604.93ms | 716365 | 640 | 3.45045e+07 | 147029 | 0.390367 | 0.532708 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1188.2 | 0.195231 | 220.345ms | 2632 | 80 | 1360.76 | 2112.5 | 0 | 2.05422 | 1(Win) | true |
| Jsonifier (two-stage) | 1032.59 | 0.415718 | 242.389ms | 2632 | 2560 | 261431 | 2430.86 | 0.383921 | 2.36456 | 2(Loss) | true |
| Glaze | 848.714 | 0.206401 | 313.316ms | 2632 | 80 | 2981.01 | 2957.5 | 0.0844595 | 2.89364 | 3(Loss) | true |
| simdjson (ondemand) | 754.058 | 0.152974 | 345.329ms | 2632 | 80 | 2074.37 | 3328.75 | 0.336826 | 3.25148 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1625.3 | 0.180118 | 187.493ms | 2632 | 320 | 2476.1 | 1544.38 | 0.0808734 | 1.49167 | 1(Win) | true |
| Jsonifier (two-stage) | 1423.65 | 0.222763 | 211.617ms | 2632 | 160 | 2468.16 | 1763.12 | 0.035461 | 1.7111 | 2(Loss) | true |
| Glaze | 1356.8 | 0.501879 | 217.575ms | 2632 | 30 | 2586.21 | 1850 | 0.180505 | 1.78898 | 3(Loss) | true |
| simdjson (ondemand) | 1055.26 | 0.28893 | 278.98ms | 2632 | 2560 | 120915 | 2378.63 | 0.103567 | 2.31722 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8924.7 | 0.560615 | 32.1781ms | 2632 | 1280 | 3182.17 | 281.25 | 0.222717 | 0.247743 | 1(Win) | true |
| Glaze | 3228.39 | 0.604266 | 80.907ms | 2632 | 80 | 1765.82 | 777.5 | 0.322581 | 0.741128 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9694.53 | 0.334536 | 29.4994ms | 2632 | 4890 | 3668.7 | 258.916 | 0.519466 | 0.226303 | 1(Win) | true |
| Glaze | 3835.37 | 0.212778 | 70.0582ms | 2632 | 1280 | 2482.11 | 654.453 | 0.581533 | 0.61551 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1337.72 | 0.180993 | 259.046ms | 3370 | 80 | 1512.66 | 2402.5 | 0.417973 | 1.82415 | 1(Win) | true |
| Jsonifier (two-stage) | 1245.99 | 0.154101 | 274.225ms | 3370 | 160 | 2527.91 | 2579.38 | 0.169903 | 1.95984 | 2(Loss) | true |
| Glaze | 1058.07 | 0.255216 | 320.683ms | 3370 | 40 | 2403.85 | 3037.5 | 0.35793 | 2.31801 | 3(Loss) | true |
| simdjson (ondemand) | 926.191 | 0.119304 | 355.062ms | 3370 | 160 | 2742.14 | 3470 | 0.036036 | 2.64494 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze STATISTICAL TIE | 1700.47 | 0.294755 | 233.529ms | 3370 | 30 | 931.034 | 1890 | 0 | 1.43141 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1690.28 | 0.278639 | 228.551ms | 3370 | 4890 | 137257 | 1901.39 | 0.123935 | 1.44148 | 1(Tie) | true |
| Jsonifier (two-stage) | 1590.54 | 0.181438 | 242.357ms | 3370 | 160 | 2150.55 | 2020.62 | 0.0309406 | 1.53235 | 3(Loss) | true |
| simdjson (ondemand) | 1298.53 | 0.245681 | 295.074ms | 3370 | 4890 | 180803 | 2475.01 | 0.0516433 | 1.88408 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9160.97 | 0.615264 | 41.5587ms | 3643 | 4890 | 26623.7 | 379.243 | 0.116977 | 0.249024 | 1(Win) | true |
| Glaze | 3150.59 | 0.1371 | 116.212ms | 3682 | 640 | 1494.3 | 1114.53 | 0.377095 | 0.7651 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10613.4 | 0.538655 | 36.7291ms | 3643 | 640 | 1989.8 | 327.344 | 0.0477099 | 0.212913 | 1(Win) | true |
| Glaze | 3531.29 | 0.191429 | 109.233ms | 3682 | 320 | 1159.48 | 994.375 | 0.0628931 | 0.678025 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 493.721 | 0.166828 | 912.331ms | 4630 | 30 | 6678.16 | 8943.33 | 0.11194 | 4.99859 | 1(Win) | true |
| Jsonifier (two-stage) | 438.809 | 0.149651 | 1044.49ms | 4630 | 40 | 9070.51 | 10062.5 | 0.324028 | 5.61653 | 2(Loss) | true |
| simdjson (ondemand) | 161.366 | 0.119463 | 2842.57ms | 4630 | 30 | 32057.5 | 27363.3 | 0.182393 | 15.3175 | 3(Loss) | true |
| Glaze | 149.063 | 0.183782 | 2943.68ms | 4630 | 1280 | 3.79348e+06 | 29621.8 | 0.257013 | 16.5902 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 616.638 | 0.293617 | 897.16ms | 4630 | 320 | 141454 | 7160.62 | 0.0786164 | 3.99676 | 1(Win) | true |
| Jsonifier (two-stage) | 583.484 | 0.13703 | 952.158ms | 4630 | 40 | 4301.28 | 7567.5 | 0.0110132 | 4.22892 | 2(Loss) | true |
| Glaze | 166.959 | 0.093737 | 2922.11ms | 4630 | 30 | 18436.8 | 26446.7 | 0.290734 | 14.8073 | 3(Loss) | true |
| simdjson (ondemand) | 164.539 | 0.379736 | 2817.94ms | 4630 | 320 | 3.32305e+06 | 26835.6 | 0.654039 | 15.0308 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1446.52 | 0.261962 | 306.711ms | 4630 | 40 | 2557.69 | 3052.5 | 0.245098 | 1.69183 | 1(Win) | true |
| Glaze | 781.68 | 0.0995562 | 539.13ms | 4630 | 80 | 2530.06 | 5648.75 | 0.0221337 | 3.14731 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1512.16 | 0.219354 | 299.42ms | 4630 | 40 | 1641.03 | 2920 | 0.454545 | 1.62667 | 1(Win) | true |
| Glaze | 864.515 | 0.0676716 | 511.623ms | 4630 | 80 | 955.696 | 5107.5 | 0.390054 | 2.84505 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1112.97 | 0.406485 | 1021.88ms | 11579 | 640 | 1.04098e+06 | 9921.72 | 0.190192 | 2.2167 | 1(Win) | true |
| Jsonifier | 1090.04 | 0.202655 | 1042.08ms | 11579 | 2560 | 1.07899e+06 | 10130.5 | 0.0269843 | 2.26402 | 2(Loss) | true |
| simdjson (ondemand) | 384.885 | 0.357325 | 2919.67ms | 11579 | 320 | 3.36323e+06 | 28690.6 | 0.257715 | 6.42476 | 3(Loss) | true |
| Glaze | 343.97 | 0.0864211 | 3219.91ms | 11579 | 30 | 23092 | 32103.3 | 0.06226 | 7.19253 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1391.63 | 0.123988 | 1011.43ms | 11579 | 40 | 3871.79 | 7935 | 0.188679 | 1.77143 | 1(Win) | true |
| Jsonifier | 1307.86 | 0.3119 | 1041.98ms | 11579 | 1280 | 887695 | 8443.28 | 0.258412 | 1.88676 | 2(Loss) | true |
| simdjson (ondemand) | 426.465 | 0.0521549 | 2824.48ms | 11579 | 30 | 5471.26 | 25893.3 | 0.115994 | 5.79841 | 3(Loss) | true |
| Glaze | 373.015 | 0.169251 | 3216.21ms | 11579 | 2560 | 6.42676e+06 | 29603.6 | 0.280523 | 6.63056 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3869.62 | 0.161396 | 379.947ms | 14795 | 80 | 2770.57 | 3646.25 | 0.443686 | 0.634468 | 1(Win) | true |
| Glaze | 2301.26 | 0.0898673 | 633.219ms | 14795 | 80 | 2428.8 | 6131.25 | 0.0611247 | 1.07029 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4106.11 | 0.157397 | 356.563ms | 14795 | 80 | 2340.19 | 3436.25 | 0.182216 | 0.598025 | 1(Win) | true |
| Glaze | 2392.85 | 0.429294 | 598.28ms | 14795 | 640 | 410098 | 5896.56 | 0.0106005 | 1.02918 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 536.816 | 0.450845 | 584.54ms | 3223 | 640 | 426486 | 5725.78 | 0.051822 | 4.5691 | 1(Win) | true |
| Jsonifier (two-stage) | 493.172 | 0.210204 | 650.837ms | 3223 | 40 | 6865.38 | 6232.5 | 0.013369 | 4.97674 | 2(Loss) | true |
| Glaze | 452.513 | 0.218764 | 708.32ms | 3223 | 80 | 17664.6 | 6792.5 | 0.0736648 | 5.42043 | 3(Loss) | true |
| simdjson (ondemand) | 399.873 | 0.161857 | 796.393ms | 3223 | 30 | 4643.68 | 7686.67 | 0.259516 | 6.15406 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 665.481 | 0.126157 | 549.949ms | 3223 | 160 | 5432.39 | 4618.75 | 0.48953 | 3.69212 | 1(Win) | true |
| Jsonifier (two-stage) | 585.187 | 0.162337 | 612.999ms | 3223 | 80 | 5816.46 | 5252.5 | 0.864138 | 4.20846 | 2(Loss) | true |
| Glaze | 523.627 | 0.136878 | 678.304ms | 3223 | 80 | 5164.56 | 5870 | 0.256191 | 4.70045 | 3(Loss) | true |
| simdjson (ondemand) | 469.624 | 0.135627 | 733.346ms | 3223 | 80 | 6303.8 | 6545 | 0.0381825 | 5.24557 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5917.17 | 0.841964 | 54.8407ms | 3223 | 2560 | 48968.8 | 519.453 | 0.483603 | 0.393871 | 1(Win) | true |
| Glaze | 2402.5 | 0.142944 | 135.968ms | 3223 | 640 | 2140.45 | 1279.38 | 0.0976086 | 1.00597 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6709.29 | 0.854036 | 49.1259ms | 3223 | 160 | 2449.29 | 458.125 | 0.686813 | 0.340424 | 1(Win) | true |
| Glaze | 2728.38 | 0.110061 | 117.171ms | 3223 | 1280 | 1967.85 | 1126.56 | 0.0693001 | 0.884013 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 847.727 | 0.144814 | 671.042ms | 5839 | 80 | 7238.92 | 6568.75 | 0.0190331 | 2.8935 | 1(Win) | true |
| Jsonifier | 835.563 | 0.119256 | 690.217ms | 5839 | 160 | 10106.5 | 6664.38 | 0.404896 | 2.93663 | 2(Loss) | true |
| Glaze | 696.644 | 0.198337 | 807.143ms | 5839 | 30 | 7540.23 | 7993.33 | 0.0834725 | 3.52678 | 3(Loss) | true |
| simdjson (ondemand) | 691.525 | 0.169652 | 826.038ms | 5839 | 80 | 14930.4 | 8052.5 | 0.530587 | 3.55813 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1012.46 | 0.215917 | 653.161ms | 5839 | 40 | 5641.03 | 5500 | 0.243013 | 2.43135 | 1(Win) | true |
| Jsonifier | 996.322 | 0.602867 | 652.637ms | 5839 | 640 | 726609 | 5589.06 | 0.601867 | 2.47238 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 829.553 | 0.734609 | 761.513ms | 5839 | 640 | 1.55626e+06 | 6712.66 | 0.0535656 | 2.97086 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 818.096 | 0.210537 | 771.389ms | 5839 | 30 | 6160.92 | 6806.67 | 0.0978474 | 3.011 | 3(Tie) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6341.15 | 0.265971 | 108.986ms | 6938 | 320 | 2464.64 | 1043.44 | 0.0897666 | 0.378455 | 1(Win) | true |
| Glaze | 3426.4 | 0.146972 | 203.974ms | 6960 | 320 | 2593.95 | 1937.19 | 0.0805932 | 0.712408 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4293 | 0.394694 | 105.751ms | 6938 | 80 | 2960.44 | 1541.25 | 0.407166 | 0.564792 | 1(Win) | true |
| Glaze | 3933.38 | 0.378821 | 176.468ms | 6960 | 40 | 1634.62 | 1687.5 | 0.147929 | 0.618247 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1036.4 | 0.236671 | 457.18ms | 4857 | 4890 | 547114 | 4469.3 | 0.305262 | 2.37128 | 1(Win) | true |
| Jsonifier (two-stage) | 837.246 | 0.509304 | 572.808ms | 4857 | 1280 | 1.01623e+06 | 5532.42 | 0.435412 | 2.93937 | 2(Loss) | true |
| Glaze | 754.435 | 0.267378 | 621.977ms | 4857 | 2560 | 689898 | 6139.69 | 0.0101807 | 3.26257 | 3(Loss) | true |
| simdjson (ondemand) | 637.92 | 0.472628 | 739.659ms | 4857 | 640 | 753742 | 7261.09 | 0.330325 | 3.86663 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1534.41 | 0.138351 | 355.047ms | 4857 | 160 | 2790.88 | 3018.75 | 0.330169 | 1.5971 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 1193.33 | 0.460757 | 444.235ms | 4857 | 1280 | 409417 | 3881.56 | 4.02565 | 2.05874 | -(Loss) | false |
| Jsonifier (two-stage) | 1161.75 | 0.240542 | 458.226ms | 4857 | 4890 | 449784 | 3987.1 | 0.210751 | 2.11403 | 3(Loss) | true |
| simdjson (ondemand) | 863.391 | 0.223605 | 590.138ms | 4857 | 4890 | 703711 | 5364.89 | 0.080974 | 2.85088 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7368.82 | 0.203295 | 72.1331ms | 4857 | 1280 | 2090.28 | 628.594 | 0.715696 | 0.319895 | 1(Win) | true |
| Glaze | 2643.49 | 0.575009 | 180.515ms | 4857 | 2560 | 259878 | 1752.23 | 0.820372 | 0.919206 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8360.06 | 0.503591 | 59.7496ms | 4857 | 320 | 2491.28 | 554.062 | 0.169492 | 0.279816 | 1(Win) | true |
| Glaze | 3203.8 | 0.320274 | 157.232ms | 4857 | 640 | 13722.4 | 1445.78 | 0.0324324 | 0.756058 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1212.63 | 0.256027 | 548.005ms | 6701 | 40 | 7282.05 | 5270 | 0.572519 | 2.02964 | 1(Win) | true |
| Jsonifier (two-stage) | 1152.38 | 0.364842 | 578.773ms | 6701 | 2560 | 1.04794e+06 | 5545.55 | 0.229106 | 2.13663 | 2(Loss) | true |
| Glaze | 981.643 | 0.248951 | 667.003ms | 6701 | 2560 | 672419 | 6510.08 | 0.00599995 | 2.50925 | 3(Loss) | true |
| simdjson (ondemand) | 530.485 | 0.213345 | 739.312ms | 6701 | 30 | 19816.1 | 12046.7 | 0.0830795 | 4.64981 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1612.76 | 0.233677 | 467.962ms | 6701 | 40 | 3429.49 | 3962.5 | 0.606187 | 1.5265 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1592.67 | 0.111939 | 463.624ms | 6701 | 80 | 1613.92 | 4012.5 | 0.753296 | 1.54299 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1590.55 | 0.255052 | 458.438ms | 6701 | 4890 | 513513 | 4017.83 | 0.658134 | 1.54445 | 2(Tie) | true |
| simdjson (ondemand) | 1215.23 | 0.872734 | 574.804ms | 6701 | 320 | 674030 | 5258.75 | 0.0949893 | 2.01335 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6558.79 | 0.236726 | 112.033ms | 7376 | 320 | 2062.7 | 1072.5 | 0.175131 | 0.367699 | 1(Win) | true |
| Glaze | 2784.48 | 0.195955 | 251.552ms | 7376 | 80 | 1960.44 | 2526.25 | 0.049505 | 0.879386 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7150.5 | 0.297396 | 104.044ms | 7376 | 160 | 1369.5 | 983.75 | 0 | 0.334904 | 1(Win) | true |
| Glaze | 3234.16 | 0.318793 | 221.487ms | 7376 | 40 | 1923.08 | 2175 | 0.0765697 | 0.751254 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1138.12 | 0.736517 | 143.459ms | 1691 | 1280 | 139407 | 1416.95 | 0.817121 | 2.12733 | 1(Win) | true |
| Glaze | 1035.97 | 0.591126 | 161.038ms | 1691 | 30 | 2540.23 | 1556.67 | 0 | 2.35604 | 2(Loss) | true |
| Jsonifier (two-stage) | 994.32 | 0.216421 | 175.111ms | 1691 | 160 | 1971.31 | 1621.88 | 0.0385505 | 2.45354 | 3(Loss) | true |
| simdjson (ondemand) | 670.285 | 0.103968 | 254.65ms | 1691 | 320 | 2002.25 | 2405.94 | 0.194452 | 3.64958 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1569.02 | 0.244085 | 128.768ms | 1691 | 320 | 2014.01 | 1027.81 | 0.0912964 | 1.53419 | 1(Win) | true |
| Glaze | 1346.69 | 0.160694 | 147.398ms | 1691 | 320 | 1184.95 | 1197.5 | 0 | 1.79584 | 2(Loss) | true |
| Jsonifier (two-stage) | 1275.56 | 0.31315 | 158.721ms | 1691 | 4890 | 76647.3 | 1264.27 | 0.0445585 | 1.8895 | 3(Loss) | true |
| simdjson (ondemand) | 770.802 | 0.114955 | 236.987ms | 1691 | 320 | 1851 | 2092.19 | 0.254567 | 3.167 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9342.5 | 0.368865 | 23.9478ms | 1996 | 640 | 361.502 | 203.75 | 0.609756 | 0.228606 | 1(Win) | true |
| Glaze | 3199.22 | 0.891938 | 65.0161ms | 1996 | 80 | 2253.16 | 595 | 0.421941 | 0.729459 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11105.4 | 1.04286 | 20.4827ms | 1996 | 640 | 2044.97 | 171.406 | 1.19926 | 0.184327 | 1(Win) | true |
| Glaze | 4026.07 | 0.178995 | 51.7557ms | 1996 | 4890 | 3502.27 | 472.802 | 0.730042 | 0.570849 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1186.18 | 0.567057 | 177.246ms | 2158 | 40 | 3871.79 | 1735 | 0.0961538 | 2.0488 | 1(Win) | true |
| Jsonifier (two-stage) | 1168.5 | 0.219366 | 191.098ms | 2158 | 160 | 2388.36 | 1761.25 | 0.424028 | 2.07988 | 2(Loss) | true |
| Jsonifier | 1135.8 | 0.361911 | 182.783ms | 2158 | 4890 | 210286 | 1811.96 | 0.109271 | 2.14385 | 3(Loss) | true |
| simdjson (ondemand) | 847.361 | 0.222085 | 252.372ms | 2158 | 80 | 2327.53 | 2428.75 | 0.0514403 | 2.88613 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1538.71 | 0.407238 | 161.256ms | 2158 | 80 | 2373.42 | 1337.5 | 0.187266 | 1.57303 | 1(Win) | true |
| Jsonifier | 1505.65 | 0.203378 | 165.542ms | 2158 | 320 | 2472.96 | 1366.88 | 0.364465 | 1.60822 | 2(Loss) | true |
| Jsonifier (two-stage) | 1496.07 | 0.194381 | 164.078ms | 2158 | 320 | 2288.01 | 1375.62 | 0.0909504 | 1.61677 | 3(Loss) | true |
| simdjson (ondemand) | 965.078 | 0.122973 | 235.797ms | 2158 | 320 | 2200.63 | 2132.5 | 0.589623 | 2.52845 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9255.38 | 0.292883 | 33.5938ms | 2866 | 640 | 478.775 | 295.312 | 0.961538 | 0.241163 | 1(Win) | true |
| Glaze | 3208.49 | 0.49886 | 89.9056ms | 2866 | 160 | 2889.54 | 851.875 | 0.368189 | 0.738904 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11548.2 | 1.67441 | 26.4932ms | 2866 | 2560 | 40205.5 | 236.68 | 0.547627 | 0.188664 | 1(Win) | true |
| Glaze | 2447.21 | 0.309732 | 74.1723ms | 2866 | 160 | 1914.7 | 1116.88 | 0.611791 | 0.981213 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1230.46 | 0.196522 | 354.804ms | 4390 | 40 | 1788.46 | 3402.5 | 0.122309 | 1.9999 | 1(Win) | true |
| Jsonifier (two-stage) | 1057.23 | 0.198097 | 412.432ms | 4390 | 40 | 2461.54 | 3960 | 0 | 2.32652 | 2(Loss) | true |
| Glaze | 771.492 | 0.196242 | 551.191ms | 4390 | 30 | 3402.3 | 5426.67 | 0.369914 | 3.19048 | 3(Loss) | true |
| simdjson (ondemand) | 573.787 | 0.230751 | 740.171ms | 4390 | 2560 | 725693 | 7296.48 | 0.448493 | 4.29723 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1427.06 | 0.18134 | 345.073ms | 4390 | 80 | 2264.24 | 2933.75 | 0.384944 | 1.71827 | 1(Win) | true |
| Jsonifier (two-stage) | 1190.48 | 0.212906 | 395.993ms | 4390 | 4890 | 274138 | 3516.75 | 0.0708728 | 2.06291 | 2(Loss) | true |
| Glaze | 912.12 | 0.19119 | 508.926ms | 4390 | 30 | 2310.34 | 4590 | 0.145033 | 2.68864 | 3(Loss) | true |
| simdjson (ondemand) | 622.316 | 0.231917 | 747.553ms | 4390 | 40 | 9737.18 | 6727.5 | 0.260805 | 3.96011 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6632.29 | 0.826126 | 61.2492ms | 4390 | 80 | 2175.63 | 631.25 | 0.59761 | 0.357278 | 1(Win) | true |
| Glaze | 1654.79 | 0.290039 | 167.366ms | 4390 | 40 | 2153.85 | 2530 | 0 | 1.47811 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7639.18 | 0.254909 | 58.8285ms | 4390 | 1280 | 2498.14 | 548.047 | 0.645624 | 0.306237 | 1(Win) | true |
| Glaze | 2932.84 | 0.500872 | 158.192ms | 4390 | 40 | 2044.87 | 1427.5 | 0.406977 | 0.825308 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1972.12 | 0.168415 | 467.514ms | 9378 | 40 | 2333.33 | 4535 | 0.110375 | 1.24531 | 1(Win) | true |
| Jsonifier (two-stage) | 1902 | 0.402736 | 489.846ms | 9378 | 320 | 114760 | 4702.19 | 0.245293 | 1.29259 | 2(Loss) | true |
| Glaze | 1306.22 | 0.958352 | 699.587ms | 9378 | 320 | 1.3778e+06 | 6846.88 | 0.2731 | 1.88587 | 3(Loss) | true |
| simdjson (ondemand) | 1164.15 | 0.146553 | 823.034ms | 9378 | 40 | 5070.51 | 7682.5 | 0.010846 | 2.12078 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2200.14 | 0.152226 | 469.992ms | 9378 | 80 | 3063.29 | 4065 | 0.184843 | 1.11882 | 1(Win) | true |
| Jsonifier (two-stage) | 2092.39 | 0.273072 | 478.751ms | 9378 | 2560 | 348763 | 4274.34 | 0.147352 | 1.17404 | 2(Loss) | true |
| Glaze | 1525.72 | 0.0674279 | 642.108ms | 9378 | 160 | 2499.61 | 5861.88 | 0.010661 | 1.61455 | 3(Loss) | true |
| simdjson (ondemand) | 1212.96 | 0.275373 | 815.663ms | 9378 | 30 | 12367.8 | 7373.33 | 0.226552 | 2.02878 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10169.4 | 0.385956 | 111.922ms | 11521 | 4890 | 85031.1 | 1080.43 | 0.0325507 | 0.236748 | 1(Win) | true |
| Glaze | 3361.31 | 0.106086 | 335.416ms | 11521 | 320 | 3847.96 | 3268.75 | 0.0573285 | 0.729889 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12208.1 | 0.397842 | 95.4485ms | 11521 | 40 | 512.821 | 900 | 0 | 0.196216 | 1(Win) | true |
| Glaze | 3961.61 | 0.456166 | 287.891ms | 11521 | 1280 | 204876 | 2773.44 | 0.0112689 | 0.618287 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1400.26 | 0.330278 | 321.859ms | 4669 | 2560 | 282379 | 3179.92 | 0.00736992 | 1.7507 | 1(Win) | true |
| Jsonifier (two-stage) | 1010.24 | 0.244997 | 451.459ms | 4669 | 2560 | 298512 | 4407.58 | 0.284563 | 2.43352 | 2(Loss) | true |
| Glaze | 831.698 | 0.35501 | 550.769ms | 4669 | 320 | 115597 | 5353.75 | 0.0816517 | 2.9593 | 3(Loss) | true |
| simdjson (ondemand) | 729.282 | 0.218104 | 619.908ms | 4669 | 4890 | 867148 | 6105.6 | 0.0924979 | 3.37808 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1525.43 | 0.391803 | 312.501ms | 4669 | 2560 | 334841 | 2918.98 | 0.440872 | 1.60618 | 1(Win) | true |
| Jsonifier (two-stage) | 1092.52 | 0.0835434 | 439.894ms | 4669 | 160 | 1854.95 | 4075.62 | 0.41234 | 2.24656 | 2(Loss) | true |
| Glaze | 947.384 | 0.152365 | 503.812ms | 4669 | 40 | 2051.28 | 4700 | 0.494001 | 2.59888 | 3(Loss) | true |
| simdjson (ondemand) | 817.11 | 0.26936 | 566.934ms | 4669 | 2560 | 551559 | 5449.34 | 0.330111 | 3.01273 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11075.5 | 0.558536 | 45.249ms | 4669 | 1280 | 6454.04 | 402.031 | 0.390168 | 0.207189 | 1(Win) | true |
| Glaze | 2506.8 | 0.350437 | 185.329ms | 4669 | 80 | 3099.68 | 1776.25 | 0.211566 | 0.97138 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13230 | 0.566076 | 37.7338ms | 4669 | 640 | 2323.06 | 336.562 | 0.277778 | 0.170967 | 1(Win) | true |
| Glaze | 2813.99 | 0.139424 | 163.983ms | 4669 | 640 | 3115 | 1582.34 | 0.403226 | 0.864314 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1741.48 | 0.128491 | 457.334ms | 7932 | 80 | 2492.09 | 4343.75 | 0.827626 | 1.41317 | 1(Win) | true |
| Jsonifier | 1716.3 | 0.371234 | 449.2ms | 7932 | 2560 | 685349 | 4407.46 | 1.06536 | 1.43284 | 2(Loss) | true |
| simdjson (ondemand) | 1203.01 | 0.199517 | 645.551ms | 7932 | 4890 | 769654 | 6288.02 | 0.802937 | 2.04784 | 3(Loss) | true |
| Glaze | 1175.07 | 0.0931998 | 663.657ms | 7932 | 80 | 2879.75 | 6437.5 | 0.155581 | 2.09652 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1838.84 | 0.0761651 | 435.27ms | 7932 | 160 | 1570.75 | 4113.75 | 0.0608088 | 1.33775 | 1(Win) | true |
| Jsonifier (two-stage) | 1798.94 | 0.189448 | 454.267ms | 7932 | 40 | 2538.46 | 4205 | 0.19857 | 1.36334 | 2(Loss) | true |
| simdjson (ondemand) | 1365.92 | 0.297641 | 577.896ms | 7932 | 2560 | 695566 | 5538.05 | 0.284151 | 1.80044 | 3(Loss) | true |
| Glaze | 1276.72 | 0.492245 | 623.053ms | 7932 | 160 | 136101 | 5925 | 0.381194 | 1.92845 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7852.11 | 0.699172 | 103.595ms | 9249 | 30 | 1850.57 | 1123.33 | 0 | 0.307442 | 1(Win) | true |
| Glaze | 3153.95 | 0.468989 | 281.46ms | 9249 | 30 | 5160.92 | 2796.67 | 0.237812 | 0.780365 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5909.91 | 0.13942 | 107.082ms | 9249 | 320 | 1385.58 | 1492.5 | 0.125786 | 0.409517 | 1(Win) | true |
| Glaze | 3489.18 | 0.278963 | 257.963ms | 9249 | 2560 | 127314 | 2527.97 | 0.668886 | 0.700906 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 351.609 | 0.154909 | 1271.26ms | 4604 | 40 | 14967.9 | 12487.5 | 0.0333778 | 7.02449 | 1(Win) | true |
| Jsonifier (two-stage) | 327.272 | 0.282671 | 1367.81ms | 4604 | 1280 | 1.84088e+06 | 13416.1 | 0.0139738 | 7.54726 | 2(Loss) | true |
| Glaze | 141.075 | 0.102977 | 3181.35ms | 4604 | 30 | 30816.1 | 31123.3 | 0.362821 | 17.5306 | 3(Loss) | true |
| simdjson (ondemand) | 89.5462 | 0.216229 | 4942.95ms | 4604 | 640 | 7.19423e+06 | 49033 | 0.517052 | 27.6291 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 418.413 | 0.29912 | 1211.09ms | 4604 | 80 | 78821.2 | 10493.8 | 0.202912 | 5.89913 | 1(Win) | true |
| Jsonifier (two-stage) | 383.286 | 0.353671 | 1314.89ms | 4604 | 640 | 1.05052e+06 | 11455.5 | 0.0122743 | 6.4418 | 2(Loss) | true |
| Glaze | 152.965 | 0.110805 | 3084.69ms | 4604 | 4890 | 4.94662e+06 | 28704 | 0.00659132 | 16.1682 | 3(Loss) | true |
| simdjson (ondemand) | 93.8353 | 0.251413 | 4793.2ms | 4604 | 640 | 8.85716e+06 | 46791.7 | 0.405354 | 26.3671 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1542.82 | 0.181309 | 313.5ms | 4918 | 80 | 2430.38 | 3040 | 0.0823045 | 1.59302 | 1(Win) | true |
| Glaze | 648.132 | 0.306616 | 693.776ms | 4604 | 2560 | 1.10452e+06 | 6774.41 | 0.00865002 | 3.80241 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1637.77 | 0.198816 | 293.858ms | 4918 | 80 | 2593.35 | 2863.75 | 0.04363 | 1.49396 | 1(Win) | true |
| Glaze | 678.278 | 0.126855 | 663.846ms | 4604 | 30 | 2022.99 | 6473.33 | 0.154719 | 3.63383 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1210.81 | 0.587159 | 1448.41ms | 18245 | 320 | 2.27821e+06 | 14370.3 | 0.0152247 | 2.03922 | 1(Win) | true |
| Jsonifier | 1084.55 | 0.129178 | 1626.44ms | 18245 | 30 | 12885.1 | 16043.3 | 0.0623701 | 2.27751 | 2(Loss) | true |
| Glaze | 485.866 | 0.395289 | 3586.11ms | 18245 | 320 | 6.41259e+06 | 35811.9 | 0.146385 | 5.09053 | 3(Loss) | true |
| simdjson (ondemand) | 347.348 | 0.160256 | 5048.27ms | 18245 | 1280 | 8.24894e+06 | 50093.2 | 0.192861 | 7.12268 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1428.26 | 0.124306 | 1419.91ms | 18245 | 40 | 9173.08 | 12182.5 | 0.442659 | 1.73061 | 1(Win) | true |
| Jsonifier | 1257.51 | 0.12243 | 1604.97ms | 18245 | 30 | 8609.2 | 13836.7 | 0.0482044 | 1.9631 | 2(Loss) | true |
| Glaze | 530.383 | 0.192727 | 3483.46ms | 18245 | 1280 | 5.11687e+06 | 32806.1 | 0.778802 | 4.66392 | 3(Loss) | true |
| simdjson (ondemand) | 363.531 | 0.223424 | 4969.82ms | 18245 | 640 | 7.31888e+06 | 47863.3 | 0.352949 | 6.80631 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5369.62 | 0.314925 | 451.104ms | 24893 | 2560 | 496275 | 4421.13 | 0.713195 | 0.457519 | 1(Win) | true |
| Glaze | 2552.03 | 0.148698 | 925.682ms | 24579 | 40 | 7461.54 | 9185 | 0.37961 | 0.967609 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5641.16 | 0.223852 | 432.802ms | 24893 | 4890 | 433960 | 4208.32 | 0.0660136 | 0.43554 | 1(Win) | true |
| Glaze | 2888.47 | 0.183246 | 823.35ms | 24579 | 4890 | 1.08136e+06 | 8115.15 | 0.0702914 | 0.853771 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 421.677 | 0.370107 | 1088.73ms | 4604 | 640 | 950485 | 10412.5 | 0.182739 | 5.85556 | 1(Win) | true |
| Jsonifier (two-stage) | 377.645 | 0.267906 | 1197.9ms | 4604 | 1280 | 1.24187e+06 | 11626.6 | 1.41106 | 6.54022 | 2(Loss) | true |
| simdjson (ondemand) | 177.054 | 0.235748 | 2492.9ms | 4604 | 1280 | 4.37489e+06 | 24798.8 | 0.344717 | 13.9668 | 3(Loss) | true |
| Glaze | 137.918 | 0.126485 | 3210.63ms | 4604 | 2560 | 4.15097e+06 | 31835.8 | 0.177493 | 17.9336 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 508.762 | 0.136858 | 1043.74ms | 4604 | 4890 | 682170 | 8630.2 | 0.969432 | 4.84978 | 1(Win) | true |
| Jsonifier (two-stage) | 461.816 | 0.127087 | 1147.68ms | 4604 | 40 | 5839.74 | 9507.5 | 0.653083 | 5.34188 | 2(Loss) | true |
| simdjson (ondemand) | 190.936 | 0.157536 | 2489.22ms | 4604 | 2560 | 3.35967e+06 | 22995.8 | 0.828156 | 12.9501 | 3(Loss) | true |
| Glaze | 151.386 | 0.366996 | 3049.32ms | 4604 | 320 | 3.62554e+06 | 29003.4 | 0.0140089 | 16.3384 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1682.57 | 0.147955 | 298.368ms | 4918 | 80 | 1360.76 | 2787.5 | 0.179051 | 1.45144 | 1(Win) | true |
| Glaze | 675.026 | 0.195922 | 650.164ms | 4604 | 4890 | 794156 | 6504.52 | 0.265964 | 3.65095 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1728.56 | 0.423112 | 278.498ms | 4918 | 30 | 3954.02 | 2713.33 | 0.245098 | 1.42265 | 1(Win) | true |
| Glaze | 699.977 | 0.301171 | 630.601ms | 4604 | 1280 | 456812 | 6272.66 | 0.221206 | 3.51975 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1326.74 | 0.382317 | 1320.44ms | 18245 | 640 | 1.60895e+06 | 13114.7 | 0.270906 | 1.86131 | 1(Win) | true |
| Jsonifier | 1209.41 | 0.236932 | 1464.69ms | 18245 | 2560 | 2.97459e+06 | 14387 | 0.138936 | 2.04249 | 2(Loss) | true |
| simdjson (ondemand) | 659.226 | 0.13686 | 2646.1ms | 18245 | 4890 | 6.38085e+06 | 26394.3 | 0.0642052 | 3.75094 | 3(Loss) | true |
| Glaze | 520.312 | 0.185765 | 3434.68ms | 18245 | 1280 | 4.93969e+06 | 33441.1 | 0.136248 | 4.75411 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1634.17 | 0.130188 | 1264.06ms | 18245 | 40 | 7685.9 | 10647.5 | 0.196048 | 1.5119 | 1(Win) | true |
| Jsonifier | 1406.01 | 0.207952 | 1403.72ms | 18245 | 2560 | 1.69542e+06 | 12375.3 | 0.332533 | 1.75656 | 2(Loss) | true |
| simdjson (ondemand) | 697.191 | 0.10368 | 2642.2ms | 18245 | 4890 | 3.27404e+06 | 24957 | 0.502543 | 3.54644 | 3(Loss) | true |
| Glaze | 553.695 | 0.160547 | 3420.97ms | 18245 | 1280 | 3.25807e+06 | 31424.8 | 0.0665829 | 4.46764 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5276.25 | 0.373869 | 458.25ms | 24893 | 1280 | 362204 | 4499.38 | 0.287406 | 0.465689 | 1(Win) | true |
| Glaze | 2584.92 | 0.294689 | 925.114ms | 24579 | 1280 | 914057 | 9068.12 | 0.0189502 | 0.954802 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5769.09 | 0.0666562 | 429.543ms | 24893 | 320 | 2407.52 | 4115 | 0.0455443 | 0.426175 | 1(Win) | true |
| Glaze | 2931.19 | 0.828727 | 810.734ms | 24579 | 320 | 1.40544e+06 | 7996.88 | 0.0780945 | 0.840896 | 2(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 885.288 | 0.197777 | 588.468ms | 5094 | 40 | 4711.54 | 5487.5 | 0.106189 | 2.77609 | 1(Win) | true |
| Jsonifier (two-stage) | 731.654 | 0.195772 | 672.121ms | 5094 | 4890 | 826262 | 6639.78 | 0.29635 | 3.3566 | 2(Loss) | true |
| Glaze | 580.224 | 0.595413 | 850.587ms | 5094 | 640 | 1.59053e+06 | 8372.66 | 0.271332 | 4.24961 | 3(Loss) | true |
| simdjson (ondemand) | 436.676 | 0.150101 | 1147.97ms | 5094 | 40 | 11153.8 | 11125 | 0.164523 | 5.64214 | 4(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1069.46 | 0.19126 | 585.864ms | 5094 | 40 | 3019.23 | 4542.5 | 0.383772 | 2.30231 | 1(Win) | true |
| Jsonifier (two-stage) | 893.531 | 0.0959583 | 674.765ms | 5094 | 160 | 4354.95 | 5436.88 | 0.263701 | 2.75475 | 2(Loss) | true |
| Glaze | 733.597 | 0.595584 | 795.651ms | 5094 | 320 | 497782 | 6622.19 | 0.0897412 | 3.35916 | 3(Loss) | true |
| simdjson (ondemand) | 508.482 | 0.180268 | 1106.13ms | 5094 | 4890 | 1.45048e+06 | 9553.97 | 0.291662 | 4.8526 | 4(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7104.96 | 0.218284 | 73.4867ms | 5094 | 640 | 1425.67 | 683.75 | 0.182482 | 0.33213 | 1(Win) | true |
| Glaze | 2396.06 | 0.466824 | 215.111ms | 5094 | 40 | 3583.33 | 2027.5 | 0.53719 | 1.01966 | 2(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9193.17 | 0.238704 | 56.7317ms | 5094 | 1280 | 2036.65 | 528.438 | 0.353565 | 0.252993 | 1(Win) | true |
| Glaze | 2729.22 | 0.252829 | 193.303ms | 5094 | 80 | 1620.25 | 1780 | 0 | 0.890337 | 2(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1094.42 | 0.298261 | 721.979ms | 8051 | 2560 | 1.12089e+06 | 7015.59 | 0.141068 | 2.24481 | 1(Win) | true |
| Jsonifier (two-stage) | 1054.49 | 0.137871 | 744.294ms | 8051 | 160 | 16124.2 | 7281.25 | 0.410327 | 2.33075 | 2(Loss) | true |
| Glaze | 769.764 | 0.444106 | 1016.04ms | 8051 | 1280 | 2.5117e+06 | 9974.53 | 0.0548572 | 3.20444 | 3(Loss) | true |
| simdjson (ondemand) | 662.479 | 0.361848 | 1183.93ms | 8051 | 640 | 1.12561e+06 | 11589.8 | 0.120131 | 3.71985 | 4(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1345.18 | 0.582979 | 692.698ms | 8051 | 640 | 708640 | 5707.81 | 0.0820569 | 1.82986 | 1(Win) | true |
| Jsonifier (two-stage) | 1264.27 | 0.314937 | 729.765ms | 8051 | 2560 | 936497 | 6073.09 | 0.000643211 | 1.94834 | 2(Loss) | true |
| Glaze | 1003.99 | 0.140363 | 920.261ms | 8051 | 40 | 4608.97 | 7647.5 | 0.163185 | 2.45411 | 3(Loss) | true |
| simdjson (ondemand) | 806.02 | 0.191136 | 1116.55ms | 8051 | 2560 | 848663 | 9525.86 | 0.741603 | 3.06152 | 4(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8922.97 | 0.580113 | 102.591ms | 9255 | 4890 | 161016 | 989.162 | 0.0215738 | 0.267595 | 1(Win) | true |
| Glaze | 2728.82 | 0.519852 | 333.126ms | 9255 | 1280 | 361885 | 3234.45 | 0.0458716 | 0.897696 | 2(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10799.7 | 0.129311 | 85.9215ms | 9255 | 1280 | 1429.58 | 817.266 | 0.314465 | 0.220356 | 1(Win) | true |
| Glaze | 3305.71 | 0.274831 | 282.832ms | 9255 | 40 | 2153.85 | 2670 | 0.124688 | 0.739757 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 5078.65 | 0.722653 | 59.4128ms | 2889 | 160 | 2459.12 | 542.5 | 0.229885 | 0.460614 | 1(Win) | true |
| Jsonifier | 4956.59 | 0.249785 | 60.8476ms | 2889 | 1280 | 2467.6 | 555.859 | 0.238362 | 0.470387 | 2(Loss) | true |
| simdjson (ondemand) | 2910.39 | 0.633704 | 98.5202ms | 2889 | 4890 | 175985 | 946.667 | 0.0632302 | 0.822894 | 3(Loss) | true |
| Glaze | 2548.13 | 0.286278 | 114.309ms | 2889 | 160 | 1533.02 | 1081.25 | 0.345622 | 0.944514 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 5568.64 | 0.107841 | 55.3857ms | 2889 | 4890 | 1392.1 | 494.765 | 0.252169 | 0.417766 | 1(Win) | true |
| Jsonifier | 5482.92 | 0.497512 | 57.1296ms | 2889 | 40 | 250 | 502.5 | 0.165563 | 0.425909 | 2(Loss) | true |
| simdjson (ondemand) | 2978.31 | 0.480007 | 98.9425ms | 2889 | 2560 | 50476.7 | 925.078 | 0.203097 | 0.803061 | 3(Loss) | true |
| Glaze | 2493.36 | 0.317926 | 119.016ms | 2889 | 80 | 987.342 | 1105 | 0.45045 | 0.9624 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6081.16 | 0.21448 | 65.4977ms | 3808 | 320 | 524.98 | 597.188 | 0.157233 | 0.386855 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6030.67 | 0.47293 | 65.3119ms | 3808 | 640 | 5190.83 | 602.188 | 0.103896 | 0.387697 | 1(Tie) | true |
| simdjson (ondemand) | 3639.55 | 0.143219 | 105.037ms | 3808 | 320 | 653.507 | 997.812 | 0.0313283 | 0.659431 | 3(Loss) | true |
| Glaze | 2981.3 | 0.177063 | 128.993ms | 3808 | 320 | 1488.64 | 1218.12 | 0.102512 | 0.810153 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6486.8 | 0.53275 | 61.6963ms | 3808 | 640 | 5693.25 | 559.844 | 0.0279174 | 0.36059 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6441.94 | 0.428524 | 61.6203ms | 3808 | 4890 | 28537.8 | 563.742 | 0.75778 | 0.362077 | 1(Tie) | true |
| simdjson (ondemand) | 3800.23 | 0.291086 | 101.364ms | 3808 | 320 | 2476.1 | 955.625 | 0.130976 | 0.629858 | 3(Loss) | true |
| Glaze | 3044.96 | 0.243179 | 126.074ms | 3808 | 1280 | 10767 | 1192.66 | 0.0524315 | 0.791643 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1450.56 | 0.189604 | 202.97ms | 2889 | 160 | 2075.08 | 1899.38 | 0.22981 | 1.67782 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1179.83 | 0.232783 | 236.583ms | 2889 | 4890 | 144499 | 2335.21 | 0.101105 | 2.06568 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1179.63 | 0.283879 | 246.303ms | 2889 | 4890 | 214971 | 2335.62 | 0.177541 | 2.06933 | 2(Tie) | true |
| Jsonifier (two-stage) | 1163.42 | 0.334252 | 242.164ms | 2889 | 4890 | 306392 | 2368.16 | 0.210881 | 2.09951 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1746.54 | 0.297824 | 182.687ms | 2889 | 80 | 1765.82 | 1577.5 | 0 | 1.38966 | 1(Win) | true |
| Jsonifier (two-stage) | 1373.01 | 0.230833 | 226.55ms | 2889 | 30 | 643.678 | 2006.67 | 0.333333 | 1.78043 | 2(Loss) | true |
| Glaze | 1339.9 | 0.271432 | 235.794ms | 2889 | 80 | 2492.09 | 2056.25 | 0.30303 | 1.81669 | 3(Loss) | true |
| simdjson (ondemand) | 1313.55 | 0.239508 | 229.334ms | 2889 | 80 | 2018.99 | 2097.5 | 0.592417 | 1.85697 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6865.88 | 0.253979 | 45.339ms | 2963 | 2560 | 2797.09 | 411.562 | 0.152091 | 0.333606 | 1(Win) | true |
| Glaze | 3659.39 | 0.358542 | 83.0439ms | 2963 | 320 | 2452.88 | 772.188 | 0.362903 | 0.647559 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8419.33 | 1.13157 | 37.8505ms | 2963 | 160 | 2307.78 | 335.625 | 0.185874 | 0.269651 | 1(Win) | true |
| Glaze | 4306.14 | 0.206603 | 74.2533ms | 2963 | 2560 | 4705.45 | 656.211 | 0.460471 | 0.549274 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 1523.58 | 0.352649 | 241.552ms | 3808 | 2560 | 180880 | 2383.59 | 0.0360668 | 1.60401 | 1(Win) | true |
| Jsonifier | 1476.26 | 0.369804 | 258.633ms | 3808 | 30 | 2482.76 | 2460 | 0 | 1.66073 | 2(Loss) | true |
| Jsonifier (two-stage) | 1442.54 | 0.220925 | 263.168ms | 3808 | 80 | 2474.68 | 2517.5 | 0.0992063 | 1.69439 | 3(Loss) | true |
| Glaze | 1355.7 | 0.13802 | 278.842ms | 3808 | 160 | 2187.11 | 2678.75 | 0.187003 | 1.8044 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) STATISTICAL TIE | 1706.98 | 0.236131 | 236.112ms | 3808 | 80 | 2018.99 | 2127.5 | 0.117371 | 1.44065 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1700.98 | 0.357734 | 240.735ms | 3808 | 40 | 2333.33 | 2135 | 0.0780031 | 1.43502 | 1(Tie) | true |
| Glaze | 1554.87 | 0.114799 | 263.942ms | 3808 | 320 | 2300.55 | 2335.62 | 0.268312 | 1.57264 | 3(Loss) | true |
| Jsonifier (two-stage) | 1010.88 | 0.231339 | 254.912ms | 3808 | 40 | 2762.82 | 3592.5 | 0.392791 | 2.42589 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5472.21 | 0.434171 | 77.425ms | 4300 | 4890 | 51765.8 | 749.387 | 0.133813 | 0.43309 | 1(Win) | true |
| Glaze | 3054.89 | 0.465655 | 148.482ms | 4300 | 4890 | 191066 | 1342.37 | 0.0166711 | 0.791752 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6259.88 | 0.503812 | 69.3157ms | 4300 | 4890 | 53266.2 | 655.092 | 0.211269 | 0.376027 | 1(Win) | true |
| Glaze | 3887.01 | 0.755097 | 109.535ms | 4300 | 40 | 2538.46 | 1055 | 0.157729 | 0.613419 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 22484.9 | 0.174169 | 2021.67ms | 466906 | 2560 | 3.04552e+06 | 19803.4 | 0.622961 | 0.109904 | 1(Win) | true |
| simdjson (ondemand) | 19792.7 | 0.316435 | 2321.28ms | 466906 | 640 | 3.24339e+06 | 22497 | 0.472422 | 0.124884 | 2(Loss) | true |
| Glaze | 1587.11 | 0.21182 | 7274.75ms | 466906 | 80 | 2.82531e+07 | 280558 | 0.77542 | 1.55978 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 22052.8 | 0.154182 | 2024.89ms | 466906 | 4890 | 4.73924e+06 | 20191.4 | 0.180536 | 0.112033 | 1(Win) | true |
| simdjson (ondemand) | 19544.4 | 0.145243 | 2306.66ms | 466906 | 4890 | 5.35444e+06 | 22782.9 | 0.948016 | 0.126486 | 2(Loss) | true |
| Glaze | 1631.98 | 0.438424 | 6914.91ms | 466906 | 40 | 5.72374e+07 | 272845 | 0.204216 | 1.51687 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 2756.76 | 0.266076 | 6206.37ms | 699405 | 160 | 6.63119e+07 | 241952 | 0.427002 | 0.897971 | 1(Win) | true |
| Jsonifier | 2396.07 | 0.345618 | 7504.42ms | 699405 | 320 | 2.9621e+08 | 278374 | 0.102612 | 1.03283 | 2(Loss) | true |
| simdjson (ondemand) | 1353.35 | 0.275798 | 7086.15ms | 767297 | 320 | 7.11605e+08 | 540696 | 0.162143 | 1.82907 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4032.69 | 0.0946804 | 8568.36ms | 699405 | 2560 | 6.27809e+07 | 165399 | 0.391825 | 0.613792 | 1(Win) | true |
| Glaze | 2827.34 | 0.172565 | 6109.45ms | 699405 | 320 | 5.30344e+07 | 235913 | 0.12925 | 0.875543 | 2(Loss) | true |
| simdjson (ondemand) | 1314.69 | 0.702798 | 7161.31ms | 767297 | 40 | 6.12068e+08 | 556595 | 2.20816 | 1.88248 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2897.45 | 0.108375 | 5415.76ms | 631514 | 1280 | 6.49532e+07 | 207858 | 0.0521209 | 0.854314 | 1(Win) | true |
| Glaze | 2328.12 | 0.226528 | 6641.38ms | 631514 | 160 | 5.4944e+07 | 258689 | 0.0999237 | 1.06333 | 2(Loss) | true |
