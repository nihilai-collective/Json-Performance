# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on macOS 25.6.0 using the GCC 16.2.0 compiler).  

Latest results: (Nov 30, 2026)
#### Here are the commits we used:
----
| Jsonifier: [b2e57bf](https://github.com/nihilai-collective/Jsonifier/commit/b2e57bf)  
| Glaze: [283c9664](https://github.com/stephenberry/glaze/commit/283c9664)  
| simdjson: [6584ccc9c](https://github.com/simdjson/simdjson/commit/6584ccc9c)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation / Backends |
| :--- | :--- |
| **Jsonifier** | `NEON` |
| **simdjson (ondemand)** | `arm64` |
| **simdjson (reflection)** | `arm64` |
| **Glaze** | utf8: `NEON64`, escape: `NEON`, float: `NEON`, struct-skip: `NEON64` |

> **How the sampling/convergence works (Apple M2 Pro (Virtual)-NEON):**  
> The iterations grow geometrically (100 → 200 → 400 ...) up to a max of 100000.  
> Scores come from a trailing window of `max(iterations/10, 30)` (capped at 100000) over at most 5s.  
> The epoch that counts is whichever one has the lowest (RSE + epoch-over-epoch mean shift).  
> Converged means RSE ≤ 10% and mean shift ≤ 5%. Ties get called using Welch's t-test with Bessel-corrected variance.

---

##### The Test Variants
* **Standard vs. (Reused):** Standard builds, parses/serializes, and tears everything down every iteration. `(Reused)` keeps the buffer/object around across iterations and clears it outside the timed region, so you just see the raw parse/format throughput.
* **Document Sizes:** "Small" tests cap minified payloads at 5 KiB (via `GenerateSmallJson.py`), so dispatch/setup/small-alloc latency dominates instead of bulk SIMD throughput.
* **Key Traversal Order:** Standard tests go in key order, `Reverse` tests go backwards, which hits single-pass forward-only decoders (simdjson On Demand) with an $O(N^2)$ penalty that hash/DOM-indexed ones dodge.

##### A Few Details
* **simdjson (ondemand):** Includes the harness mapping layer (`include/common.hpp`). On MSVC it uses `find_field` / `find_field_unordered` instead, because of some pretty severe compiler overhead when instantiating `object::for_each`.
* **simdjson (reflection):** The C++26 static reflection API (P2996). Minified serialization only, for now.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. The Partial tests always use two-stage parsing.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [23af44c](https://github.com/nihilai-collective/benchmarksuite/commit/23af44c)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2416.61 | 1.92736 | 41.6771ms | 905 | 4890 | 231697 | 357.144 | 0.322758 | 1(Win) | true |
| Glaze | 1586.12 | 1.35177 | 60.023ms | 905 | 4890 | 264569 | 544.144 | 0.674185 | 2(Loss) | true |
| simdjson (reflection) | 993.411 | 1.56983 | 94.091ms | 905 | 640 | 119049 | 868.8 | 0.366972 | 3(Loss) | true |
| simdjson (ondemand) | 410.94 | 0.393376 | 209.143ms | 905 | 4890 | 333783 | 2100.25 | 0.405584 | 4(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1942.11 | 2.69737 | 46.826ms | 905 | 2560 | 367849 | 444.4 | 0.497512 | 1(Win) | true |
| Glaze | 1426.5 | 1.17922 | 59.7299ms | 905 | 4890 | 248917 | 605.029 | 1.07401 | 2(Loss) | true |
| simdjson (reflection) | 1013.95 | 1.68283 | 88.9129ms | 905 | 640 | 131318 | 851.2 | 1.33333 | 3(Loss) | true |
| simdjson (ondemand) | 421.959 | 0.403419 | 210.142ms | 905 | 1280 | 87152.5 | 2045.4 | 1.51194 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1467.32 | 2.35508 | 51.1122ms | 905 | 1280 | 245624 | 588.2 | 3.99576 | 1(Win) | true |
| simdjson (reflection) | 221.443 | 0.370197 | 437.855ms | 905 | 2560 | 532940 | 3897.5 | 1.19905 | 2(Loss) | true |
| Glaze | 128.644 | 0.24582 | 679.679ms | 905 | 2560 | 696292 | 6709 | 0.243852 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3715.35 | 3.60878 | 33.7341ms | 905 | 2560 | 179912 | 232.3 | 1.17596 | 1(Win) | true |
| simdjson (reflection) | 2415.9 | 2.08487 | 47.9439ms | 905 | 4890 | 271274 | 357.248 | 1.28537 | 2(Loss) | true |
| Glaze | 821.194 | 0.837357 | 120.284ms | 905 | 1280 | 99137.3 | 1051 | 1.92236 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 842.983 | 0.563705 | 234.555ms | 1811 | 1280 | 170731 | 2048.8 | 0.648457 | 1(Win) | true |
| Jsonifier | 829.7 | 0.57596 | 222.628ms | 1811 | 640 | 91994 | 2081.6 | 0.724914 | 2(Loss) | true |
| simdjson (ondemand) | 283.764 | 0.369939 | 625.24ms | 1811 | 640 | 324460 | 6086.4 | 0.431881 | 3(Loss) | true |
| simdjson (reflection) | 264.086 | 0.389298 | 660.623ms | 1811 | 4890 | 3.16972e+06 | 6539.94 | 0.066681 | 4(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze STATISTICAL TIE | 938.267 | 0.46306 | 185.667ms | 1811 | 4890 | 355277 | 1840.74 | 2.67847 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 923.376 | 0.815148 | 187.31ms | 1811 | 4890 | 1.13674e+06 | 1870.42 | 0.920495 | 1(Tie) | true |
| simdjson (ondemand) | 299.18 | 1.27966 | 590.345ms | 1811 | 40 | 218285 | 5772.8 | 0.0739645 | 3(Loss) | true |
| simdjson (reflection) | 276.049 | 0.258827 | 636.47ms | 1811 | 4890 | 1.28231e+06 | 6256.5 | 1.04989 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 323.959 | 0.231897 | 597.349ms | 1997 | 4890 | 908813 | 5878.79 | 0.748154 | 1(Win) | true |
| simdjson (reflection) | 315.239 | 0.471105 | 612.731ms | 1997 | 1280 | 1.03686e+06 | 6041.4 | 0.109127 | 2(Loss) | true |
| Glaze | 200.579 | 1.37123 | 913.754ms | 1798 | 160 | 2.19863e+06 | 8548.8 | 0.093668 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1050.93 | 0.561338 | 193.736ms | 1997 | 2560 | 264911 | 1812.2 | 0.242211 | 1(Win) | true |
| simdjson (reflection) | 1020.24 | 0.541698 | 200.971ms | 1997 | 2560 | 261761 | 1866.7 | 0.770785 | 2(Loss) | true |
| Glaze | 654.019 | 0.573742 | 283.471ms | 1798 | 1280 | 289629 | 2621.8 | 0.129514 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1134.63 | 0.801452 | 113.156ms | 1313 | 1280 | 100136 | 1103.6 | 0.433057 | 1(Win) | true |
| Glaze | 805.553 | 0.607003 | 160.088ms | 1313 | 4890 | 435343 | 1554.43 | 2.79966 | 2(Loss) | true |
| simdjson (reflection) | 566.373 | 0.368399 | 237.02ms | 1313 | 4890 | 324393 | 2210.87 | 1.18381 | 3(Loss) | true |
| simdjson (ondemand) | 256.598 | 0.48309 | 513.999ms | 1313 | 2560 | 1.42272e+06 | 4879.9 | 3.06889 | 4(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1318.22 | 0.768184 | 101.978ms | 1313 | 2560 | 136310 | 949.9 | 0.0526648 | 1(Win) | true |
| Glaze | 951.645 | 0.815443 | 136.601ms | 1313 | 2560 | 294718 | 1315.8 | 0.136612 | 2(Loss) | true |
| simdjson (reflection) | 625.337 | 1.40613 | 181.771ms | 1313 | 320 | 253689 | 2002.4 | 0.846092 | 3(Loss) | true |
| simdjson (ondemand) | 269.308 | 1.44562 | 485.631ms | 1313 | 160 | 722864 | 4649.6 | 2.08895 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 838.135 | 1.34609 | 145.045ms | 1313 | 640 | 258839 | 1494 | 3.4626 | 1(Win) | true |
| simdjson (reflection) | 258.287 | 0.945654 | 518.613ms | 1313 | 80 | 168143 | 4848 | 0.590551 | 2(Loss) | true |
| Glaze | 163.896 | 0.242853 | 795.523ms | 1313 | 4890 | 1.6834e+06 | 7640.06 | 0.148265 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2128.1 | 3.32742 | 73.1482ms | 1313 | 640 | 245324 | 588.4 | 1.03022 | 1(Win) | true |
| simdjson (reflection) | 1944.37 | 2.13709 | 70.4461ms | 1313 | 1280 | 242452 | 644 | 2.09258 | 2(Loss) | true |
| Glaze | 881.723 | 0.781341 | 158.04ms | 1313 | 4890 | 602083 | 1420.15 | 1.13556 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 927.189 | 0.366357 | 466.094ms | 4215 | 2560 | 645814 | 4335.4 | 3.08057 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 619.336 | 0.609524 | 663.038ms | 4215 | 640 | 1.00162e+06 | 6490.4 | 0.31945 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 595.34 | 2.47243 | 682.289ms | 4215 | 40 | 1.11474e+06 | 6752 | 0.285171 | 2(Tie) | true |
| simdjson (ondemand) | 441.623 | 1.29332 | 854.015ms | 4215 | 1280 | 1.77385e+07 | 9102.2 | 0.212682 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1726.69 | 1.16575 | 344.222ms | 4215 | 320 | 235681 | 2328 | 0.344828 | 1(Win) | true |
| Glaze | 1040.95 | 0.67705 | 511.336ms | 4215 | 320 | 218739 | 3861.6 | 0.814536 | 2(Loss) | true |
| simdjson (reflection) | 795.789 | 0.366789 | 582.213ms | 4215 | 4890 | 1.67858e+06 | 5051.26 | 2.22951 | 3(Loss) | true |
| simdjson (ondemand) | 668.919 | 0.469567 | 732.338ms | 4215 | 4890 | 3.8936e+06 | 6009.3 | 2.72595 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 763.628 | 1.51167 | 566.088ms | 4215 | 640 | 4.05251e+06 | 5264 | 0.78113 | 1(Win) | true |
| Jsonifier | 731.34 | 0.614704 | 572.464ms | 4215 | 640 | 730581 | 5496.4 | 3.69358 | 2(Loss) | true |
| Glaze | 523.621 | 2.3274 | 841.73ms | 4215 | 160 | 5.10768e+06 | 7676.8 | 0.167015 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 5595.4 | 5.01068 | 92.4669ms | 4215 | 160 | 207322 | 718.4 | 2.04545 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5581.42 | 1.79103 | 80.6328ms | 4215 | 1280 | 212973 | 720.2 | 2.70964 | 1(Tie) | true |
| Glaze | 2483.53 | 0.456398 | 186.309ms | 4215 | 4890 | 266841 | 1618.56 | 0.970598 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 1098.16 | 0.546452 | 117.247ms | 1213 | 2560 | 84826.4 | 1053.4 | 5.84555 | -(Win) | false |
| Glaze | 791.466 | 2.00523 | 158.488ms | 1213 | 320 | 274876 | 1461.6 | 0.384615 | 2(Loss) | true |
| simdjson (reflection) | 647.817 | 0.677146 | 186.509ms | 1213 | 2560 | 374302 | 1785.7 | 2.04 | 3(Loss) | true |
| simdjson (ondemand) | 248.883 | 0.493638 | 469.272ms | 1213 | 1280 | 673845 | 4648 | 1.46697 | 4(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1586.84 | 1.26423 | 78.016ms | 1213 | 2560 | 217444 | 729 | 0.829876 | 1(Win) | true |
| Glaze | 803.696 | 0.599046 | 152.259ms | 1213 | 4890 | 363553 | 1439.36 | 0.863786 | 2(Loss) | true |
| simdjson (reflection) | 707.778 | 0.452409 | 155.911ms | 1213 | 4890 | 267361 | 1634.42 | 1.65576 | 3(Loss) | true |
| simdjson (ondemand) | 287.134 | 0.403572 | 427.341ms | 1213 | 1280 | 338379 | 4028.8 | 0.750225 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 788.875 | 1.37872 | 140.521ms | 1213 | 640 | 261600 | 1466.4 | 2.00334 | 1(Win) | true |
| simdjson (reflection) | 236.618 | 0.318321 | 501.886ms | 1213 | 4890 | 1.18431e+06 | 4888.92 | 0.0731849 | 2(Loss) | true |
| Glaze | 167.461 | 0.29937 | 749.705ms | 1213 | 2560 | 1.09484e+06 | 6907.9 | 0.137335 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 2749.07 | 4.66704 | 57.194ms | 1213 | 640 | 246839 | 420.8 | 0.567108 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2567.83 | 2.1933 | 58.5091ms | 1213 | 2560 | 249935 | 450.5 | 1.55546 | 1(Tie) | true |
| Glaze | 980.179 | 0.685618 | 146.856ms | 1213 | 2560 | 167616 | 1180.2 | 0.889041 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1174.24 | 0.485083 | 8751.56ms | 94653 | 160 | 2.22488e+07 | 76873.6 | 0.60304 | 1(Win) | true |
| Glaze | 1060.96 | 1.12984 | 8270.64ms | 94653 | 160 | 1.47852e+08 | 85081.6 | 1.46754 | 2(Loss) | true |
| Jsonifier (two-stage) | 944.82 | 0.410222 | 9564.89ms | 94653 | 640 | 9.83077e+07 | 95540 | 0.804857 | 3(Loss) | true |
| simdjson (reflection) | 834.053 | 1.47315 | 5560.77ms | 94653 | 30 | 7.62599e+07 | 108228 | 1.04549 | 4(Loss) | true |
| simdjson (ondemand) | 785.716 | 0.689761 | 5986.88ms | 94653 | 80 | 5.0237e+07 | 114886 | 0.189046 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1920.18 | 1.36659 | 7687.08ms | 94653 | 30 | 1.23817e+07 | 47010.1 | 2.13182 | 1(Win) | true |
| Glaze | 1651.23 | 0.487212 | 7641.57ms | 94653 | 160 | 1.13504e+07 | 54667.2 | 0.306373 | 2(Loss) | true |
| Jsonifier (two-stage) | 1568.42 | 0.113393 | 8042.52ms | 94653 | 4890 | 2.0827e+07 | 57553.7 | 0.955842 | 3(Loss) | true |
| simdjson (reflection) | 1037.21 | 0.17918 | 5541.24ms | 94653 | 2560 | 6.22522e+07 | 87029.6 | 0.365807 | 4(Loss) | true |
| simdjson (ondemand) | 1014 | 0.228567 | 5664.98ms | 94653 | 1280 | 5.29946e+07 | 89022 | 0.260379 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11160.7 | 0.436864 | 794.805ms | 94653 | 2560 | 3.19606e+06 | 8088 | 0.722291 | 1(Win) | true |
| simdjson (reflection) | 9368.58 | 0.532474 | 979.255ms | 94653 | 320 | 842302 | 9635.2 | 0.0497925 | 2(Loss) | true |
| Glaze | 4504.76 | 1.20814 | 2093.65ms | 94653 | 80 | 4.68869e+06 | 20038.4 | 1.4582 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10819.4 | 0.913983 | 777.757ms | 94653 | 320 | 1.86076e+06 | 8343.2 | 0.221026 | 1(Win) | true |
| simdjson (reflection) | 9735.14 | 0.173355 | 945.285ms | 94653 | 2560 | 661449 | 9272.4 | 0.0668204 | 2(Loss) | true |
| Glaze | 5695.37 | 0.359541 | 1570.96ms | 94653 | 1280 | 4.15654e+06 | 15849.4 | 0.142389 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1214.03 | 0.428059 | 5169.05ms | 124597 | 320 | 5.61717e+07 | 97876.8 | 0.151797 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1170.94 | 0.604761 | 5535.37ms | 124597 | 320 | 1.20521e+08 | 101478 | 0.435478 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1166.15 | 0.175333 | 5129.94ms | 124597 | 2560 | 8.17105e+07 | 101896 | 0.203661 | 2(Tie) | true |
| simdjson (reflection) | 1043.28 | 0.182025 | 5774.95ms | 124597 | 2560 | 1.10031e+08 | 113895 | 1.80312 | 4(Loss) | true |
| simdjson (ondemand) | 978.57 | 0.823177 | 6246.31ms | 124597 | 160 | 1.5986e+08 | 121427 | 0.107932 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1766.14 | 0.287538 | 9010.3ms | 124597 | 1280 | 4.79032e+07 | 67279.4 | 0.0526441 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1712.27 | 0.132521 | 9256.21ms | 124597 | 4890 | 4.13573e+07 | 69396.3 | 0.2171 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1703.38 | 0.251498 | 9216.66ms | 124597 | 640 | 1.96989e+07 | 69758.4 | 0.289835 | 2(Tie) | true |
| simdjson (reflection) | 1340.31 | 0.30427 | 5793.42ms | 124597 | 640 | 4.65698e+07 | 88654.8 | 0.399083 | 4(Loss) | true |
| simdjson (ondemand) | 1278.98 | 0.37755 | 5938.99ms | 124597 | 640 | 7.87439e+07 | 92906 | 0.351375 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12148.4 | 0.741126 | 1039.45ms | 136037 | 320 | 2.00452e+06 | 10679.2 | 2.02537 | 1(Win) | true |
| Glaze | 4250.81 | 0.426512 | 3157.32ms | 136076 | 320 | 5.42541e+06 | 30528.8 | 1.77854 | 2(Loss) | true |
| simdjson (reflection) | 354.754 | 0.233865 | 9484.06ms | 136037 | 640 | 4.68134e+08 | 365704 | 0.0254916 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12965.8 | 0.285531 | 1026.3ms | 136037 | 2560 | 2.08958e+06 | 10005.9 | 0.403129 | 1(Win) | true |
| Glaze | 4834.56 | 0.289635 | 2711.6ms | 136076 | 1280 | 7.73682e+06 | 26842.6 | 1.25462 | 2(Loss) | true |
| simdjson (reflection) | 316.444 | 0.845796 | 9757.85ms | 136037 | 160 | 1.92385e+09 | 409978 | 1.94309 | 3(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 555.878 | 1.17635 | 6015.3ms | 2251027 | 40 | 8.25537e+10 | 3.8619e+06 | 3.84265 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 538.462 | 1.28157 | 5683.16ms | 2251027 | 40 | 1.04423e+11 | 3.98681e+06 | 0.598013 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 532.89 | 1.04187 | 5982.24ms | 2251027 | 40 | 7.04653e+10 | 4.0285e+06 | 0.841988 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 529.16 | 0.308198 | 6197.12ms | 2251027 | 30 | 4.68993e+09 | 4.05689e+06 | 0.124997 | 3(Tie) | true |
| Jsonifier (two-stage) | 474.088 | 0.828957 | 6230.77ms | 2251027 | 30 | 4.22697e+10 | 4.52816e+06 | 0.496538 | 5(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 718.087 | 0.852451 | 5690.14ms | 2251027 | 40 | 2.59781e+10 | 2.98954e+06 | 5.48261 | -(Win) | false |
| simdjson (reflection) STATISTICAL TIE | 667.513 | 0.842661 | 5792.72ms | 2251027 | 80 | 5.8754e+10 | 3.21604e+06 | 1.68677 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 660.498 | 1.04323 | 5906.18ms | 2251027 | 40 | 4.59871e+10 | 3.2502e+06 | 0.492401 | 2(Tie) | true |
| Jsonifier (two-stage) | 566.67 | 1.17347 | 6312.26ms | 2251027 | 40 | 7.90511e+10 | 3.78835e+06 | 1.48485 | 4(Loss) | true |
| simdjson (ondemand) | 551.258 | 0.625352 | 6619.55ms | 2251027 | 40 | 2.37225e+10 | 3.89427e+06 | 1.80841 | 5(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) DID NOT CONVERGE | 1801.05 | 0.451319 | 6557.17ms | 2090326 | 40 | 9.98166e+08 | 1.10685e+06 | 5.16016 | -(Win) | false |
| Jsonifier | 1601.49 | 0.842215 | 7884.71ms | 2090326 | 30 | 3.29722e+09 | 1.24477e+06 | 0.228805 | 2(Loss) | true |
| Glaze | 1441.28 | 1.23166 | 8127.87ms | 2090234 | 30 | 8.70545e+09 | 1.38307e+06 | 0.819223 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 2149.73 | 0.168549 | 6723.43ms | 2090326 | 40 | 9.77177e+07 | 927322 | 1.16011 | 1(Win) | true |
| Glaze | 1812.87 | 0.32123 | 7427.19ms | 2090234 | 320 | 3.99245e+09 | 1.09958e+06 | 0.562918 | 2(Loss) | true |
| Jsonifier | 1640.14 | 0.11905 | 7842.13ms | 2090326 | 30 | 6.28124e+07 | 1.21544e+06 | 3.11469 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1257.73 | 1.02972 | 6615.77ms | 5373214 | 80 | 1.40806e+11 | 4.07424e+06 | 1.42297 | 1(Win) | true |
| simdjson (reflection) DID NOT CONVERGE | 1135.18 | 0.751003 | 6211.3ms | 5373214 | 30 | 3.44778e+10 | 4.51407e+06 | 7.90338 | -(Loss) | false |
| simdjson (ondemand) | 1070.07 | 1.15353 | 7004.13ms | 5373214 | 30 | 9.15414e+10 | 4.78873e+06 | 0.550255 | 3(Loss) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1026.07 | 0.884169 | 7616.4ms | 5373214 | 30 | 5.84931e+10 | 4.99409e+06 | 1.97049 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1014.05 | 1.39062 | 7273.04ms | 5373214 | 30 | 1.48146e+11 | 5.05331e+06 | 0.135276 | 4(Tie) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1525.21 | 0.743733 | 6261.87ms | 5373214 | 30 | 1.87312e+10 | 3.35974e+06 | 3.28263 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1281.74 | 1.19329 | 7083.36ms | 5373214 | 40 | 9.10365e+10 | 3.99791e+06 | 2.00941 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1272.91 | 0.845496 | 7035.01ms | 5373214 | 80 | 9.26807e+10 | 4.02567e+06 | 2.03084 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1191.18 | 1.56704 | 6671.28ms | 5373214 | 30 | 1.36332e+11 | 4.30188e+06 | 0.402905 | 4(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1180.9 | 0.808532 | 6847.92ms | 5373214 | 30 | 3.69284e+10 | 4.33933e+06 | 0.640239 | 4(Tie) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4889.18 | 0.641837 | 8314.22ms | 6661989 | 40 | 2.78257e+09 | 1.29948e+06 | 2.71158 | 1(Win) | true |
| Glaze | 3360.59 | 0.795941 | 5969.49ms | 6661897 | 40 | 9.05709e+09 | 1.89053e+06 | 1.30207 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 320.157 | 0.688233 | 6209.22ms | 6661989 | 30 | 5.59595e+11 | 1.98445e+07 | 5.74404 | -(Loss) | false |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4862.18 | 0.449633 | 8284.81ms | 6661989 | 160 | 5.52308e+09 | 1.30669e+06 | 0.927063 | 1(Win) | true |
| Glaze | 3780.29 | 0.56453 | 5272.29ms | 6661897 | 30 | 2.70047e+09 | 1.68063e+06 | 0.0177743 | 2(Loss) | true |
| simdjson (reflection) | 306.163 | 0.845171 | 6187.44ms | 6661989 | 30 | 9.22811e+11 | 2.07516e+07 | 4.19733 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1811.59 | 0.389348 | 6616.1ms | 500299 | 320 | 3.36485e+08 | 263372 | 0.300116 | 1(Win) | true |
| Jsonifier (two-stage) | 1307.9 | 0.667495 | 9405.52ms | 500299 | 40 | 2.37173e+08 | 364800 | 0.201575 | 2(Loss) | true |
| Glaze | 1276.92 | 0.367351 | 10135ms | 500299 | 40 | 7.53627e+07 | 373651 | 1.1686 | 3(Loss) | true |
| simdjson (ondemand) | 1050.29 | 0.446531 | 5782.36ms | 500299 | 320 | 1.31673e+09 | 454278 | 0.210353 | 4(Loss) | true |
| simdjson (reflection) | 1021.93 | 0.397446 | 5752.33ms | 500299 | 160 | 5.50926e+08 | 466883 | 1.04247 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2388.08 | 0.395585 | 6406.74ms | 500299 | 640 | 3.99782e+08 | 199794 | 0.290654 | 1(Win) | true |
| Jsonifier (two-stage) | 1512.91 | 0.237372 | 9191.38ms | 500299 | 1280 | 7.17298e+08 | 315367 | 0.305911 | 2(Loss) | true |
| Glaze | 1470.51 | 0.438878 | 9229.53ms | 500299 | 40 | 8.11097e+07 | 324461 | 0.638278 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1164.12 | 0.463499 | 5766.99ms | 500299 | 160 | 5.77405e+08 | 409856 | 0.166579 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1147.03 | 1.05345 | 5880.63ms | 500299 | 40 | 7.68064e+08 | 415962 | 0.419225 | 4(Tie) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 8697.34 | 0.221581 | 5639.74ms | 500299 | 1280 | 1.8913e+07 | 54858.4 | 0.268316 | 1(Win) | true |
| Jsonifier | 8386.69 | 0.248327 | 5957.87ms | 500299 | 1280 | 2.55468e+07 | 56890.4 | 0.735903 | 2(Loss) | true |
| Glaze | 1892.99 | 0.383412 | 6276.67ms | 500299 | 320 | 2.98842e+08 | 252046 | 1.40329 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 8505.05 | 0.211784 | 5645.12ms | 500299 | 2560 | 3.61354e+07 | 56098.7 | 0.0365561 | 1(Win) | true |
| Jsonifier | 8460.41 | 0.133519 | 5857.93ms | 500299 | 4890 | 2.7725e+07 | 56394.7 | 0.640314 | 2(Loss) | true |
| Glaze | 2158.16 | 0.43071 | 5699.68ms | 500299 | 320 | 2.90144e+08 | 221078 | 0.00217122 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2769.5 | 0.632356 | 5116.02ms | 1151920 | 160 | 1.00667e+09 | 396662 | 0.934785 | 1(Win) | true |
| Jsonifier (two-stage) | 2250.8 | 0.468696 | 5849.82ms | 1151920 | 160 | 8.37286e+08 | 488074 | 1.15263 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1820.7 | 0.302202 | 7627.41ms | 1151920 | 640 | 2.12787e+09 | 603372 | 2.11566 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1808.85 | 0.561822 | 7209.43ms | 1151920 | 80 | 9.31375e+08 | 607322 | 0.157264 | 3(Tie) | true |
| simdjson (ondemand) | 1760.85 | 0.901538 | 7453.31ms | 1151920 | 40 | 1.2654e+09 | 623878 | 0.853542 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3192.73 | 0.888655 | 10017.8ms | 1151920 | 30 | 2.80485e+08 | 344081 | 0.0198364 | 1(Win) | true |
| Jsonifier (two-stage) | 2539.13 | 0.253634 | 6001.61ms | 1151920 | 640 | 7.70675e+08 | 432651 | 0.0656849 | 2(Loss) | true |
| simdjson (reflection) | 2247.54 | 0.236213 | 7190.14ms | 1151920 | 160 | 2.13284e+08 | 488781 | 0.542391 | 3(Loss) | true |
| simdjson (ondemand) | 2050.94 | 0.282337 | 7360.9ms | 1151920 | 640 | 1.4637e+09 | 535635 | 0.345086 | 4(Loss) | true |
| Glaze | 1931.06 | 0.341421 | 7556.36ms | 1151920 | 640 | 2.41444e+09 | 568889 | 0.959815 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16240.7 | 0.858721 | 7740ms | 1439562 | 640 | 3.37236e+08 | 84532.8 | 0.239057 | 1(Win) | true |
| Glaze | 3421.14 | 0.792813 | 5305.51ms | 1439584 | 30 | 3.03665e+08 | 401297 | 0.719625 | 2(Loss) | true |
| simdjson (reflection) | 314.684 | 0.9877 | 6819.53ms | 1439562 | 30 | 5.57035e+10 | 4.3627e+06 | 2.63259 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17876 | 1.17978 | 7578.6ms | 1439562 | 40 | 3.28386e+07 | 76800 | 0.552486 | 1(Win) | true |
| Glaze | 3821.7 | 1.15657 | 9004.59ms | 1439584 | 30 | 5.17879e+08 | 359236 | 0.432819 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 284.07 | 1.54986 | 6751.51ms | 1439562 | 40 | 2.24418e+11 | 4.83288e+06 | 7.76936 | -(Loss) | false |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1696.55 | 0.524531 | 3320.89ms | 56369 | 80 | 2.20993e+06 | 31686.4 | 0.74178 | 1(Win) | true |
| Glaze | 1379.36 | 0.675534 | 3948.8ms | 56369 | 320 | 2.21803e+07 | 38972.8 | 1.4325 | 2(Loss) | true |
| Jsonifier (two-stage) | 1148.17 | 0.262228 | 4896.4ms | 56369 | 2560 | 3.8589e+07 | 46820.2 | 0.388086 | 3(Loss) | true |
| simdjson (reflection) | 1061.23 | 0.560073 | 5261.54ms | 56369 | 160 | 1.28786e+07 | 50656 | 1.79901 | 4(Loss) | true |
| simdjson (ondemand) | 852.831 | 0.898836 | 5945.96ms | 56369 | 320 | 1.02723e+08 | 63034.4 | 0.276166 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2308.35 | 0.277662 | 2900.01ms | 56369 | 640 | 2.67605e+06 | 23288.4 | 0.19029 | 1(Win) | true |
| Glaze | 1855.42 | 0.166976 | 3471ms | 56369 | 4890 | 1.14448e+07 | 28973.3 | 0.0317091 | 2(Loss) | true |
| Jsonifier (two-stage) | 1456.61 | 0.256655 | 4346.5ms | 56369 | 4890 | 4.38735e+07 | 36905.9 | 1.2892 | 3(Loss) | true |
| simdjson (reflection) | 1189.61 | 0.359043 | 5152.1ms | 56369 | 640 | 1.68478e+07 | 45189.2 | 0.256922 | 4(Loss) | true |
| simdjson (ondemand) | 964.194 | 0.543902 | 5723.24ms | 56369 | 640 | 5.88536e+07 | 55754 | 0.0567097 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10751.2 | 0.267534 | 498.604ms | 56369 | 4890 | 875058 | 5000.17 | 2.31358 | 1(Win) | true |
| simdjson (reflection) | 9631.4 | 0.377387 | 594.179ms | 56369 | 2560 | 1.13584e+06 | 5581.5 | 0.059089 | 2(Loss) | true |
| Glaze | 2519.01 | 0.271839 | 2174.85ms | 56369 | 4890 | 1.64571e+07 | 21340.8 | 1.90092 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10894.8 | 0.375813 | 519.233ms | 56369 | 4890 | 1.68149e+06 | 4934.26 | 0.549305 | 1(Win) | true |
| simdjson (reflection) | 10412.8 | 1.48634 | 562.011ms | 56369 | 30 | 176646 | 5162.67 | 1.30506 | 2(Loss) | true |
| Glaze | 2908.51 | 0.362544 | 1881.66ms | 56369 | 2560 | 1.14948e+07 | 18482.9 | 0.508683 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1868.28 | 0.365589 | 4507.24ms | 83958 | 640 | 1.57111e+07 | 42856.8 | 0.0485102 | 1(Win) | true |
| Jsonifier (two-stage) | 1763.76 | 0.152428 | 4658.04ms | 83958 | 4890 | 2.34143e+07 | 45396.5 | 1.45945 | 2(Loss) | true |
| Glaze | 1511.49 | 0.274912 | 5087ms | 83958 | 2560 | 5.42927e+07 | 52973.3 | 0.734374 | 3(Loss) | true |
| simdjson (reflection) | 1464.76 | 0.422384 | 5489.15ms | 83958 | 320 | 1.7059e+07 | 54663.2 | 0.377617 | 4(Loss) | true |
| simdjson (ondemand) | 1235.32 | 0.142713 | 6371.8ms | 83958 | 4890 | 4.18407e+07 | 64815.8 | 0.341277 | 5(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2532.15 | 0.464321 | 3907.55ms | 83958 | 160 | 3.44907e+06 | 31620.8 | 0.370747 | 1(Win) | true |
| Jsonifier (two-stage) | 2004.24 | 0.183607 | 4489.45ms | 83958 | 4890 | 2.63094e+07 | 39949.6 | 0.528087 | 2(Loss) | true |
| Glaze | 1791.85 | 0.854802 | 4727.1ms | 83958 | 80 | 1.16719e+07 | 44684.8 | 0.301681 | 3(Loss) | true |
| simdjson (reflection) | 1621.16 | 0.507157 | 5515.31ms | 83958 | 320 | 2.00773e+07 | 49389.6 | 0.163865 | 4(Loss) | true |
| simdjson (ondemand) | 1549.38 | 1.37999 | 5821.68ms | 83958 | 30 | 1.52574e+07 | 51677.9 | 1.73617 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13862.1 | 0.272332 | 691.014ms | 94370 | 1280 | 400146 | 6492.4 | 0.459953 | 1(Win) | true |
| Glaze | 2186.41 | 0.206197 | 4134.54ms | 94370 | 2560 | 1.84421e+07 | 41162.6 | 1.27197 | 2(Loss) | true |
| simdjson (reflection) | 329.382 | 0.361066 | 6920.74ms | 94370 | 640 | 6.22906e+08 | 273234 | 0.723706 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14606.3 | 0.52889 | 696.331ms | 94370 | 160 | 169917 | 6161.6 | 0.644995 | 1(Win) | true |
| Glaze | 2662.8 | 0.236674 | 3568.63ms | 94370 | 640 | 4.09519e+06 | 33798.4 | 0.31342 | 2(Loss) | true |
| simdjson (reflection) | 282.491 | 0.340101 | 7709.62ms | 94370 | 640 | 7.51368e+08 | 318588 | 1.73213 | 3(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1577.95 | 0.254671 | 3485.74ms | 53331 | 160 | 1.07809e+06 | 32232 | 0.0645738 | 1(Win) | true |
| Glaze | 1467.04 | 0.559549 | 3649.14ms | 53331 | 40 | 1.50527e+06 | 34668.8 | 0.488499 | 2(Loss) | true |
| Jsonifier (two-stage) | 1230.8 | 0.917554 | 4070.25ms | 53331 | 160 | 2.30023e+07 | 41323.2 | 1.82088 | 3(Loss) | true |
| simdjson (reflection) | 1203.49 | 0.31215 | 4473.06ms | 53331 | 320 | 5.56869e+06 | 42260.8 | 0.982193 | 4(Loss) | true |
| simdjson (ondemand) | 1054.7 | 0.448648 | 4673.8ms | 53331 | 1280 | 5.99138e+07 | 48222.8 | 0.600816 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2039.41 | 0.349367 | 3176.21ms | 53331 | 2560 | 1.94337e+07 | 24938.8 | 1.89994 | 1(Win) | true |
| Glaze | 1962.53 | 0.204719 | 3496.83ms | 53331 | 30 | 84443.5 | 25915.7 | 0.719189 | 2(Loss) | true |
| Jsonifier (two-stage) | 1869.87 | 0.333182 | 3613.98ms | 53331 | 40 | 328520 | 27200 | 1.19343 | 3(Loss) | true |
| simdjson (ondemand) | 1421.73 | 0.334513 | 4355.34ms | 53331 | 320 | 4.58248e+06 | 35773.6 | 0.398699 | 4(Loss) | true |
| simdjson (reflection) | 1261.17 | 0.739801 | 4989.98ms | 53331 | 640 | 5.6967e+07 | 40328 | 2.46351 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15153.3 | 0.671074 | 387.24ms | 58581 | 640 | 391759 | 3686.8 | 0.075889 | 1(Win) | true |
| simdjson (reflection) | 11227.3 | 0.619664 | 510.173ms | 58581 | 80 | 76061.2 | 4976 | 0.448143 | 2(Loss) | true |
| Glaze | 3685.29 | 0.141969 | 1639ms | 58581 | 2560 | 1.18576e+06 | 15159.5 | 0.120571 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15074.8 | 0.786205 | 368.243ms | 58581 | 640 | 543328 | 3706 | 1.12421 | 1(Win) | true |
| simdjson (reflection) | 12253.7 | 0.21049 | 478.6ms | 58581 | 4890 | 450352 | 4559.21 | 0.445275 | 2(Loss) | true |
| Glaze | 4345.48 | 0.408147 | 1297.09ms | 58581 | 640 | 1.76218e+06 | 12856.4 | 0.356523 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1631.81 | 0.47972 | 4254.52ms | 65103 | 80 | 2.6652e+06 | 38048 | 0.45211 | 1(Win) | true |
| Jsonifier (two-stage) | 1567.13 | 0.227551 | 4066.78ms | 65103 | 640 | 5.20154e+06 | 39618.4 | 0.19828 | 2(Loss) | true |
| simdjson (reflection) | 1354.26 | 0.488358 | 4734.58ms | 65103 | 320 | 1.60406e+07 | 45845.6 | 0.232623 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1307.43 | 0.67575 | 4833.99ms | 65103 | 160 | 1.64763e+07 | 47488 | 1.23474 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1299.81 | 1.81709 | 4210.22ms | 65103 | 320 | 2.41071e+08 | 47766.4 | 1.26339 | 4(Tie) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2208.69 | 0.263379 | 3574.47ms | 65103 | 320 | 1.75406e+06 | 28110.4 | 0.308307 | 1(Win) | true |
| Glaze | 2101.98 | 0.171679 | 3710.14ms | 65103 | 4890 | 1.25745e+07 | 29537.5 | 0.4245 | 2(Loss) | true |
| Jsonifier (two-stage) | 2019.8 | 0.881313 | 3898.97ms | 65103 | 80 | 5.87132e+06 | 30739.2 | 0.25047 | 3(Loss) | true |
| simdjson (ondemand) | 1632.42 | 0.186963 | 4562.12ms | 65103 | 2560 | 1.29447e+07 | 38033.8 | 0.0915814 | 4(Loss) | true |
| simdjson (reflection) | 1558.91 | 0.809764 | 4806.5ms | 65103 | 160 | 1.66417e+07 | 39827.2 | 0.296403 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15517.9 | 0.431719 | 489.087ms | 78778 | 1280 | 559184 | 4841.4 | 1.2591 | 1(Win) | true |
| Glaze | 3124.84 | 0.554032 | 2466.55ms | 78778 | 320 | 5.67774e+06 | 24042.4 | 1.14768 | 2(Loss) | true |
| simdjson (reflection) | 406.094 | 0.774843 | 5047.46ms | 78778 | 30 | 6.1646e+07 | 185003 | 0.285162 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15852.6 | 1.26173 | 497.252ms | 78778 | 160 | 572090 | 4739.2 | 1.64722 | 1(Win) | true |
| Glaze | 3854.56 | 0.235916 | 1935.99ms | 78778 | 2560 | 5.41269e+06 | 19490.8 | 0.550039 | 2(Loss) | true |
| simdjson (reflection) | 400.942 | 0.236365 | 9554.84ms | 78778 | 640 | 1.25543e+08 | 187380 | 0.683474 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1636.66 | 0.195606 | 689.207ms | 11812 | 2560 | 464020 | 6882.8 | 0.195068 | 1(Win) | true |
| Jsonifier (two-stage) | 1292.78 | 0.614944 | 930.452ms | 11812 | 80 | 229697 | 8713.6 | 0.110294 | 2(Loss) | true |
| simdjson (reflection) | 1102.04 | 0.353729 | 1060.13ms | 11812 | 1280 | 1.67342e+06 | 10221.8 | 0.422788 | 3(Loss) | true |
| Glaze | 966.305 | 0.8478 | 1143.8ms | 11812 | 160 | 1.56288e+06 | 11657.6 | 0.942089 | 4(Loss) | true |
| simdjson (ondemand) | 705.255 | 0.170201 | 1585.86ms | 11812 | 4890 | 3.61399e+06 | 15972.7 | 0.290539 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1880.1 | 0.507777 | 690.554ms | 11812 | 1280 | 1.18479e+06 | 5991.6 | 0.484985 | 1(Win) | true |
| Jsonifier (two-stage) | 1461.59 | 0.524949 | 866.495ms | 11812 | 640 | 1.04763e+06 | 7707.2 | 0.869019 | 2(Loss) | true |
| simdjson (reflection) | 1246.31 | 0.165769 | 989.38ms | 11812 | 4890 | 1.09777e+06 | 9038.53 | 0.376651 | 3(Loss) | true |
| Glaze | 1109.77 | 0.224176 | 1085.81ms | 11812 | 1280 | 662785 | 10150.6 | 0.516914 | 4(Loss) | true |
| simdjson (ondemand) | 760.863 | 0.181997 | 1586.94ms | 11812 | 2560 | 1.85867e+06 | 14805.3 | 0.45119 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | 8815.78 | 0.994858 | 137.491ms | 11812 | 1280 | 206851 | 1277.8 | 5.46385 | -(Tie) | false |
| simdjson (reflection) STATISTICAL TIE | 8689.29 | 1.03906 | 144.844ms | 11812 | 1280 | 232258 | 1296.4 | 0.674226 | 1(Tie) | true |
| Glaze | 1718.45 | 0.329773 | 653.408ms | 11812 | 1280 | 598153 | 6555.2 | 0.0365988 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9565.9 | 1.31904 | 122.332ms | 11812 | 640 | 154415 | 1177.6 | 3.22156 | 1(Win) | true |
| simdjson (reflection) | 8574.77 | 0.526547 | 136.302ms | 11812 | 4890 | 233983 | 1313.71 | 0.00871798 | 2(Loss) | true |
| Glaze | 1860.12 | 0.193115 | 612.545ms | 11812 | 4890 | 668811 | 6055.94 | 0.344841 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2567.43 | 0.665244 | 1065.89ms | 25388 | 160 | 629712 | 9430.4 | 2.64716 | 1(Win) | true |
| Jsonifier (two-stage) | 2114.21 | 0.757719 | 1256.44ms | 25388 | 320 | 2.40951e+06 | 11452 | 2.52622 | 2(Loss) | true |
| simdjson (reflection) | 1695.8 | 0.800296 | 1309.03ms | 25388 | 320 | 4.17794e+06 | 14277.6 | 0.117529 | 3(Loss) | true |
| Glaze | 1610.73 | 0.296577 | 1558.21ms | 25388 | 640 | 1.27193e+06 | 15031.6 | 0.457121 | 4(Loss) | true |
| simdjson (ondemand) | 1339.63 | 0.567407 | 1944.61ms | 25388 | 160 | 1.68267e+06 | 18073.6 | 0.493305 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2474.24 | 0.691439 | 1151.52ms | 25388 | 40 | 183123 | 9785.6 | 0.065445 | 1(Win) | true |
| Jsonifier | 2384.48 | 0.511512 | 1106.64ms | 25388 | 4890 | 1.31914e+07 | 10153.9 | 0.811432 | 2(Loss) | true |
| simdjson (reflection) | 1854.71 | 0.384657 | 1349.55ms | 25388 | 2560 | 6.45497e+06 | 13054.3 | 1.99947 | 3(Loss) | true |
| Glaze | 1776.52 | 0.486806 | 1539.09ms | 25388 | 80 | 352142 | 13628.8 | 0.306171 | 4(Loss) | true |
| simdjson (ondemand) | 1258.68 | 0.586753 | 1916.14ms | 25388 | 640 | 8.15306e+06 | 19236 | 1.00395 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14525.1 | 1.33754 | 193.081ms | 31235 | 1280 | 963100 | 2050.8 | 2.10044 | 1(Win) | true |
| Glaze | 2542.51 | 0.567589 | 1193.06ms | 31235 | 640 | 2.83013e+06 | 11716 | 2.74919 | 2(Loss) | true |
| simdjson (reflection) | 290.481 | 0.75851 | 5336.96ms | 31235 | 160 | 9.68033e+07 | 102547 | 0.451382 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18717.6 | 0.570643 | 165.353ms | 31235 | 4890 | 403292 | 1591.44 | 0.622186 | 1(Win) | true |
| Glaze | 2789.75 | 0.241612 | 1091.84ms | 31235 | 4890 | 3.2546e+06 | 10677.7 | 1.09123 | 2(Loss) | true |
| simdjson (reflection) | 272.568 | 1.38193 | 5541.34ms | 31235 | 80 | 1.82471e+08 | 109286 | 0.600919 | 3(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2333.83 | 0.612955 | 4823.32ms | 108313 | 320 | 2.35521e+07 | 44260 | 0.0632225 | 1(Win) | true |
| Jsonifier (two-stage) | 1388.85 | 0.377734 | 7450.01ms | 108313 | 2560 | 2.02051e+08 | 74374.7 | 2.35466 | 2(Loss) | true |
| Glaze | 1339.76 | 0.367436 | 7709.27ms | 108313 | 1280 | 1.02726e+08 | 77099.8 | 0.880635 | 3(Loss) | true |
| simdjson (reflection) | 1145.55 | 0.172622 | 9182.72ms | 108313 | 4890 | 1.18477e+08 | 90170.7 | 0.949862 | 4(Loss) | true |
| simdjson (ondemand) | 1047.28 | 0.217002 | 5171.09ms | 108313 | 2560 | 1.17275e+08 | 98632.3 | 1.36573 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2462.54 | 0.336781 | 4612.5ms | 108313 | 2560 | 5.10894e+07 | 41946.7 | 1.52751 | 1(Win) | true |
| Jsonifier (two-stage) | 1617.33 | 0.339106 | 6891.59ms | 108313 | 1280 | 6.00409e+07 | 63868 | 4.42841 | 2(Loss) | true |
| Glaze | 1493.66 | 0.619847 | 7361.38ms | 108313 | 320 | 5.88001e+07 | 69156 | 1.33426 | 3(Loss) | true |
| simdjson (reflection) | 1134.68 | 0.718278 | 9350.37ms | 108313 | 320 | 1.36819e+08 | 91034.4 | 0.111482 | 4(Loss) | true |
| simdjson (ondemand) | 1093.52 | 0.30996 | 5027.97ms | 108313 | 1280 | 1.09731e+08 | 94461.4 | 0.840144 | 5(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10223.6 | 0.367501 | 991.523ms | 108313 | 1280 | 1.76474e+06 | 10103.6 | 1.17765 | 1(Win) | true |
| simdjson (reflection) | 7617.95 | 2.71336 | 1265.11ms | 108313 | 30 | 4.0609e+06 | 13559.5 | 1.21019 | 2(Loss) | true |
| Glaze | 1492.78 | 1.017 | 6331.68ms | 108313 | 30 | 1.4857e+07 | 69196.8 | 1.05932 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10777 | 0.852717 | 944.531ms | 108313 | 320 | 2.1376e+06 | 9584.8 | 3.26668 | 1(Win) | true |
| simdjson (reflection) | 9715.02 | 0.861819 | 1211.6ms | 108313 | 30 | 251899 | 10632.5 | 0.32 | 2(Loss) | true |
| Glaze | 2050.99 | 1.4053 | 5631.56ms | 108313 | 30 | 1.50278e+07 | 50363.7 | 3.83533 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2589.59 | 0.214121 | 7075.74ms | 183677 | 4890 | 1.02583e+08 | 67643.2 | 0.991367 | 1(Win) | true |
| Jsonifier (two-stage) | 2131.83 | 0.558892 | 8263.58ms | 183677 | 320 | 6.74856e+07 | 82168 | 2.70589 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 1902.64 | 0.525051 | 5109.18ms | 183677 | 320 | 7.47736e+07 | 92065.6 | 5.96647 | -(Loss) | false |
| simdjson (reflection) | 1766.72 | 1.81169 | 5236.41ms | 183677 | 40 | 1.29063e+08 | 99148.8 | 0.394342 | 4(Loss) | true |
| simdjson (ondemand) | 1668.55 | 0.322273 | 5744.59ms | 183677 | 1280 | 1.46518e+08 | 104982 | 1.44854 | 5(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 2698.3 | 0.214582 | 7018.51ms | 183677 | 4890 | 9.4891e+07 | 64918 | 7.20381 | -(Win) | false |
| Jsonifier (two-stage) | 2310.62 | 0.204464 | 8039.64ms | 183677 | 4890 | 1.17489e+08 | 75809.9 | 2.33871 | 2(Loss) | true |
| Glaze | 1888.35 | 0.252206 | 9512.49ms | 183677 | 2560 | 1.40119e+08 | 92762.4 | 0.608014 | 3(Loss) | true |
| simdjson (reflection) | 1760.15 | 0.394796 | 5192.48ms | 183677 | 1280 | 1.97591e+08 | 99519 | 2.48895 | 4(Loss) | true |
| simdjson (ondemand) | 1689.07 | 0.418282 | 5360.03ms | 183677 | 640 | 1.2043e+08 | 103707 | 1.56898 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16639.4 | 0.292751 | 1199.5ms | 213963 | 2560 | 3.29941e+06 | 12263.1 | 0.566672 | 1(Win) | true |
| Glaze | 2402.73 | 0.474469 | 5240.17ms | 213963 | 80 | 1.2989e+07 | 84924.8 | 1.18773 | 2(Loss) | true |
| simdjson (reflection) | 301.065 | 0.559605 | 8419.3ms | 213963 | 320 | 4.60331e+09 | 677763 | 0.280372 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17318.3 | 1.1335 | 1184.2ms | 213963 | 160 | 2.85387e+06 | 11782.4 | 0.381679 | 1(Win) | true |
| Glaze | 2349.18 | 0.367709 | 9058.58ms | 213963 | 1280 | 1.30576e+08 | 86860.6 | 0.556379 | 2(Loss) | true |
| simdjson (reflection) | 315.593 | 0.573865 | 8225ms | 213963 | 320 | 4.40546e+09 | 646563 | 1.35694 | 3(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 507.375 | 1.56184 | 10239ms | 1834197 | 30 | 8.69817e+10 | 3.4476e+06 | 0.135574 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 501.969 | 1.46447 | 5166.46ms | 1834197 | 30 | 7.81309e+10 | 3.48473e+06 | 1.86103 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 492.226 | 2.09881 | 5046.45ms | 1834197 | 30 | 1.66889e+11 | 3.55371e+06 | 0.307134 | 1(Tie) | true |
| Glaze | 472.929 | 1.53911 | 5422.93ms | 1834197 | 30 | 9.72211e+10 | 3.69871e+06 | 2.9795 | 4(Loss) | true |
| simdjson (ondemand) | 436.755 | 0.937832 | 5871.77ms | 1834197 | 80 | 1.12864e+11 | 4.00505e+06 | 0.505984 | 5(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 684.664 | 0.401246 | 9666.94ms | 1834197 | 80 | 8.40715e+09 | 2.55487e+06 | 3.1409 | 1(Win) | true |
| simdjson (reflection) | 618.047 | 1.26034 | 10104.2ms | 1834197 | 80 | 1.01792e+11 | 2.83025e+06 | 0.963212 | 2(Loss) | true |
| Jsonifier (two-stage) | 597.671 | 0.701829 | 5331.66ms | 1834197 | 80 | 3.37537e+10 | 2.92674e+06 | 0.70438 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 527.317 | 1.81623 | 5388.85ms | 1834197 | 40 | 1.45195e+11 | 3.31722e+06 | 3.38668 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 515.346 | 1.01661 | 6327.58ms | 1834197 | 30 | 3.57214e+10 | 3.39428e+06 | 0.0113119 | 4(Tie) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1820.67 | 0.125806 | 6708.18ms | 1922245 | 40 | 6.41822e+07 | 1.00688e+06 | 0.92385 | 1(Win) | true |
| simdjson (reflection) | 1287.18 | 1.00179 | 9698.85ms | 1922245 | 30 | 6.1068e+09 | 1.4242e+06 | 1.19078 | 2(Loss) | true |
| Glaze | 925.058 | 0.53356 | 6254.18ms | 1833577 | 160 | 1.6276e+10 | 1.8903e+06 | 1.55914 | 3(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1711.01 | 1.67906 | 6941.74ms | 1922245 | 30 | 9.70876e+09 | 1.07141e+06 | 2.51939 | 1(Win) | true |
| simdjson (reflection) | 1215.94 | 0.960528 | 9691.56ms | 1922245 | 80 | 1.67767e+10 | 1.50764e+06 | 0.25706 | 2(Loss) | true |
| Glaze | 875.991 | 1.23892 | 6399.19ms | 1833577 | 80 | 4.89303e+10 | 1.99618e+06 | 1.97894 | 3(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1912.62 | 0.718146 | 5592.83ms | 7351818 | 80 | 5.54434e+10 | 3.66579e+06 | 0.772181 | 1(Win) | true |
| simdjson (reflection) | 1871.88 | 0.718755 | 5657.92ms | 7351818 | 80 | 5.79806e+10 | 3.74555e+06 | 0.416858 | 2(Loss) | true |
| Jsonifier (two-stage) | 1799.81 | 0.500016 | 5674.95ms | 7351818 | 30 | 1.13821e+10 | 3.89553e+06 | 3.48276 | 3(Loss) | true |
| simdjson (ondemand) | 1640.31 | 0.410908 | 6459.66ms | 7351818 | 80 | 2.46784e+10 | 4.27434e+06 | 0.176222 | 4(Loss) | true |
| Glaze | 1383.69 | 1.62512 | 7528.29ms | 7351818 | 30 | 2.03426e+11 | 5.06708e+06 | 0.626673 | 5(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2106.35 | 0.876974 | 5893.79ms | 7351818 | 30 | 2.55636e+10 | 3.32861e+06 | 0.312712 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2052.21 | 1.00978 | 5972.6ms | 7351818 | 30 | 3.57044e+10 | 3.41644e+06 | 0.9483 | 1(Tie) | true |
| simdjson (reflection) | 1845.11 | 1.16502 | 5869.99ms | 7351818 | 30 | 5.87941e+10 | 3.7999e+06 | 0.217357 | 3(Loss) | true |
| simdjson (ondemand) | 1776.68 | 0.448991 | 6756.5ms | 7351818 | 80 | 2.51151e+10 | 3.94625e+06 | 0.12634 | 4(Loss) | true |
| Glaze | 1580.49 | 1.74302 | 7171.13ms | 7351818 | 30 | 1.79363e+11 | 4.43613e+06 | 2.00174 | 5(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7513.95 | 0.867866 | 8012.13ms | 10018896 | 40 | 4.87156e+09 | 1.2716e+06 | 1.06559 | 1(Win) | true |
| Glaze | 3306.42 | 0.568534 | 9775.03ms | 9930228 | 80 | 2.12131e+10 | 2.86419e+06 | 0.686164 | 2(Loss) | true |
| simdjson (reflection) | 289.819 | 0.724484 | 10081.7ms | 10018896 | 30 | 1.71145e+12 | 3.2968e+07 | 2.28557 | 3(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7543.62 | 0.635513 | 7897.54ms | 10018896 | 80 | 5.18345e+09 | 1.2666e+06 | 1.89181 | 1(Win) | true |
| Glaze | 3044.78 | 1.73448 | 9699.7ms | 9930228 | 30 | 8.73101e+10 | 3.11031e+06 | 2.91917 | 2(Loss) | true |
| simdjson (reflection) | 287.376 | 0.708336 | 10211.2ms | 10018896 | 30 | 1.66394e+12 | 3.32483e+07 | 3.2862 | 3(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 558.98 | 0.639798 | 9886.13ms | 1834197 | 160 | 6.41366e+10 | 3.12932e+06 | 1.59201 | 1(Win) | true |
| Jsonifier | 514.171 | 1.27958 | 9711.35ms | 1834197 | 30 | 5.68502e+10 | 3.40204e+06 | 2.23091 | 2(Loss) | true |
| Jsonifier (two-stage) | 492.728 | 0.619322 | 5409.27ms | 1834197 | 30 | 1.45022e+10 | 3.55009e+06 | 2.27777 | 3(Loss) | true |
| Glaze | 473.215 | 0.586135 | 5570.23ms | 1834197 | 80 | 3.75544e+10 | 3.69647e+06 | 2.82625 | 4(Loss) | true |
| simdjson (ondemand) | 439.127 | 1.19193 | 6103.64ms | 1834197 | 80 | 1.80346e+11 | 3.98342e+06 | 0.767401 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 638.619 | 0.432009 | 9909.56ms | 1834197 | 160 | 2.24034e+10 | 2.73908e+06 | 0.646869 | 1(Win) | true |
| Jsonifier | 630.389 | 0.43346 | 9803.66ms | 1834197 | 160 | 2.3147e+10 | 2.77484e+06 | 0.43294 | 2(Loss) | true |
| Jsonifier (two-stage) | 541.755 | 0.934373 | 5149.1ms | 1834197 | 30 | 2.73054e+10 | 3.22882e+06 | 1.56736 | 3(Loss) | true |
| Glaze | 528.262 | 0.613279 | 5457.99ms | 1834197 | 80 | 3.29913e+10 | 3.31128e+06 | 1.30263 | 4(Loss) | true |
| simdjson (ondemand) | 500.692 | 0.898647 | 5845.52ms | 1834197 | 40 | 3.94266e+10 | 3.49362e+06 | 0.562366 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1813.86 | 0.214049 | 7114.69ms | 1922245 | 30 | 1.40398e+08 | 1.01066e+06 | 0.280374 | 1(Win) | true |
| simdjson (reflection) | 1307.67 | 0.306447 | 9187.56ms | 1922245 | 320 | 5.9058e+09 | 1.40187e+06 | 1.27334 | 2(Loss) | true |
| Glaze | 912.093 | 0.504242 | 6386.42ms | 1833577 | 30 | 2.80362e+09 | 1.91717e+06 | 0.328223 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1791.51 | 0.491518 | 6685.1ms | 1922245 | 160 | 4.04743e+09 | 1.02327e+06 | 0.313458 | 1(Win) | true |
| simdjson (reflection) | 1322.01 | 0.268687 | 9139.98ms | 1922245 | 40 | 5.55269e+08 | 1.38668e+06 | 0.049821 | 2(Loss) | true |
| Glaze | 933.534 | 0.454411 | 5974.8ms | 1833577 | 160 | 1.15919e+10 | 1.87314e+06 | 0.142616 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1933.79 | 1.09379 | 5742.75ms | 7351818 | 30 | 4.71807e+10 | 3.62565e+06 | 0.407856 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1907.47 | 0.835718 | 5720.55ms | 7351818 | 40 | 3.77446e+10 | 3.67568e+06 | 1.55464 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1897.08 | 0.49692 | 5878.75ms | 7351818 | 30 | 1.01184e+10 | 3.69581e+06 | 4.10798 | 1(Tie) | true |
| Glaze | 1577.27 | 0.718737 | 7059.08ms | 7351818 | 80 | 8.16602e+10 | 4.44519e+06 | 1.58046 | 4(Loss) | true |
| simdjson (ondemand) | 1366.58 | 1.26982 | 7471ms | 7351818 | 40 | 1.6977e+11 | 5.1305e+06 | 0.0695725 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2166.39 | 0.777126 | 5410.6ms | 7351818 | 80 | 5.06043e+10 | 3.23636e+06 | 0.968417 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2030.03 | 1.82977 | 5685.88ms | 7351818 | 30 | 1.19811e+11 | 3.45376e+06 | 2.64826 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1950.29 | 1.76921 | 5871.26ms | 7351818 | 30 | 1.21358e+11 | 3.59497e+06 | 3.78523 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1704.54 | 0.529126 | 6810.01ms | 7351818 | 80 | 3.7895e+10 | 4.11327e+06 | 0.118391 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1696.75 | 1.1686 | 6933.09ms | 7351818 | 40 | 9.32717e+10 | 4.13217e+06 | 1.30804 | 4(Tie) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7432.45 | 1.5418 | 8759.34ms | 10018896 | 30 | 1.17857e+10 | 1.28555e+06 | 1.11281 | 1(Win) | true |
| Glaze | 2887.17 | 0.73622 | 10286.2ms | 9930228 | 80 | 4.66531e+10 | 3.2801e+06 | 0.139703 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 307.608 | 1.00515 | 9920.03ms | 10018896 | 30 | 2.92432e+12 | 3.10615e+07 | 7.35116 | -(Loss) | false |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8301.57 | 0.511426 | 8031.78ms | 10018896 | 160 | 5.54377e+09 | 1.15096e+06 | 0.775694 | 1(Win) | true |
| Glaze | 3250.96 | 1.03521 | 9392.17ms | 9930228 | 80 | 7.2751e+10 | 2.91305e+06 | 1.04227 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 298.199 | 1.51112 | 10049ms | 10018896 | 30 | 7.03308e+12 | 3.20415e+07 | 11.436 | -(Loss) | false |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1016.79 | 0.525636 | 5861.07ms | 461466 | 640 | 3.31256e+09 | 432819 | 0.994223 | 1(Win) | true |
| Jsonifier (two-stage) | 852.722 | 0.456949 | 6640.87ms | 461466 | 640 | 3.55942e+09 | 516098 | 2.27758 | 2(Loss) | true |
| Glaze | 835.878 | 0.175383 | 8001.5ms | 461466 | 30 | 2.55793e+07 | 526498 | 0.340817 | 3(Loss) | true |
| simdjson (ondemand) | 719.879 | 0.181106 | 8867.54ms | 461466 | 30 | 3.67747e+07 | 611337 | 0.121292 | 4(Loss) | true |
| simdjson (reflection) | 665.697 | 1.92394 | 7790ms | 461466 | 30 | 4.85324e+09 | 661094 | 2.50602 | 5(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1533.14 | 1.09876 | 5151.14ms | 461466 | 160 | 1.59162e+09 | 287051 | 1.58257 | 1(Win) | true |
| Jsonifier (two-stage) | 1345.46 | 0.483836 | 5810.08ms | 461466 | 640 | 1.60293e+09 | 327092 | 0.0954173 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 948.316 | 0.922665 | 7524.56ms | 461466 | 160 | 2.93347e+09 | 464074 | 2.11995 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 935.453 | 0.454694 | 7836.63ms | 461466 | 640 | 2.92857e+09 | 470455 | 0.165134 | 3(Tie) | true |
| simdjson (ondemand) | 851.332 | 1.32013 | 8375.29ms | 461466 | 40 | 1.86284e+09 | 516941 | 2.77024 | 5(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12082.9 | 0.160109 | 4064.53ms | 461466 | 80 | 272057 | 36422.4 | 0.280357 | 1(Win) | true |
| simdjson (reflection) | 7209.74 | 0.681842 | 5684.57ms | 461466 | 320 | 5.54317e+07 | 61040.8 | 0.124662 | 2(Loss) | true |
| Glaze | 2391.78 | 0.325061 | 5239.13ms | 461466 | 40 | 1.43095e+07 | 184000 | 0.912182 | 3(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9920.68 | 0.242875 | 4131.19ms | 461466 | 4890 | 5.6764e+07 | 44360.7 | 2.47123 | 1(Win) | true |
| simdjson (reflection) | 8008.67 | 0.282596 | 5390.83ms | 461466 | 2560 | 6.17349e+07 | 54951.5 | 0.193818 | 2(Loss) | true |
| Glaze | 2374.11 | 1.15625 | 5004.95ms | 461466 | 40 | 1.83756e+08 | 185370 | 0.0690036 | 3(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1354 | 0.492626 | 7029.39ms | 728486 | 30 | 1.91673e+08 | 513101 | 0.438785 | 1(Win) | true |
| Jsonifier (two-stage) | 1306.97 | 0.302887 | 6783.57ms | 728486 | 640 | 1.65902e+09 | 531562 | 0.987452 | 2(Loss) | true |
| simdjson (reflection) | 1224.5 | 0.154131 | 7707.98ms | 728486 | 30 | 2.29418e+07 | 567364 | 0.556386 | 3(Loss) | true |
| Glaze | 1154.11 | 1.34073 | 8506.63ms | 728486 | 30 | 1.9541e+09 | 601967 | 0.769956 | 4(Loss) | true |
| simdjson (ondemand) | 1033.51 | 0.806542 | 8918.86ms | 728486 | 80 | 2.35156e+09 | 672211 | 3.17397 | 5(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1930.99 | 0.260667 | 6109.33ms | 728486 | 640 | 5.629e+08 | 359783 | 0.0601836 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1502.03 | 1.10527 | 6929.6ms | 728486 | 30 | 7.84049e+08 | 462532 | 0.837163 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1497.67 | 0.552167 | 8071.18ms | 728486 | 30 | 1.96823e+08 | 463881 | 1.2767 | 2(Tie) | true |
| simdjson (reflection) | 1412.2 | 0.368785 | 8028.25ms | 728486 | 640 | 2.10656e+09 | 491953 | 1.17357 | 4(Loss) | true |
| simdjson (ondemand) | 1302.42 | 0.214409 | 8829.02ms | 728486 | 160 | 2.09289e+08 | 533421 | 1.05067 | 5(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15506.1 | 0.182584 | 5195.48ms | 837491 | 4890 | 4.32505e+07 | 51508.4 | 0.317466 | 1(Win) | true |
| Glaze | 2738.88 | 0.18576 | 8101.93ms | 837491 | 80 | 2.34752e+07 | 291613 | 0.236487 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 356.333 | 0.08285 | 7417.41ms | 837491 | 40 | 1.37941e+08 | 2.24143e+06 | 7.35201 | -(Loss) | false |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17770.8 | 0.091067 | 4691ms | 837491 | 4890 | 8.19176e+06 | 44944.1 | 0.17519 | 1(Win) | true |
| Glaze | 2824.56 | 0.365756 | 7215.93ms | 837491 | 640 | 6.84578e+08 | 282768 | 0.430038 | 2(Loss) | true |
| simdjson (reflection) | 352.801 | 0.312081 | 7423.54ms | 837491 | 80 | 3.99322e+09 | 2.26386e+06 | 2.97511 | 3(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5348.38 | 0.144899 | 8950.72ms | 466906 | 320 | 4.65687e+06 | 83254.4 | 0.344735 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5339.39 | 0.100856 | 8714.65ms | 466906 | 1280 | 9.05511e+06 | 83394.6 | 0.929235 | 1(Tie) | true |
| simdjson (reflection) | 4218.17 | 0.183899 | 6040.31ms | 466906 | 80 | 3.01482e+06 | 105562 | 0.13356 | 3(Loss) | true |
| simdjson (ondemand) | 3838.01 | 0.564218 | 6092.28ms | 466906 | 160 | 6.85585e+07 | 116018 | 1.40264 | 4(Loss) | true |
| Glaze | 2556.14 | 0.166654 | 9208.18ms | 466906 | 160 | 1.34847e+07 | 174198 | 2.21835 | 5(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5379.41 | 0.0954983 | 8830.66ms | 466906 | 4890 | 3.05555e+07 | 82774.1 | 0.00493051 | 1(Win) | true |
| Jsonifier (two-stage) | 4761.65 | 0.237067 | 9180.85ms | 466906 | 2560 | 1.25814e+08 | 93513 | 1.49745 | 2(Loss) | true |
| simdjson (ondemand) | 4141.95 | 0.276726 | 5907.1ms | 466906 | 80 | 7.08012e+06 | 107504 | 0.0505772 | 3(Loss) | true |
| simdjson (reflection) | 3897.93 | 0.402141 | 5936.96ms | 466906 | 1280 | 2.70121e+08 | 114234 | 0.192915 | 4(Loss) | true |
| Glaze | 2364.55 | 0.161573 | 9368.77ms | 466906 | 2560 | 2.36994e+08 | 188313 | 0.0451173 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5597.87 | 0.419562 | 6030.81ms | 631514 | 80 | 1.63006e+07 | 107587 | 0.175794 | 1(Win) | true |
| Jsonifier | 5414.13 | 0.146107 | 5948.52ms | 631514 | 160 | 4.22641e+06 | 111238 | 3.36604 | 2(Loss) | true |
| simdjson (reflection) | 4838.6 | 0.156599 | 6651.02ms | 631514 | 320 | 1.21578e+07 | 124470 | 0.130304 | 3(Loss) | true |
| simdjson (ondemand) | 4671.28 | 0.325391 | 7590.56ms | 631514 | 40 | 7.03987e+06 | 128928 | 0.42345 | 4(Loss) | true |
| Glaze | 3049.84 | 0.332267 | 5546.35ms | 631514 | 80 | 3.4441e+07 | 197472 | 0.377761 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5655.68 | 0.419963 | 6007.03ms | 631514 | 30 | 5.99986e+06 | 106487 | 0.430863 | 1(Win) | true |
| Jsonifier (two-stage) | 5549.58 | 0.680971 | 5631.87ms | 631514 | 160 | 8.73821e+07 | 108523 | 0.643073 | 2(Loss) | true |
| simdjson (reflection) | 4921.7 | 0.106154 | 6988.11ms | 631514 | 30 | 506209 | 122368 | 0.388997 | 3(Loss) | true |
| simdjson (ondemand) | 4772.44 | 0.344078 | 7032.56ms | 631514 | 40 | 7.54151e+06 | 126195 | 0.554771 | 4(Loss) | true |
| Glaze | 2888.32 | 0.331162 | 5399.05ms | 631514 | 1280 | 6.10331e+08 | 208515 | 0.617948 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 1958.48 | 0.340038 | 5834.32ms | 466906 | 640 | 3.82523e+08 | 227358 | 5.36818 | -(Win) | false |
| Jsonifier (two-stage) | 1757.94 | 0.264793 | 6868.48ms | 466906 | 640 | 2.87903e+08 | 253295 | 0.44334 | 2(Loss) | true |
| Glaze | 1707.85 | 0.219752 | 7128.5ms | 466906 | 40 | 1.31306e+07 | 260723 | 0.0736956 | 3(Loss) | true |
| simdjson (reflection) | 1362.59 | 0.138021 | 9018.43ms | 466906 | 80 | 1.62745e+07 | 326787 | 0.40409 | 4(Loss) | true |
| simdjson (ondemand) | 1052.72 | 0.180997 | 5887.36ms | 466906 | 40 | 2.34442e+07 | 422976 | 0.136364 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2540.32 | 0.885531 | 5129.74ms | 466906 | 80 | 1.92743e+08 | 175283 | 0.809776 | 1(Win) | true |
| Jsonifier (two-stage) | 2294.27 | 0.28118 | 6130.91ms | 466906 | 30 | 8.93429e+06 | 194082 | 0.201843 | 2(Loss) | true |
| Glaze | 2148.96 | 0.158394 | 6533.62ms | 466906 | 1280 | 1.37876e+08 | 207205 | 0.504093 | 3(Loss) | true |
| simdjson (reflection) | 1511.62 | 0.0874405 | 8819.82ms | 466906 | 320 | 2.12299e+07 | 294569 | 0.424103 | 4(Loss) | true |
| simdjson (ondemand) | 1058.39 | 1.2314 | 5808.44ms | 466906 | 40 | 1.07356e+09 | 420710 | 0.505565 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15078.7 | 0.207186 | 3298.77ms | 475954 | 640 | 2.48946e+06 | 30102.4 | 1.53862 | 1(Win) | true |
| simdjson (reflection) | 12152.9 | 0.460739 | 4246.44ms | 475954 | 320 | 9.47614e+06 | 37349.6 | 0.134759 | 2(Loss) | true |
| Glaze | 4103.25 | 0.299495 | 6240.04ms | 475954 | 160 | 1.7562e+07 | 110621 | 0.255213 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15286.7 | 0.227669 | 3284.31ms | 475954 | 160 | 731190 | 29692.8 | 0.107887 | 1(Win) | true |
| simdjson (reflection) | 10876 | 0.352917 | 4044.08ms | 475954 | 2560 | 5.55359e+07 | 41734.4 | 2.84222 | 2(Loss) | true |
| Glaze | 4515.93 | 0.176331 | 5660.01ms | 475954 | 160 | 5.02587e+06 | 100512 | 0.00955201 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2129.02 | 0.130631 | 7614.66ms | 631514 | 320 | 4.36969e+07 | 282881 | 0.270241 | 1(Win) | true |
| Jsonifier | 2074.3 | 0.604278 | 7306.84ms | 631514 | 160 | 4.92509e+08 | 290342 | 0.304012 | 2(Loss) | true |
| Glaze | 1784.67 | 1.5941 | 8567.24ms | 631514 | 80 | 2.3151e+09 | 337462 | 3.07796 | 3(Loss) | true |
| simdjson (reflection) | 1704.46 | 0.395388 | 10090.5ms | 631514 | 320 | 6.24582e+08 | 353343 | 0.145793 | 4(Loss) | true |
| simdjson (ondemand) | 1360.52 | 0.170906 | 6066.67ms | 631514 | 30 | 1.71708e+07 | 442667 | 0.4567 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3089.09 | 0.294159 | 6316.17ms | 631514 | 160 | 5.26246e+07 | 194963 | 0.110091 | 1(Win) | true |
| Jsonifier (two-stage) | 2609.69 | 0.663903 | 7096.7ms | 631514 | 40 | 9.38979e+07 | 230778 | 1.52478 | 2(Loss) | true |
| Glaze | 2444.17 | 0.22462 | 7995.26ms | 631514 | 40 | 1.22535e+07 | 246406 | 2.2718 | 3(Loss) | true |
| simdjson (reflection) | 1635.83 | 1.02721 | 5152.64ms | 631514 | 40 | 5.72091e+08 | 368166 | 1.42906 | 4(Loss) | true |
| simdjson (ondemand) | 1374.78 | 1.07658 | 5684.89ms | 631514 | 30 | 6.67282e+08 | 438076 | 0.293272 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17189.1 | 0.0903783 | 4372.31ms | 716365 | 1280 | 1.65159e+06 | 39745 | 0.0427544 | 1(Win) | true |
| Glaze | 3667.96 | 0.67656 | 5000.81ms | 716365 | 80 | 1.27035e+08 | 186256 | 0.142396 | 2(Loss) | true |
| simdjson (reflection) | 382.136 | 0.539874 | 5560.33ms | 716365 | 80 | 7.45258e+09 | 1.78779e+06 | 0.0526514 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16169.6 | 0.268907 | 4395.06ms | 716365 | 640 | 8.26142e+06 | 42250.8 | 0.430791 | 1(Win) | true |
| Glaze | 3768.64 | 1.03738 | 7844.34ms | 716365 | 160 | 5.65846e+08 | 181280 | 0.461075 | 2(Loss) | true |
| simdjson (reflection) | 380.988 | 0.33586 | 5814.09ms | 716365 | 80 | 2.90171e+09 | 1.79318e+06 | 0.35245 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1429.43 | 1.63546 | 201.105ms | 2632 | 320 | 263926 | 1756 | 0.411711 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1085.3 | 1.01359 | 230.465ms | 2632 | 640 | 351704 | 2312.8 | 1.43198 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1075.62 | 1.29237 | 206.955ms | 2632 | 320 | 291054 | 2333.6 | 0.309491 | 2(Tie) | true |
| simdjson (reflection) | 990.4 | 0.505094 | 276.407ms | 2632 | 2560 | 419502 | 2534.4 | 0.515587 | 4(Loss) | true |
| simdjson (ondemand) | 924.997 | 1.41756 | 314.493ms | 2632 | 160 | 236754 | 2713.6 | 0.59312 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1845.37 | 0.724766 | 181.018ms | 2632 | 2560 | 248795 | 1360.2 | 2.11712 | 1(Win) | true |
| Glaze | 1694.21 | 0.544693 | 180.422ms | 2632 | 4890 | 318455 | 1481.55 | 0.872863 | 2(Loss) | true |
| Jsonifier (two-stage) | 1486.13 | 1.27771 | 195.023ms | 2632 | 1280 | 596116 | 1689 | 1.33189 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1232.72 | 1.13201 | 249.54ms | 2632 | 1280 | 680072 | 2036.2 | 0.503455 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1215.41 | 0.539081 | 263.915ms | 2632 | 1280 | 158651 | 2065.2 | 0.845016 | 4(Tie) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8181.46 | 3.10158 | 33.5281ms | 2632 | 2560 | 231801 | 306.8 | 1.5894 | 1(Win) | true |
| simdjson (reflection) | 6765.38 | 1.93068 | 40.4349ms | 2632 | 4890 | 250910 | 371.017 | 1.31534 | 2(Loss) | true |
| Glaze | 2640.36 | 0.729893 | 103.405ms | 2632 | 4890 | 235436 | 950.655 | 1.37408 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9369.43 | 3.27982 | 31.5492ms | 2632 | 2560 | 197644 | 267.9 | 0.111857 | 1(Win) | true |
| simdjson (reflection) | 6386.95 | 2.49164 | 40.17ms | 2632 | 2560 | 245468 | 393 | 1.25628 | 2(Loss) | true |
| Glaze | 2658.97 | 2.91716 | 92.2491ms | 2632 | 160 | 121334 | 944 | 0.673401 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1589.14 | 1.26582 | 213.145ms | 3370 | 40 | 26214.4 | 2022.4 | 2.46914 | 1(Win) | true |
| Jsonifier (two-stage) | 1526.81 | 0.291366 | 208.031ms | 3370 | 4890 | 183939 | 2104.96 | 0.662746 | 2(Loss) | true |
| simdjson (reflection) | 1342.03 | 0.838214 | 277.434ms | 3370 | 640 | 257886 | 2394.8 | 0.349534 | 3(Loss) | true |
| Glaze | 1290.09 | 1.23521 | 256.236ms | 3370 | 320 | 303004 | 2491.2 | 1.01716 | 4(Loss) | true |
| simdjson (ondemand) | 1174.32 | 0.470723 | 285.279ms | 3370 | 4890 | 811564 | 2736.79 | 0.707767 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 2136.89 | 1.87827 | 195.881ms | 3370 | 320 | 255364 | 1504 | 1.7316 | 1(Win) | true |
| Jsonifier (two-stage) | 2006.67 | 1.81278 | 213.557ms | 3370 | 320 | 269743 | 1601.6 | 4.21053 | 2(Loss) | true |
| Jsonifier | 1724.56 | 0.557439 | 208.319ms | 3370 | 2560 | 276274 | 1863.6 | 0.92504 | 3(Loss) | true |
| simdjson (ondemand) | 1604.37 | 0.777552 | 238.106ms | 3370 | 40 | 9704.37 | 2003.2 | 0.320513 | 4(Loss) | true |
| simdjson (reflection) | 1574.12 | 0.478921 | 253.118ms | 3370 | 2560 | 244766 | 2041.7 | 0.102961 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9244.91 | 3.61985 | 43.7911ms | 3643 | 1280 | 236867 | 375.8 | 0.0531915 | 1(Win) | true |
| Glaze | 3609.61 | 2.85801 | 102.164ms | 3682 | 40 | 30919.5 | 972.8 | 0 | 2(Loss) | true |
| simdjson (reflection) | 324.15 | 0.745943 | 1075.3ms | 3643 | 640 | 4.09089e+06 | 10718 | 2.02925 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11642.9 | 6.08949 | 36.9469ms | 3643 | 640 | 211320 | 298.4 | 0.533333 | 1(Win) | true |
| Glaze | 3992.49 | 0.851719 | 93.2168ms | 3682 | 4890 | 274399 | 879.509 | 0.0898327 | 2(Loss) | true |
| simdjson (reflection) | 299.219 | 0.645061 | 1158.8ms | 3643 | 1280 | 7.18043e+06 | 11611 | 2.29595 | 3(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 615.179 | 0.324781 | 730.13ms | 4630 | 640 | 347792 | 7177.6 | 0.156285 | 1(Win) | true |
| Jsonifier (two-stage) | 510.302 | 0.197378 | 898.929ms | 4630 | 4890 | 1.42631e+06 | 8652.75 | 0.139096 | 2(Loss) | true |
| simdjson (reflection) | 455.095 | 1.15139 | 934.244ms | 4630 | 160 | 1.99675e+06 | 9702.4 | 0.590164 | 3(Loss) | true |
| Glaze | 440.74 | 0.546423 | 964.794ms | 4630 | 1280 | 3.83587e+06 | 10018.4 | 0.364656 | 4(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 384.566 | 0.386027 | 1067.06ms | 4630 | 1280 | 2.51458e+06 | 11481.8 | 5.43047 | -(Loss) | false |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 676.354 | 0.546528 | 745.221ms | 4630 | 640 | 814738 | 6528.4 | 0.299328 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 668.855 | 1.02655 | 875.616ms | 4630 | 160 | 734817 | 6601.6 | 1.47565 | 1(Tie) | true |
| simdjson (reflection) | 632.958 | 1.12841 | 831.319ms | 4630 | 40 | 247861 | 6976 | 0.429975 | 3(Loss) | true |
| Glaze | 567.576 | 0.600526 | 891.389ms | 4630 | 2560 | 5.5875e+06 | 7779.6 | 1.33922 | 4(Loss) | true |
| simdjson (ondemand) | 438.883 | 0.224296 | 1068.45ms | 4630 | 4890 | 2.49011e+06 | 10060.8 | 0.850489 | 5(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 2142.62 | 1.52943 | 245.156ms | 4630 | 80 | 79472.8 | 2060.8 | 0.311526 | 1(Win) | true |
| Jsonifier | 1772.51 | 0.465672 | 250.871ms | 4630 | 2560 | 344495 | 2491.1 | 1.00146 | 2(Loss) | true |
| Glaze | 1646.11 | 0.374413 | 273.1ms | 4630 | 2560 | 258220 | 2682.4 | 0.592944 | 3(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 2137.43 | 0.285357 | 210.361ms | 4630 | 2560 | 88959.5 | 2065.8 | 0.231817 | 1(Win) | true |
| Glaze | 1986.23 | 0.300331 | 233.165ms | 4630 | 4890 | 217978 | 2223.06 | 1.0344 | 2(Loss) | true |
| Jsonifier | 1908.67 | 0.621578 | 236.074ms | 4630 | 1280 | 264669 | 2313.4 | 0.831619 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1400.21 | 0.361205 | 805.278ms | 11579 | 160 | 129833 | 7886.4 | 0.020284 | 1(Win) | true |
| Jsonifier (two-stage) | 1340.38 | 0.295558 | 941.117ms | 11579 | 320 | 189723 | 8238.4 | 0.502415 | 2(Loss) | true |
| simdjson (reflection) | 1269.38 | 0.466373 | 934.308ms | 11579 | 160 | 263357 | 8699.2 | 2.77883 | 3(Loss) | true |
| simdjson (ondemand) | 1121.85 | 0.300489 | 1091.17ms | 11579 | 160 | 139975 | 9843.2 | 0.0324992 | 4(Loss) | true |
| Glaze | 936.321 | 1.06659 | 1072.03ms | 11579 | 160 | 2.53169e+06 | 11793.6 | 0.88968 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1612.55 | 0.151736 | 798.927ms | 11579 | 2560 | 276396 | 6847.9 | 0.106716 | 1(Win) | true |
| simdjson (reflection) | 1533.24 | 1.04688 | 970.737ms | 11579 | 30 | 170544 | 7202.13 | 0.118624 | 2(Loss) | true |
| Jsonifier (two-stage) | 1275.21 | 0.531001 | 936.132ms | 11579 | 1280 | 2.7063e+06 | 8659.4 | 0.159619 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1160.47 | 0.442715 | 1074.6ms | 11579 | 640 | 1.1358e+06 | 9515.6 | 0.0126093 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1149.25 | 1.48827 | 1115.34ms | 11579 | 30 | 613477 | 9608.53 | 0 | 4(Tie) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5385.76 | 1.0592 | 272.678ms | 14795 | 1280 | 985610 | 2619.8 | 2.68202 | 1(Win) | true |
| Glaze | 2978.09 | 0.337854 | 475.124ms | 14795 | 2560 | 655920 | 4737.8 | 0.641516 | 2(Loss) | true |
| simdjson (reflection) | 280.262 | 0.893328 | 4971.94ms | 14795 | 640 | 1.29451e+08 | 50344.4 | 1.07369 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4720.83 | 2.27422 | 315.288ms | 14795 | 80 | 369615 | 2988.8 | 0.863931 | 1(Win) | true |
| Glaze | 3523.18 | 1.70445 | 428.763ms | 14795 | 160 | 745500 | 4004.8 | 3.5081 | 2(Loss) | true |
| simdjson (reflection) | 283.818 | 0.488937 | 5023.75ms | 14795 | 640 | 3.78125e+07 | 49713.6 | 1.08993 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1119.17 | 0.582521 | 294.39ms | 3223 | 2560 | 655226 | 2746.4 | 1.69661 | 1(Win) | true |
| Jsonifier (two-stage) | 915.007 | 0.548826 | 361.604ms | 3223 | 2560 | 870125 | 3359.2 | 2.49057 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 755.727 | 0.508757 | 414.033ms | 3223 | 1280 | 548053 | 4067.2 | 0.264836 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 726.206 | 3.19963 | 393.365ms | 3223 | 30 | 550201 | 4232.53 | 1.5873 | 3(Tie) | true |
| simdjson (reflection) | 668.485 | 0.586365 | 399.048ms | 3223 | 640 | 465216 | 4598 | 2.52408 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1478.87 | 1.26637 | 265.027ms | 3223 | 640 | 443365 | 2078.4 | 3.20417 | 1(Win) | true |
| Jsonifier (two-stage) | 1178.56 | 1.19967 | 332.781ms | 3223 | 320 | 313248 | 2608 | 0.911854 | 2(Loss) | true |
| Glaze | 1121.87 | 0.622981 | 345.638ms | 3223 | 1280 | 372904 | 2739.8 | 1.47407 | 3(Loss) | true |
| simdjson (ondemand) | 982.995 | 0.183634 | 391.772ms | 3223 | 4890 | 161225 | 3126.86 | 2.26716 | 4(Loss) | true |
| simdjson (reflection) | 967.665 | 0.560889 | 397.56ms | 3223 | 1280 | 406288 | 3176.4 | 1.95086 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8065.99 | 2.41956 | 41.26ms | 3223 | 4890 | 415707 | 381.068 | 0.81172 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 7835.62 | 1.80958 | 42.2062ms | 3223 | 4890 | 246399 | 392.272 | 0.413411 | 1(Tie) | true |
| Glaze | 1668.76 | 0.837696 | 180.887ms | 3223 | 2560 | 609460 | 1841.9 | 1.86373 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8822.29 | 1.96399 | 39.6769ms | 3223 | 4890 | 228953 | 348.401 | 2.62694 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 8576.15 | 3.76116 | 40.2319ms | 3223 | 1280 | 232589 | 358.4 | 0.674157 | 1(Tie) | true |
| Glaze | 1999.74 | 0.477665 | 154.518ms | 3223 | 4890 | 263591 | 1537.05 | 1.49545 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1729.35 | 0.621615 | 322.18ms | 5839 | 640 | 256410 | 3220 | 0.0994777 | 1(Win) | true |
| Jsonifier (two-stage) | 1616.03 | 0.650401 | 342.006ms | 5839 | 2560 | 1.28583e+06 | 3445.8 | 0.110401 | 2(Loss) | true |
| simdjson (ondemand) | 1392.13 | 0.245718 | 422.839ms | 5839 | 160 | 15456.6 | 4000 | 0.318979 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 1328.49 | 0.44012 | 443.813ms | 5839 | 640 | 217812 | 4191.6 | 0.392796 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1316.31 | 0.492192 | 437.562ms | 5839 | 4890 | 2.12001e+06 | 4230.39 | 1.91317 | 4(Tie) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2253.21 | 0.323124 | 307.274ms | 5839 | 4890 | 311834 | 2471.37 | 0.319404 | 1(Win) | true |
| Jsonifier (two-stage) | 2049.23 | 0.284679 | 334.688ms | 5839 | 4890 | 292628 | 2717.37 | 0.437133 | 2(Loss) | true |
| simdjson (reflection) | 1756.18 | 0.360243 | 383.287ms | 5839 | 1280 | 167009 | 3170.8 | 1.04525 | 3(Loss) | true |
| simdjson (ondemand) | 1645.48 | 0.252013 | 393.067ms | 5839 | 4890 | 355669 | 3384.12 | 0.686102 | 4(Loss) | true |
| Glaze | 1594.1 | 0.352611 | 406.887ms | 5839 | 2560 | 388400 | 3493.2 | 1.21041 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15181.7 | 1.63478 | 46.399ms | 6938 | 4890 | 248231 | 435.828 | 0.67642 | 1(Win) | true |
| Glaze | 2438.93 | 0.319186 | 275.286ms | 6960 | 4890 | 368990 | 2721.51 | 0.183198 | 2(Loss) | true |
| simdjson (reflection) | 313.666 | 0.325334 | 2178.05ms | 6938 | 640 | 3.0142e+06 | 21094.4 | 0.715415 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16143.5 | 1.80152 | 43.5379ms | 6938 | 4890 | 266602 | 409.862 | 2.15896 | 1(Win) | true |
| Glaze | 2610.34 | 0.71556 | 255.135ms | 6960 | 1280 | 423766 | 2542.8 | 0.378967 | 2(Loss) | true |
| simdjson (reflection) | 300.885 | 0.307971 | 2203.23ms | 6938 | 2560 | 1.17416e+07 | 21990.4 | 1.48288 | 3(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1630.01 | 0.284823 | 284.219ms | 4857 | 4890 | 320344 | 2841.7 | 0.866244 | 1(Win) | true |
| Jsonifier (two-stage) | 1324.83 | 0.340373 | 353.23ms | 4857 | 2560 | 362550 | 3496.3 | 0.146082 | 2(Loss) | true |
| Glaze | 1232.18 | 0.518005 | 385.816ms | 4857 | 640 | 242683 | 3759.2 | 0.384533 | 3(Loss) | true |
| simdjson (reflection) | 1035.41 | 1.31148 | 516.906ms | 4857 | 80 | 275376 | 4473.6 | 1.15774 | 4(Loss) | true |
| simdjson (ondemand) | 967.579 | 0.981264 | 558.967ms | 4857 | 80 | 176532 | 4787.2 | 0.268097 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2208.87 | 0.391815 | 251.621ms | 4857 | 2560 | 172822 | 2097 | 0.313748 | 1(Win) | true |
| Glaze | 1940.02 | 0.622231 | 283.97ms | 4857 | 1280 | 282512 | 2387.6 | 0.417084 | 2(Loss) | true |
| Jsonifier (two-stage) | 1731.72 | 0.798171 | 343.484ms | 4857 | 640 | 291712 | 2674.8 | 2.52187 | 3(Loss) | true |
| simdjson (reflection) | 1207.37 | 0.272335 | 427.739ms | 4857 | 4890 | 533793 | 3836.44 | 1.41741 | 4(Loss) | true |
| simdjson (ondemand) | 1136.63 | 0.433976 | 474.392ms | 4857 | 640 | 200175 | 4075.2 | 0.507813 | 5(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 10614 | 2.07869 | 49.0161ms | 4857 | 4890 | 402406 | 436.404 | 5.04698 | -(Win) | false |
| simdjson (reflection) | 8574.59 | 1.83469 | 57.493ms | 4857 | 2560 | 251463 | 540.2 | 3.88462 | 2(Loss) | true |
| Glaze | 2498.25 | 0.524971 | 192.054ms | 4857 | 2560 | 242536 | 1854.1 | 0.02696 | 3(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11289.8 | 1.76212 | 44.1751ms | 4857 | 4890 | 255589 | 410.281 | 0.239573 | 1(Win) | true |
| simdjson (reflection) | 8819.49 | 2.67501 | 56.4101ms | 4857 | 1280 | 252644 | 525.2 | 0.45489 | 2(Loss) | true |
| Glaze | 2739.01 | 0.446959 | 181.533ms | 4857 | 4890 | 279378 | 1691.12 | 0.56602 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1771.12 | 0.513141 | 380.129ms | 6701 | 1280 | 438797 | 3608.2 | 0.016626 | 1(Win) | true |
| Jsonifier (two-stage) | 1546.46 | 0.597477 | 412.132ms | 6701 | 640 | 390145 | 4132.4 | 0.968175 | 2(Loss) | true |
| Glaze | 1310.83 | 0.326099 | 476.349ms | 6701 | 4890 | 1.23593e+06 | 4875.2 | 1.16838 | 3(Loss) | true |
| simdjson (reflection) | 1197.4 | 0.367135 | 558.578ms | 6701 | 4890 | 1.87743e+06 | 5337.05 | 0.025307 | 4(Loss) | true |
| simdjson (ondemand) | 1128.28 | 1.3463 | 590.441ms | 6701 | 80 | 465181 | 5664 | 0.673401 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2433.67 | 0.387979 | 320.94ms | 6701 | 2560 | 265713 | 2625.9 | 0.767138 | 1(Win) | true |
| Jsonifier (two-stage) | 2093.86 | 0.322733 | 348.986ms | 6701 | 4890 | 474440 | 3052.05 | 0.264586 | 2(Loss) | true |
| Glaze | 2061.54 | 0.241123 | 363.049ms | 6701 | 4890 | 273202 | 3099.9 | 0.0321366 | 3(Loss) | true |
| simdjson (ondemand) | 1484.52 | 0.493494 | 505.296ms | 6701 | 640 | 288835 | 4304.8 | 0.49926 | 4(Loss) | true |
| simdjson (reflection) | 1462.51 | 0.488244 | 462.296ms | 6701 | 1280 | 582597 | 4369.6 | 0.627672 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12385.1 | 1.2551 | 62.518ms | 7376 | 4890 | 248489 | 567.964 | 1.85868 | 1(Win) | true |
| Glaze | 2159.09 | 0.441748 | 327.947ms | 7376 | 1280 | 265131 | 3258 | 0.984683 | 2(Loss) | true |
| simdjson (reflection) | 291.485 | 0.273001 | 2277.05ms | 7376 | 2560 | 1.11116e+07 | 24132.6 | 0.10266 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13763.1 | 1.94487 | 55.166ms | 7376 | 2560 | 252949 | 511.1 | 0.641524 | 1(Win) | true |
| Glaze | 2457.57 | 0.321621 | 295.061ms | 7376 | 2560 | 216949 | 2862.3 | 2.11012 | 2(Loss) | true |
| simdjson (reflection) | 301.467 | 1.07508 | 2215.24ms | 7376 | 320 | 2.0137e+07 | 23333.6 | 1.63426 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1351.54 | 1.04271 | 132.105ms | 1691 | 1280 | 198137 | 1193.2 | 3.49401 | 1(Win) | true |
| Glaze | 1280.91 | 1.52399 | 126.639ms | 1691 | 1280 | 471223 | 1259 | 2.22119 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1031.38 | 0.671696 | 157.552ms | 1691 | 2560 | 282382 | 1563.6 | 0.736414 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1029.8 | 1.29344 | 146.876ms | 1691 | 640 | 262576 | 1566 | 0.986343 | 3(Tie) | true |
| simdjson (ondemand) | 1010.48 | 0.623536 | 177.743ms | 1691 | 4890 | 484247 | 1595.94 | 2.05936 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1731.07 | 1.18789 | 122.53ms | 1691 | 1280 | 156756 | 931.6 | 0.0429185 | 1(Win) | true |
| Jsonifier (two-stage) | 1438.58 | 0.480971 | 143.11ms | 1691 | 4890 | 142155 | 1121.01 | 2.16056 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1371.31 | 1.91889 | 116.435ms | 1691 | 320 | 162954 | 1176 | 0.409836 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1320.45 | 0.706701 | 166.393ms | 1691 | 2560 | 190702 | 1221.3 | 1.90361 | 3(Tie) | true |
| simdjson (ondemand) | 1293.86 | 1.95462 | 152.119ms | 1691 | 320 | 189929 | 1246.4 | 3.59043 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9798.03 | 2.92112 | 21.9139ms | 1996 | 4890 | 157489 | 194.277 | 0.975728 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 9313.65 | 2.83222 | 22.901ms | 1996 | 4890 | 163849 | 204.381 | 0.544435 | 1(Tie) | true |
| Glaze | 2911.63 | 1.04909 | 68.4559ms | 1996 | 4890 | 230031 | 653.769 | 0.446398 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13763.8 | 4.94425 | 17.3798ms | 1996 | 2560 | 119697 | 138.3 | 4.75207 | 1(Win) | true |
| simdjson (reflection) | 11344.1 | 4.41977 | 19.8881ms | 1996 | 2560 | 140807 | 167.8 | 2.56724 | 2(Loss) | true |
| Glaze | 3755.99 | 2.85272 | 58.4458ms | 1996 | 1280 | 267548 | 506.8 | 1.36 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1651.18 | 1.97146 | 135.421ms | 2158 | 320 | 193216 | 1246.4 | 0.764331 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 1544.14 | 2.87559 | 148.022ms | 2158 | 160 | 235020 | 1332.8 | 0.603865 | 1(Tie) | true |
| Jsonifier (two-stage) | 1316.63 | 0.692618 | 154.357ms | 2158 | 2560 | 300055 | 1563.1 | 1.61878 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | 1255.51 | 1.73716 | 163.892ms | 2158 | 320 | 259473 | 1639.2 | 5.05097 | -(Tie) | false |
| simdjson (reflection) STATISTICAL TIE | 1211.18 | 2.98737 | 171.567ms | 2158 | 80 | 206138 | 1699.2 | 1.33588 | 4(Tie) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 2219.14 | 0.629741 | 123.259ms | 2158 | 2560 | 87316.9 | 927.4 | 0.542064 | 1(Win) | true |
| Jsonifier | 2061.33 | 1.23176 | 131.292ms | 2158 | 40 | 6049.48 | 998.4 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1997.31 | 0.506049 | 142.887ms | 2158 | 1280 | 34802.2 | 1030.4 | 0.743058 | 3(Loss) | true |
| simdjson (ondemand) | 1666.03 | 0.753189 | 146.394ms | 2158 | 4890 | 423308 | 1235.29 | 1.37806 | 4(Loss) | true |
| simdjson (reflection) | 1454.64 | 1.40893 | 161.078ms | 2158 | 640 | 254303 | 1414.8 | 1.20112 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 11674.6 | 2.59479 | 26.8992ms | 2866 | 4890 | 180459 | 234.117 | 8.93933 | -(Win) | false |
| Glaze | 2416.22 | 2.36123 | 114.577ms | 2866 | 160 | 114150 | 1131.2 | 1.25698 | 2(Loss) | true |
| simdjson (reflection) | 395.759 | 0.108625 | 766.585ms | 2866 | 4890 | 275208 | 6906.29 | 1.04888 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11883.6 | 3.62941 | 23.66ms | 2866 | 2560 | 178389 | 230 | 4.64058 | 1(Win) | true |
| Glaze | 2650.47 | 0.553252 | 107.296ms | 2866 | 4890 | 159170 | 1031.22 | 0.0654579 | 2(Loss) | true |
| simdjson (reflection) | 363.423 | 0.604481 | 763.278ms | 2866 | 320 | 661369 | 7520.8 | 1.02127 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1484.41 | 0.552675 | 291.645ms | 4390 | 1280 | 311008 | 2820.4 | 0.255936 | 1(Win) | true |
| Jsonifier (two-stage) | 1287.72 | 1.51123 | 357.199ms | 4390 | 80 | 193124 | 3251.2 | 0.197239 | 2(Loss) | true |
| simdjson (reflection) | 1055.1 | 0.965886 | 456.08ms | 4390 | 30 | 44067.3 | 3968 | 0 | 3(Loss) | true |
| Glaze | 949.055 | 0.243198 | 437.584ms | 4390 | 4890 | 562827 | 4411.37 | 1.16134 | 4(Loss) | true |
| simdjson (ondemand) | 692.119 | 0.411938 | 622.148ms | 4390 | 1280 | 794770 | 6049 | 2.77627 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1716.97 | 0.357233 | 282.149ms | 4390 | 4890 | 371037 | 2438.39 | 1.26789 | 1(Win) | true |
| Jsonifier (two-stage) | 1385.93 | 0.713507 | 332.256ms | 4390 | 80 | 37164.7 | 3020.8 | 1.50538 | 2(Loss) | true |
| Glaze | 1243.17 | 0.310577 | 396.184ms | 4390 | 2560 | 280057 | 3367.7 | 0.634368 | 3(Loss) | true |
| simdjson (reflection) | 1099.75 | 0.513816 | 432.232ms | 4390 | 2560 | 979485 | 3806.9 | 1.67459 | 4(Loss) | true |
| simdjson (ondemand) | 715.7 | 0.309018 | 595.035ms | 4390 | 2560 | 836517 | 5849.7 | 0.662514 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9270.66 | 2.20296 | 47.776ms | 4390 | 2560 | 253372 | 451.6 | 1.57445 | 1(Win) | true |
| simdjson (reflection) | 8603.68 | 1.4917 | 53.1712ms | 4390 | 4890 | 257652 | 486.609 | 4.53023 | 2(Loss) | true |
| Glaze | 1753.95 | 0.346962 | 249.429ms | 4390 | 4890 | 335405 | 2386.98 | 0.550887 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9950.38 | 1.73793 | 45.5721ms | 4390 | 4890 | 261470 | 420.751 | 1.23939 | 1(Win) | true |
| simdjson (reflection) | 9071.79 | 2.19883 | 50.2159ms | 4390 | 2560 | 263614 | 461.5 | 0.676265 | 2(Loss) | true |
| Glaze | 1996.58 | 0.229871 | 222.614ms | 4390 | 4890 | 113614 | 2096.9 | 0.14789 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2183.59 | 0.428236 | 437.839ms | 9378 | 2560 | 787559 | 4095.8 | 0.185901 | 1(Win) | true |
| Jsonifier (two-stage) | 2077.87 | 0.575588 | 446.758ms | 9378 | 1280 | 785631 | 4304.2 | 0.274904 | 2(Loss) | true |
| simdjson (reflection) | 1819.53 | 0.313243 | 503.956ms | 9378 | 4890 | 1.15924e+06 | 4915.3 | 1.40997 | 3(Loss) | true |
| Glaze | 1565.31 | 0.290668 | 612.036ms | 9378 | 1280 | 353041 | 5713.6 | 0.513687 | 4(Loss) | true |
| simdjson (ondemand) | 1348.23 | 0.251228 | 665.642ms | 9378 | 4890 | 1.35811e+06 | 6633.54 | 0.608807 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2394.91 | 0.997618 | 425.679ms | 9378 | 160 | 222070 | 3734.4 | 0.69025 | 1(Win) | true |
| Jsonifier | 2197.22 | 3.37614 | 409.954ms | 9378 | 30 | 566547 | 4070.4 | 0.209205 | 2(Loss) | true |
| simdjson (reflection) | 2035.51 | 0.332186 | 489.993ms | 9378 | 4890 | 1.04171e+06 | 4393.78 | 0.209478 | 3(Loss) | true |
| Glaze | 1793.88 | 0.36509 | 654.747ms | 9378 | 80 | 26504.7 | 4985.6 | 0.128205 | 4(Loss) | true |
| simdjson (ondemand) | 1539.13 | 0.270716 | 643.511ms | 9378 | 1280 | 316745 | 5810.8 | 1.05571 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17320.6 | 1.59055 | 63.9501ms | 11521 | 4890 | 497802 | 634.346 | 2.37992 | 1(Win) | true |
| Glaze | 2571.21 | 0.453764 | 431.235ms | 11521 | 2560 | 962512 | 4273.2 | 0.182867 | 2(Loss) | true |
| simdjson (reflection) | 307.021 | 0.406347 | 3870.38ms | 11521 | 640 | 1.35338e+07 | 35786.8 | 0.226386 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18609.2 | 1.24714 | 61.1359ms | 11521 | 4890 | 265135 | 590.423 | 0.806369 | 1(Win) | true |
| Glaze | 2924.47 | 0.24571 | 381.971ms | 11521 | 4890 | 416718 | 3757.02 | 0.51839 | 2(Loss) | true |
| simdjson (reflection) | 280.133 | 0.371545 | 3980.03ms | 11521 | 1280 | 2.71821e+07 | 39221.6 | 0.00305945 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2173.75 | 0.782013 | 208.518ms | 4669 | 1280 | 328448 | 2048.4 | 0.69808 | 1(Win) | true |
| Jsonifier (two-stage) | 1464.32 | 0.413737 | 304.597ms | 4669 | 4890 | 773984 | 3040.8 | 2.50727 | 2(Loss) | true |
| Glaze | 1234.91 | 0.678466 | 368.341ms | 4669 | 2560 | 1.53206e+06 | 3605.7 | 3.13197 | 3(Loss) | true |
| simdjson (reflection) | 1178.06 | 0.440558 | 425.807ms | 4669 | 4890 | 1.3559e+06 | 3779.69 | 1.86445 | 4(Loss) | true |
| simdjson (ondemand) | 971.485 | 0.517671 | 441.018ms | 4669 | 1280 | 720598 | 4583.4 | 0.530795 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2400.12 | 1.59947 | 191.399ms | 4669 | 320 | 281763 | 1855.2 | 0.129199 | 1(Win) | true |
| Jsonifier (two-stage) | 1835.71 | 3.31576 | 283.663ms | 4669 | 40 | 258741 | 2425.6 | 1.98276 | 2(Loss) | true |
| Glaze | 1353.49 | 1.54537 | 342.15ms | 4669 | 2560 | 6.61673e+06 | 3289.8 | 0.207128 | 3(Loss) | true |
| simdjson (reflection) | 1304.42 | 0.370743 | 358.757ms | 4669 | 4890 | 783188 | 3413.54 | 1.63551 | 4(Loss) | true |
| simdjson (ondemand) | 967.874 | 1.17978 | 450.412ms | 4669 | 2560 | 7.5414e+06 | 4600.5 | 1.33706 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12736.6 | 5.41511 | 38.3229ms | 4669 | 640 | 229370 | 349.6 | 0.45977 | 1(Win) | true |
| simdjson (reflection) | 8079.67 | 2.42243 | 56.9971ms | 4669 | 2560 | 456249 | 551.1 | 0.897107 | 2(Loss) | true |
| Glaze | 1888.66 | 0.928455 | 243.369ms | 4669 | 640 | 306649 | 2357.6 | 1.27148 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13984.6 | 2.9043 | 35.0858ms | 4669 | 2560 | 218912 | 318.4 | 4.32503 | 1(Win) | true |
| simdjson (reflection) | 9087.15 | 4.05389 | 52.4321ms | 4669 | 640 | 252531 | 490 | 0.2443 | 2(Loss) | true |
| Glaze | 2180.56 | 0.441263 | 215.806ms | 4669 | 640 | 51962 | 2042 | 0.370804 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2569.62 | 0.512156 | 308.5ms | 7932 | 4890 | 1.11159e+06 | 2943.84 | 1.1337 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2530.96 | 0.585684 | 348.721ms | 7932 | 80 | 24513.8 | 2988.8 | 0.426439 | 1(Tie) | true |
| simdjson (reflection) | 1890.13 | 1.82691 | 434.891ms | 7932 | 30 | 160375 | 4002.13 | 0 | 3(Loss) | true |
| Glaze | 1620.17 | 0.293175 | 450.692ms | 7932 | 4890 | 916237 | 4668.99 | 1.35242 | 4(Loss) | true |
| simdjson (ondemand) | 1468.13 | 0.833494 | 501.107ms | 7932 | 2560 | 4.7215e+06 | 5152.5 | 1.07327 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2844.21 | 0.429597 | 286.206ms | 7932 | 4890 | 638368 | 2659.63 | 3.33556 | 1(Win) | true |
| Jsonifier (two-stage) | 2464.34 | 0.761457 | 332.488ms | 7932 | 320 | 174825 | 3069.6 | 0.0782473 | 2(Loss) | true |
| Glaze | 2079.09 | 1.08664 | 418.949ms | 7932 | 160 | 250098 | 3638.4 | 0.263158 | 3(Loss) | true |
| simdjson (ondemand) | 1839.63 | 0.935452 | 471.038ms | 7932 | 80 | 118369 | 4112 | 0.234009 | 4(Loss) | true |
| simdjson (reflection) | 1636.5 | 0.646957 | 420.358ms | 7932 | 320 | 286178 | 4622.4 | 0.95989 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15722.9 | 2.8335 | 52.0522ms | 9249 | 1280 | 323432 | 561 | 0.7431 | 1(Win) | true |
| Glaze | 2401.06 | 2.1831 | 440.808ms | 9249 | 40 | 257271 | 3673.6 | 1.05634 | 2(Loss) | true |
| simdjson (reflection) | 311.306 | 0.48671 | 3007.82ms | 9249 | 1280 | 2.43425e+07 | 28334 | 1.24927 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15642.6 | 1.31706 | 46.945ms | 9249 | 4890 | 269707 | 563.881 | 2.46785 | 1(Win) | true |
| Glaze | 2084.64 | 0.675956 | 410.179ms | 9249 | 2560 | 2.09413e+06 | 4231.2 | 0.731982 | 2(Loss) | true |
| simdjson (reflection) | 324.882 | 0.285477 | 2773.45ms | 9249 | 640 | 3.84468e+06 | 27150 | 0.908361 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 534.021 | 0.13459 | 835.021ms | 4604 | 2560 | 313488 | 8222 | 0.26928 | 1(Win) | true |
| Jsonifier | 502.692 | 0.628931 | 915.234ms | 4604 | 640 | 1.93131e+06 | 8734.4 | 1.27498 | 2(Loss) | true |
| Jsonifier (two-stage) | 464.646 | 0.840852 | 963.174ms | 4604 | 160 | 1.01015e+06 | 9449.6 | 0.819392 | 3(Loss) | true |
| Glaze | 433.591 | 0.26212 | 1095.94ms | 4604 | 160 | 112728 | 10126.4 | 0.0158028 | 4(Loss) | true |
| simdjson (ondemand) | 356.957 | 0.446895 | 1227.4ms | 4604 | 1280 | 3.86775e+06 | 12300.4 | 1.50855 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 725.978 | 0.619122 | 774.097ms | 4604 | 40 | 56083.7 | 6048 | 0.456461 | 1(Win) | true |
| simdjson (reflection) | 640.001 | 0.123812 | 817.525ms | 4604 | 4890 | 352814 | 6860.49 | 0.370521 | 2(Loss) | true |
| Jsonifier (two-stage) | 579.464 | 0.376892 | 911.381ms | 4604 | 2560 | 2.08781e+06 | 7577.2 | 1.10418 | 3(Loss) | true |
| Glaze | 471.487 | 0.265168 | 1061.15ms | 4604 | 4890 | 2.98182e+06 | 9312.48 | 0.268974 | 4(Loss) | true |
| simdjson (ondemand) | 427.712 | 0.124707 | 1204.36ms | 4604 | 4890 | 801420 | 10265.6 | 0.751791 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3081.18 | 0.683562 | 164.77ms | 4918 | 2560 | 277166 | 1522.2 | 0.0262709 | 1(Win) | true |
| simdjson (reflection) | 2083.59 | 0.638491 | 229.592ms | 4918 | 1280 | 264406 | 2251 | 0.714538 | 2(Loss) | true |
| Glaze | 1078.75 | 0.116735 | 412.519ms | 4604 | 4890 | 110392 | 4070.19 | 0.399105 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2890.17 | 1.51772 | 175.806ms | 4918 | 640 | 388234 | 1622.8 | 1.14522 | 1(Win) | true |
| simdjson (reflection) | 2109.84 | 0.405679 | 226.341ms | 4918 | 2560 | 208202 | 2223 | 0 | 2(Loss) | true |
| Glaze | 1158.99 | 0.373521 | 381.465ms | 4604 | 1280 | 256302 | 3788.4 | 0.0211216 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1808 | 0.19548 | 985.311ms | 18245 | 1280 | 453010 | 9623.8 | 0.135264 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 1710.6 | 0.692498 | 1075.86ms | 18245 | 30 | 148850 | 10171.7 | 0.996678 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1708.41 | 0.428894 | 1029.36ms | 18245 | 320 | 610599 | 10184.8 | 0.102217 | 2(Tie) | true |
| Glaze | 1342.08 | 0.129867 | 1316.65ms | 18245 | 1280 | 362859 | 12964.8 | 0.0277598 | 4(Loss) | true |
| simdjson (ondemand) | 1264.62 | 0.216723 | 1386.62ms | 18245 | 4890 | 4.34794e+06 | 13758.9 | 0.544963 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2142.65 | 0.104629 | 956.803ms | 18245 | 2560 | 184813 | 8120.7 | 0.035724 | 1(Win) | true |
| Jsonifier | 2017.75 | 0.113261 | 1007.01ms | 18245 | 4890 | 466473 | 8623.38 | 0.30085 | 2(Loss) | true |
| simdjson (reflection) | 1865.33 | 0.773968 | 1110.68ms | 18245 | 640 | 3.33582e+06 | 9328 | 1.40894 | 3(Loss) | true |
| Glaze | 1524.32 | 0.202523 | 1298.13ms | 18245 | 640 | 342031 | 11414.8 | 0.0665359 | 4(Loss) | true |
| simdjson (ondemand) | 1391.72 | 0.928388 | 1393.12ms | 18245 | 160 | 2.15559e+06 | 12502.4 | 0.566281 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10699.4 | 0.888296 | 223.318ms | 24893 | 640 | 248617 | 2218.8 | 0.307414 | 1(Win) | true |
| Glaze | 2976.18 | 0.584363 | 797.628ms | 24579 | 320 | 677840 | 7876 | 0.213762 | 2(Loss) | true |
| simdjson (reflection) | 293.109 | 0.200059 | 8622.28ms | 24893 | 2560 | 6.72132e+07 | 80993.2 | 0.312135 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11884.2 | 0.505136 | 204.656ms | 24893 | 320 | 32582.5 | 1997.6 | 0.12 | 1(Win) | true |
| Glaze | 3437.18 | 0.252321 | 688.305ms | 24579 | 4890 | 1.4479e+06 | 6819.65 | 0.0403634 | 2(Loss) | true |
| simdjson (reflection) | 265.57 | 0.419881 | 8862.39ms | 24893 | 1280 | 1.80326e+08 | 89392 | 1.04901 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 619.065 | 0.283781 | 774.49ms | 4604 | 2560 | 1.03706e+06 | 7092.5 | 0.740015 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 503.199 | 0.424273 | 886.839ms | 4604 | 320 | 438562 | 8725.6 | 0.156107 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 498.945 | 0.706515 | 898.456ms | 4604 | 320 | 1.23697e+06 | 8800 | 2.34375 | 2(Tie) | true |
| Glaze | 440.764 | 0.80573 | 1093.18ms | 4604 | 160 | 1.03076e+06 | 9961.6 | 0.288277 | 4(Loss) | true |
| simdjson (ondemand) | 302.597 | 0.619959 | 1402.45ms | 4604 | 2560 | 2.0716e+07 | 14510.1 | 0.0268706 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 806.643 | 0.558197 | 741.443ms | 4604 | 320 | 295415 | 5443.2 | 0.561632 | 1(Win) | true |
| Jsonifier (two-stage) | 613.229 | 1.08938 | 879.684ms | 4604 | 640 | 3.89374e+06 | 7160 | 1.56605 | 2(Loss) | true |
| simdjson (reflection) | 595.529 | 0.586171 | 879.503ms | 4604 | 320 | 597672 | 7372.8 | 0.216544 | 3(Loss) | true |
| Glaze | 492.134 | 0.273692 | 1056.66ms | 4604 | 4890 | 2.91566e+06 | 8921.78 | 0.510147 | 4(Loss) | true |
| simdjson (ondemand) | 410.808 | 0.742396 | 1232.59ms | 4604 | 160 | 1.00736e+06 | 10688 | 0.238949 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2221.25 | 0.647301 | 191.124ms | 4918 | 2560 | 478228 | 2111.5 | 0.344535 | 1(Win) | true |
| simdjson (reflection) | 1964.72 | 2.37333 | 261.041ms | 4918 | 80 | 256793 | 2387.2 | 0.539084 | 2(Loss) | true |
| Glaze | 1097.68 | 0.496139 | 456.188ms | 4604 | 40 | 15753.8 | 4000 | 0.160256 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2310.88 | 1.04252 | 187.211ms | 4918 | 320 | 143264 | 2029.6 | 0.914877 | 1(Win) | true |
| simdjson (reflection) | 1964.72 | 2.27947 | 262.35ms | 4918 | 80 | 236884 | 2387.2 | 1.63488 | 2(Loss) | true |
| Glaze | 1104.75 | 0.537142 | 422.521ms | 4604 | 80 | 36459.6 | 3974.4 | 0 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1955.21 | 0.284583 | 967.245ms | 18245 | 160 | 102622 | 8899.2 | 0 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 1816.45 | 0.20666 | 1044.38ms | 18245 | 1280 | 501608 | 9579 | 0.152185 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1806.51 | 0.229208 | 974.053ms | 18245 | 2560 | 1.24769e+06 | 9631.7 | 1.03323 | 2(Tie) | true |
| simdjson (ondemand) | 1237.57 | 0.209115 | 1409.06ms | 18245 | 4890 | 4.22692e+06 | 14059.6 | 0.0925002 | 4(Loss) | true |
| Glaze DID NOT CONVERGE | 1177.97 | 0.415935 | 1506.18ms | 18245 | 1280 | 4.83148e+06 | 14771 | 5.7095 | -(Loss) | false |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2221.4 | 0.416654 | 919.468ms | 18245 | 320 | 340828 | 7832.8 | 0.699797 | 1(Win) | true |
| Jsonifier | 2086.51 | 1.55784 | 935.805ms | 18245 | 80 | 1.35017e+06 | 8339.2 | 1.95618 | 2(Loss) | true |
| simdjson (reflection) | 1887.27 | 0.245713 | 1083.98ms | 18245 | 4890 | 2.5095e+06 | 9219.56 | 1.7073 | 3(Loss) | true |
| simdjson (ondemand) | 1445.69 | 0.309194 | 1352.34ms | 18245 | 1280 | 1.77258e+06 | 12035.6 | 0.374147 | 4(Loss) | true |
| Glaze | 1190.27 | 0.683159 | 1605.54ms | 18245 | 1280 | 1.2766e+07 | 14618.4 | 0.54969 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11108.4 | 0.342736 | 225.433ms | 24893 | 2560 | 137344 | 2137.1 | 0.266007 | 1(Win) | true |
| Glaze | 2698.1 | 0.293705 | 823.398ms | 24579 | 4890 | 3.18379e+06 | 8687.72 | 0.541826 | 2(Loss) | true |
| simdjson (reflection) | 325.953 | 0.149554 | 7913.02ms | 24893 | 30 | 355928 | 72832 | 0.0936439 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12812.2 | 0.411104 | 191.363ms | 24893 | 2560 | 148541 | 1852.9 | 0.253015 | 1(Win) | true |
| Glaze | 3052.45 | 0.657411 | 695.006ms | 24579 | 640 | 1.63112e+06 | 7679.2 | 0.877736 | 2(Loss) | true |
| simdjson (reflection) | 253.909 | 0.426406 | 9165.35ms | 24893 | 1280 | 2.03449e+08 | 93497.4 | 2.38795 | 3(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1148.68 | 0.258926 | 432.397ms | 5094 | 4890 | 586385 | 4229.24 | 0.105459 | 1(Win) | true |
| Jsonifier (two-stage) | 1044.82 | 1.3252 | 493.969ms | 5094 | 160 | 607455 | 4649.6 | 0.553633 | 2(Loss) | true |
| simdjson (reflection) | 797.94 | 0.370586 | 627.178ms | 5094 | 1280 | 651578 | 6088.2 | 0.194194 | 3(Loss) | true |
| Glaze | 660.892 | 0.606697 | 737.545ms | 5094 | 2560 | 5.09145e+06 | 7350.7 | 0.95174 | 4(Loss) | true |
| simdjson (ondemand) | 606.736 | 0.416703 | 780.579ms | 5094 | 1280 | 1.42489e+06 | 8006.8 | 0.396228 | 5(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1659.61 | 0.526727 | 412.615ms | 5094 | 1280 | 304288 | 2927.2 | 0.329038 | 1(Win) | true |
| Jsonifier (two-stage) | 1393.42 | 1.2706 | 495.491ms | 5094 | 160 | 313973 | 3486.4 | 0.0459137 | 2(Loss) | true |
| simdjson (reflection) | 995.278 | 1.20424 | 638.587ms | 5094 | 30 | 103652 | 4881.07 | 0.350877 | 3(Loss) | true |
| Glaze | 943.579 | 0.425344 | 637.035ms | 5094 | 2560 | 1.22767e+06 | 5148.5 | 0.45437 | 4(Loss) | true |
| simdjson (ondemand) | 762.377 | 0.436631 | 745.264ms | 5094 | 2560 | 1.98175e+06 | 6372.2 | 0.169199 | 5(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12001 | 9.6386 | 51.124ms | 5094 | 160 | 243573 | 404.8 | 0.396825 | 1(Win) | true |
| simdjson (reflection) | 7730.77 | 2.34253 | 64.4009ms | 5094 | 2560 | 554732 | 628.4 | 3.01639 | 2(Loss) | true |
| Glaze | 1881.73 | 0.333997 | 258.304ms | 5094 | 4890 | 363577 | 2581.67 | 0.521208 | 3(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11287.6 | 1.91964 | 47.1501ms | 5094 | 4890 | 333779 | 430.384 | 0.299147 | 1(Win) | true |
| simdjson (reflection) | 8560.49 | 1.28471 | 62.5669ms | 5094 | 4890 | 259922 | 567.493 | 2.19572 | 2(Loss) | true |
| Glaze | 2067.95 | 0.83915 | 232.095ms | 5094 | 640 | 248714 | 2349.2 | 0.726842 | 3(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1388.59 | 0.18678 | 580.167ms | 8051 | 4890 | 521586 | 5529.39 | 2.82647 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1375.2 | 0.590934 | 575.691ms | 8051 | 640 | 696665 | 5583.2 | 0.605449 | 1(Tie) | true |
| simdjson (reflection) | 1232.56 | 1.88308 | 665.389ms | 8051 | 30 | 412801 | 6229.33 | 1.61725 | 3(Loss) | true |
| Glaze | 957.97 | 0.53443 | 813.319ms | 8051 | 2560 | 4.69697e+06 | 8014.9 | 0.780857 | 4(Loss) | true |
| simdjson (ondemand) | 876.988 | 0.475025 | 816.242ms | 8051 | 1280 | 2.21389e+06 | 8755 | 0.502801 | 5(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1707.34 | 2.40564 | 539.741ms | 8051 | 30 | 351107 | 4497.07 | 1.31086 | 1(Win) | true |
| Jsonifier | 1567.54 | 2.601 | 576.696ms | 8051 | 30 | 486925 | 4898.13 | 1.59292 | 2(Loss) | true |
| Glaze | 1485 | 0.387831 | 657.114ms | 8051 | 640 | 257344 | 5170.4 | 0.716846 | 3(Loss) | true |
| simdjson (reflection) | 1247.97 | 0.959558 | 675.999ms | 8051 | 1280 | 4.46109e+06 | 6152.4 | 0.872246 | 4(Loss) | true |
| simdjson (ondemand) | 1063.97 | 1.51645 | 810.974ms | 8051 | 640 | 7.66434e+06 | 7216.4 | 1.46794 | 5(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15228.2 | 3.39089 | 64.1651ms | 9255 | 640 | 247209 | 579.6 | 1.29428 | 1(Win) | true |
| Glaze | 2016.14 | 0.582815 | 457.504ms | 9255 | 1280 | 833265 | 4377.8 | 0.640036 | 2(Loss) | true |
| simdjson (reflection) | 304.96 | 0.377355 | 2831.35ms | 9255 | 4890 | 5.83276e+07 | 28942.3 | 0.535116 | 3(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14927.9 | 1.23736 | 60.6792ms | 9255 | 4890 | 261732 | 591.261 | 0.293334 | 1(Win) | true |
| Glaze | 2389.61 | 0.989436 | 355.222ms | 9255 | 320 | 427391 | 3693.6 | 0.151384 | 2(Loss) | true |
| simdjson (reflection) | 303.272 | 0.282215 | 2970.53ms | 9255 | 2560 | 1.72698e+07 | 29103.4 | 1.57546 | 3(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3662.32 | 1.54312 | 80.4401ms | 2889 | 2560 | 345002 | 752.3 | 0.384004 | 1(Win) | true |
| Jsonifier (two-stage) | 3394.48 | 0.78347 | 85.4252ms | 2889 | 4890 | 197744 | 811.661 | 2.28876 | 2(Loss) | true |
| simdjson (reflection) | 3098.13 | 0.892822 | 90.5669ms | 2889 | 4890 | 308272 | 889.299 | 0.0448844 | 3(Loss) | true |
| simdjson (ondemand) | 2856.28 | 0.813566 | 97.6479ms | 2889 | 2560 | 157660 | 964.6 | 1.36612 | 4(Loss) | true |
| Glaze | 2189.77 | 1.43846 | 126.959ms | 2889 | 2560 | 838560 | 1258.2 | 0.678876 | 5(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 3928.34 | 1.28876 | 81.833ms | 2889 | 4890 | 399511 | 701.356 | 2.54881 | 1(Win) | true |
| Jsonifier | 3443.1 | 2.44329 | 82.1709ms | 2889 | 1280 | 489278 | 800.2 | 2.36701 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 3177.45 | 1.4112 | 88.4611ms | 2889 | 2560 | 383315 | 867.1 | 1.13133 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 3065.38 | 1.90838 | 90.409ms | 2889 | 640 | 188293 | 898.8 | 1.39892 | 3(Tie) | true |
| Glaze | 2257.06 | 0.681051 | 129.888ms | 2889 | 4890 | 337968 | 1220.69 | 3.62502 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4296.72 | 1.33944 | 96.1772ms | 3808 | 1280 | 164050 | 845.2 | 2.35675 | 1(Win) | true |
| simdjson (reflection) | 3869.75 | 0.590432 | 96.6881ms | 3808 | 4890 | 150134 | 938.457 | 2.30509 | 2(Loss) | true |
| simdjson (ondemand) | 3718.92 | 0.798193 | 99.6989ms | 3808 | 4890 | 297087 | 976.517 | 0.284185 | 3(Loss) | true |
| Jsonifier | 3565.98 | 1.05568 | 104.765ms | 3808 | 1280 | 147950 | 1018.4 | 1.31783 | 4(Loss) | true |
| Glaze | 2611.9 | 0.952814 | 138.93ms | 3808 | 2560 | 449299 | 1390.4 | 3.83869 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 4082.27 | 1.90246 | 94.2648ms | 3808 | 1280 | 366633 | 889.6 | 0.447628 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4062.18 | 1.71327 | 96.5829ms | 3808 | 640 | 150144 | 894 | 1.0186 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 4032.62 | 0.702323 | 96.6751ms | 3808 | 4890 | 195615 | 900.555 | 0.340346 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 3954.26 | 2.46999 | 96.438ms | 3808 | 640 | 329331 | 918.4 | 0.433651 | 1(Tie) | true |
| Glaze | 2599.55 | 0.637077 | 145.777ms | 3808 | 4890 | 387338 | 1397.01 | 2.53256 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1927.83 | 0.583168 | 148.505ms | 2889 | 4890 | 339666 | 1429.15 | 0.312354 | 1(Win) | true |
| Jsonifier | 1868.92 | 0.985667 | 149.531ms | 2889 | 1280 | 270261 | 1474.2 | 1.61506 | 2(Loss) | true |
| Glaze | 1632.21 | 2.27527 | 164.53ms | 2889 | 160 | 236009 | 1688 | 1.21723 | 3(Loss) | true |
| simdjson (reflection) | 1300.22 | 0.577633 | 214.091ms | 2889 | 1280 | 191768 | 2119 | 0.293449 | 4(Loss) | true |
| simdjson (ondemand) | 1060.98 | 0.418876 | 273.325ms | 2889 | 2560 | 302892 | 2596.8 | 4.45213 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2724.65 | 0.883522 | 130.906ms | 2889 | 40 | 3192.78 | 1011.2 | 0.423729 | 1(Win) | true |
| Jsonifier (two-stage) | 2312.71 | 0.5107 | 135.715ms | 2889 | 4890 | 181007 | 1191.32 | 0.665709 | 2(Loss) | true |
| Glaze | 1914.79 | 0.703444 | 155.765ms | 2889 | 4890 | 500981 | 1438.89 | 1.80328 | 3(Loss) | true |
| simdjson (reflection) | 1409.88 | 0.357125 | 210.886ms | 2889 | 4890 | 238167 | 1954.19 | 0.441287 | 4(Loss) | true |
| simdjson (ondemand) | 1128.89 | 0.61186 | 258.847ms | 2889 | 1280 | 285435 | 2440.6 | 0.718059 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9797.98 | 4.41038 | 30.2881ms | 2963 | 1280 | 207086 | 288.4 | 0.980392 | 1(Win) | true |
| simdjson (reflection) | 8640.31 | 2.07729 | 36.0151ms | 2963 | 4890 | 225689 | 327.041 | 2.11275 | 2(Loss) | true |
| Glaze | 3162.19 | 1.98072 | 92.4731ms | 2963 | 320 | 100250 | 893.6 | 0.0896057 | 3(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11910 | 2.57272 | 26.8559ms | 2963 | 4890 | 182195 | 237.258 | 0.101862 | 1(Win) | true |
| simdjson (reflection) | 9546.51 | 2.2147 | 32.478ms | 2963 | 4890 | 210142 | 295.997 | 0.644926 | 2(Loss) | true |
| Glaze | 3947.11 | 1.30112 | 78.5339ms | 2963 | 2560 | 222115 | 715.9 | 1.39118 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2294.41 | 1.24253 | 159.779ms | 3808 | 640 | 247541 | 1582.8 | 2.30093 | 1(Win) | true |
| Jsonifier (two-stage) | 2135.98 | 0.650544 | 180.61ms | 3808 | 2560 | 313180 | 1700.2 | 2.60082 | 2(Loss) | true |
| Glaze | 2061.06 | 0.408722 | 183.136ms | 3808 | 4890 | 253617 | 1762 | 1.29391 | 3(Loss) | true |
| simdjson (reflection) | 1657.33 | 0.367416 | 225.785ms | 3808 | 4890 | 316959 | 2191.23 | 0.298737 | 4(Loss) | true |
| simdjson (ondemand) | 1351.14 | 0.416314 | 270.75ms | 3808 | 2560 | 320535 | 2687.8 | 0.0744657 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2665.48 | 0.555019 | 157.665ms | 3808 | 4890 | 279620 | 1362.45 | 0.463619 | 1(Win) | true |
| Jsonifier (two-stage) | 2512.83 | 0.510581 | 163.472ms | 3808 | 4890 | 266261 | 1445.22 | 1.39714 | 2(Loss) | true |
| Glaze | 2363.86 | 0.677865 | 172.441ms | 3808 | 2560 | 277638 | 1536.3 | 0.691661 | 3(Loss) | true |
| simdjson (reflection) | 1798.53 | 0.379304 | 213.168ms | 3808 | 2560 | 150167 | 2019.2 | 0.039604 | 4(Loss) | true |
| simdjson (ondemand) | 1410.66 | 1.5812 | 270.726ms | 3808 | 320 | 530243 | 2574.4 | 0.374298 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11934.8 | 5.48945 | 36.6321ms | 4300 | 640 | 227690 | 343.6 | 2.9976 | 1(Win) | true |
| Glaze | 2934.8 | 0.723337 | 143.095ms | 4300 | 2560 | 261517 | 1397.3 | 0.786209 | 2(Loss) | true |
| simdjson (reflection) | 382.224 | 0.286957 | 1071.11ms | 4300 | 2560 | 2.42647e+06 | 10728.8 | 0.171207 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15312.9 | 4.63952 | 30.827ms | 4300 | 1280 | 197596 | 267.8 | 0.667656 | 1(Win) | true |
| Glaze | 3639.1 | 0.446942 | 118.112ms | 4300 | 4890 | 124040 | 1126.87 | 0.550653 | 2(Loss) | true |
| simdjson (reflection) | 422.798 | 0.559494 | 1068.04ms | 4300 | 80 | 235587 | 9699.2 | 0.231481 | 3(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6937.56 | 0.267939 | 6519.17ms | 466906 | 1280 | 3.78552e+07 | 64183.4 | 1.3225 | 1(Win) | true |
| simdjson (ondemand) | 6839.14 | 0.0860706 | 6483.27ms | 466906 | 4890 | 1.53559e+07 | 65107 | 0.878252 | 2(Loss) | true |
| Glaze | 1708.48 | 0.300789 | 7215.96ms | 466906 | 40 | 2.45823e+07 | 260627 | 0.0711622 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7341.86 | 0.198286 | 6415.51ms | 466906 | 1280 | 1.85114e+07 | 60649 | 0.119849 | 1(Win) | true |
| simdjson (ondemand) | 6716.54 | 1.61612 | 6353.15ms | 466906 | 30 | 3.4438e+07 | 66295.5 | 0.410204 | 2(Loss) | true |
| Glaze | 1715.18 | 0.182238 | 7205.73ms | 466906 | 80 | 1.79064e+07 | 259610 | 0.0912972 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3152.24 | 0.530623 | 5731.51ms | 699405 | 40 | 5.04256e+07 | 211597 | 0.00201637 | 1(Win) | true |
| Glaze | 2193.22 | 0.226914 | 7813.73ms | 699405 | 640 | 3.04787e+08 | 304122 | 0.237309 | 2(Loss) | true |
| simdjson (ondemand) | 1404.8 | 0.508429 | 6333.89ms | 767297 | 160 | 1.12222e+09 | 520893 | 4.41914 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3054.67 | 0.218476 | 5609.37ms | 699405 | 320 | 7.28264e+07 | 218356 | 0.213871 | 1(Win) | true |
| Glaze | 2385.35 | 0.306821 | 7668.02ms | 699405 | 160 | 1.17772e+08 | 279626 | 0.77034 | 2(Loss) | true |
| simdjson (ondemand) | 1640.22 | 0.355586 | 5900.49ms | 767297 | 30 | 7.54981e+07 | 446131 | 0.625356 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2234.53 | 0.277876 | 7101.2ms | 631514 | 40 | 2.24365e+07 | 269523 | 0.0767187 | 1(Win) | true |
| Glaze | 2080.49 | 0.104292 | 7909.89ms | 631514 | 640 | 5.83337e+07 | 289479 | 0.365294 | 2(Loss) | true |
