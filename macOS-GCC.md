# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on macOS 25.6.0 using the GCC 16.2.0 compiler).  

Latest results: (Dec 06, 2026)
#### Here are the commits we used:
----
| Jsonifier: [37d34a6](https://github.com/nihilai-collective/Jsonifier/commit/37d34a6)  
| Glaze: [bc55f19d](https://github.com/stephenberry/glaze/commit/bc55f19d)  
| simdjson: [63f98b70f](https://github.com/simdjson/simdjson/commit/63f98b70f)  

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
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2061.81 | 2.34175 | 42.8552ms | 905 | 2560 | 245990 | 418.6 | 0.993377 | 1(Win) | true |
| Glaze | 1445.26 | 1.51354 | 65.0112ms | 905 | 4890 | 399485 | 597.176 | 4.23744 | 2(Loss) | true |
| simdjson (reflection) | 797.077 | 1.92502 | 114.841ms | 905 | 640 | 278065 | 1082.8 | 1.92018 | 3(Loss) | true |
| simdjson (ondemand) | 451.21 | 0.61782 | 199.071ms | 905 | 640 | 89380.6 | 1912.8 | 0.631313 | 4(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1878.7 | 3.04894 | 50.2098ms | 905 | 1280 | 251125 | 459.4 | 0.0435161 | 1(Win) | true |
| Glaze | 1527.2 | 1.27764 | 58.3759ms | 905 | 4890 | 254937 | 565.137 | 0.755396 | 2(Loss) | true |
| simdjson (reflection) | 887.572 | 0.693665 | 101.932ms | 905 | 2560 | 116474 | 972.4 | 0.45045 | 3(Loss) | true |
| simdjson (ondemand) | 389.334 | 1.23415 | 240.475ms | 905 | 320 | 239519 | 2216.8 | 1.73759 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1917.95 | 4.39554 | 51.1921ms | 905 | 640 | 250397 | 450 | 0.626118 | 1(Win) | true |
| simdjson (reflection) DID NOT CONVERGE | 183.01 | 0.936776 | 416.622ms | 905 | 320 | 624553 | 4716 | 7.18182 | -(Loss) | false |
| Glaze | 125.309 | 0.413156 | 729.642ms | 905 | 640 | 518256 | 6887.6 | 0.410642 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3095.68 | 6.41473 | 37.9469ms | 905 | 640 | 204702 | 278.8 | 2.19941 | 1(Win) | true |
| simdjson (reflection) | 2307.07 | 2.5678 | 49.097ms | 905 | 2560 | 236231 | 374.1 | 1.76823 | 2(Loss) | true |
| Glaze | 725.151 | 0.720115 | 133.443ms | 905 | 2560 | 188054 | 1190.2 | 2.10561 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 811.033 | 0.392223 | 222.486ms | 1811 | 4890 | 341142 | 2129.51 | 1.41981 | 1(Win) | true |
| Jsonifier | 768.72 | 0.539113 | 222.635ms | 1811 | 4890 | 717414 | 2246.73 | 1.05826 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 258.239 | 1.12806 | 663.022ms | 1811 | 160 | 910703 | 6688 | 1.11272 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 255.227 | 1.36562 | 693.205ms | 1811 | 30 | 256193 | 6766.93 | 0.379747 | 3(Tie) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 974.224 | 3.74237 | 192.022ms | 1811 | 40 | 176065 | 1772.8 | 0.362319 | 1(Win) | true |
| Jsonifier | 877.906 | 0.623308 | 188.495ms | 1811 | 2560 | 384934 | 1967.3 | 1.12573 | 2(Loss) | true |
| simdjson (ondemand) | 313.882 | 0.219035 | 600.135ms | 1811 | 2560 | 371855 | 5502.4 | 0.904081 | 3(Loss) | true |
| simdjson (reflection) | 276.496 | 1.25207 | 667.574ms | 1811 | 40 | 244668 | 6246.4 | 0.947226 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 333.419 | 0.941979 | 645.998ms | 1997 | 80 | 231605 | 5712 | 0.27933 | 1(Win) | true |
| Jsonifier | 311.884 | 0.524392 | 582.716ms | 1997 | 1280 | 1.31248e+06 | 6106.4 | 3.23235 | 2(Loss) | true |
| Glaze | 203.816 | 0.281895 | 890.822ms | 1798 | 2560 | 1.43985e+06 | 8413 | 0.552182 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1172.71 | 2.53536 | 159.448ms | 1997 | 160 | 271251 | 1624 | 0.0984252 | 1(Win) | true |
| simdjson (reflection) | 924.598 | 0.619157 | 216.513ms | 1997 | 2560 | 416382 | 2059.8 | 0.980488 | 2(Loss) | true |
| Glaze | 567.558 | 0.743638 | 287.874ms | 1798 | 640 | 323044 | 3021.2 | 0.905274 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 962.825 | 0.535916 | 124.734ms | 1313 | 4890 | 237541 | 1300.52 | 1.02573 | 1(Win) | true |
| Glaze | 843.805 | 0.497562 | 152.4ms | 1313 | 4890 | 266594 | 1483.96 | 0.744221 | 2(Loss) | true |
| simdjson (reflection) | 607.562 | 0.319276 | 210.55ms | 1313 | 4890 | 211734 | 2060.98 | 0.078385 | 3(Loss) | true |
| simdjson (ondemand) | 311.053 | 0.553918 | 443.549ms | 1313 | 80 | 39777.9 | 4025.6 | 0.631912 | 4(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1426 | 0.84562 | 92.876ms | 1313 | 2560 | 141149 | 878.1 | 0.0796541 | 1(Win) | true |
| Glaze | 844.694 | 0.69753 | 152.267ms | 1313 | 2560 | 273714 | 1482.4 | 3.08762 | 2(Loss) | true |
| simdjson (reflection) | 774.086 | 0.452348 | 169.376ms | 1313 | 4890 | 261822 | 1617.62 | 1.59287 | 3(Loss) | true |
| simdjson (ondemand) | 281.394 | 0.396412 | 432.88ms | 1313 | 2560 | 796589 | 4449.9 | 0.313345 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 797.665 | 0.905258 | 161.541ms | 1313 | 1280 | 258490 | 1569.8 | 5.4123 | -(Win) | false |
| simdjson (reflection) | 282.011 | 0.206816 | 468.596ms | 1313 | 4890 | 412359 | 4440.16 | 0.651996 | 2(Loss) | true |
| Glaze | 173.472 | 0.333476 | 752.783ms | 1313 | 2560 | 1.48334e+06 | 7218.3 | 0.561438 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2372.4 | 1.36111 | 63.7601ms | 1313 | 4890 | 252377 | 527.81 | 0.992267 | 1(Win) | true |
| simdjson (reflection) DID NOT CONVERGE | 2074.28 | 1.2862 | 69.6079ms | 1313 | 4890 | 294798 | 603.668 | 7.91346 | -(Loss) | false |
| Glaze | 1125.65 | 1.15307 | 141.744ms | 1313 | 640 | 105297 | 1112.4 | 0.251076 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1002.53 | 0.439061 | 452.565ms | 4215 | 80 | 24793.8 | 4009.6 | 0.238854 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 645.098 | 0.339955 | 679.724ms | 4215 | 1280 | 574374 | 6231.2 | 1.50481 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 638.297 | 1.99995 | 619.704ms | 4215 | 40 | 634523 | 6297.6 | 0.539084 | 2(Tie) | true |
| simdjson (ondemand) | 461.466 | 0.245375 | 883.842ms | 4215 | 4890 | 2.23402e+06 | 8710.81 | 1.32753 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1727.88 | 0.601913 | 339.87ms | 4215 | 1280 | 250984 | 2326.4 | 0.137741 | 1(Win) | true |
| Glaze | 1014.27 | 1.29464 | 501.625ms | 4215 | 160 | 421221 | 3963.2 | 0.937245 | 2(Loss) | true |
| simdjson (reflection) | 863.531 | 0.454259 | 585.689ms | 4215 | 1280 | 572344 | 4655 | 0.192967 | 3(Loss) | true |
| simdjson (ondemand) | 702.26 | 0.549981 | 716.57ms | 4215 | 320 | 317135 | 5724 | 0.597388 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 817.774 | 0.184746 | 516.906ms | 4215 | 4890 | 403261 | 4915.46 | 0.480609 | 1(Win) | true |
| simdjson (reflection) | 784.247 | 0.627021 | 547.682ms | 4215 | 320 | 330525 | 5125.6 | 1.12058 | 2(Loss) | true |
| Glaze | 502.888 | 0.344182 | 807.898ms | 4215 | 2560 | 1.93762e+06 | 7993.3 | 0.365218 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 5361.08 | 1.15408 | 87.0228ms | 4215 | 2560 | 191692 | 749.8 | 0.347966 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5190.78 | 3.05501 | 96.6331ms | 4215 | 320 | 179104 | 774.4 | 0.623701 | 1(Tie) | true |
| Glaze | 2576.75 | 0.925995 | 180.9ms | 4215 | 1280 | 267101 | 1560 | 1.46539 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1092.15 | 1.57584 | 104.927ms | 1213 | 320 | 89151.6 | 1059.2 | 0.301205 | 1(Win) | true |
| Glaze STATISTICAL TIE | 693.197 | 2.34396 | 154.833ms | 1213 | 160 | 244809 | 1668.8 | 0.477099 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 682.724 | 0.85035 | 180.751ms | 1213 | 1280 | 265728 | 1694.4 | 0.617577 | 2(Tie) | true |
| simdjson (ondemand) | 287.82 | 0.351781 | 441.932ms | 1213 | 160 | 31984.9 | 4019.2 | 0.0795545 | 4(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1730.78 | 1.02557 | 75.1411ms | 1213 | 4890 | 229764 | 668.375 | 1.75296 | 1(Win) | true |
| Glaze | 808.843 | 1.02748 | 134.074ms | 1213 | 1280 | 276408 | 1430.2 | 2.09474 | 2(Loss) | true |
| simdjson (reflection) | 759.445 | 0.524581 | 159.902ms | 1213 | 4890 | 312222 | 1523.23 | 1.50494 | 3(Loss) | true |
| simdjson (ondemand) | 276.788 | 0.453985 | 429.133ms | 1213 | 1280 | 460809 | 4179.4 | 0.582403 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 868.278 | 0.755374 | 136.719ms | 1213 | 2560 | 259280 | 1332.3 | 2.03676 | 1(Win) | true |
| simdjson (reflection) | 230.11 | 1.11043 | 506.199ms | 1213 | 320 | 997205 | 5027.2 | 3.25337 | 2(Loss) | true |
| Glaze | 145.882 | 0.337112 | 781.359ms | 1213 | 4890 | 3.49444e+06 | 7929.77 | 1.85045 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 2512.43 | 1.60228 | 56.0819ms | 1213 | 4890 | 266147 | 460.434 | 2.18232 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2458.21 | 1.76845 | 58.677ms | 1213 | 4890 | 338673 | 470.59 | 0.277649 | 1(Tie) | true |
| Glaze | 1026.27 | 1.70452 | 134.067ms | 1213 | 320 | 118129 | 1127.2 | 0.0710227 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1079.89 | 0.124731 | 8524.91ms | 94653 | 1280 | 1.39145e+07 | 83590 | 0.135607 | 1(Win) | true |
| Jsonifier (two-stage) | 1061.55 | 0.290517 | 8956.44ms | 94653 | 30 | 1.83086e+06 | 85034.7 | 0.747012 | 2(Loss) | true |
| Glaze | 1044.43 | 0.267649 | 8935.08ms | 94653 | 1280 | 6.84931e+07 | 86427.8 | 1.46231 | 3(Loss) | true |
| simdjson (reflection) | 948.386 | 0.361774 | 5245.53ms | 94653 | 40 | 4.74279e+06 | 95180.8 | 0.125358 | 4(Loss) | true |
| simdjson (ondemand) | 729.258 | 0.839319 | 5622.05ms | 94653 | 160 | 1.72695e+08 | 123781 | 0.18778 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1744.49 | 0.0784407 | 7360.44ms | 94653 | 4890 | 8.05606e+06 | 51744.6 | 0.122511 | 1(Win) | true |
| Glaze | 1704.3 | 0.088645 | 7431.61ms | 94653 | 4890 | 1.07794e+07 | 52965 | 0.587093 | 2(Loss) | true |
| Jsonifier (two-stage) | 1596.63 | 0.501576 | 7578.55ms | 94653 | 320 | 2.57327e+07 | 56536.8 | 0.798709 | 3(Loss) | true |
| simdjson (reflection) | 1173.72 | 0.111862 | 5256.85ms | 94653 | 1280 | 9.47368e+06 | 76908 | 0.121331 | 4(Loss) | true |
| simdjson (ondemand) | 1027.57 | 0.198724 | 5356.5ms | 94653 | 320 | 9.75209e+06 | 87846.4 | 0.145921 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11178.4 | 0.759396 | 791.065ms | 94653 | 320 | 1.20335e+06 | 8075.2 | 0.798882 | 1(Win) | true |
| simdjson (reflection) | 10228 | 0.763124 | 965.672ms | 94653 | 40 | 181442 | 8825.6 | 0.0724638 | 2(Loss) | true |
| Glaze | 4811.38 | 0.408436 | 1944.77ms | 94653 | 2560 | 1.50321e+07 | 18761.4 | 2.02106 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12619.6 | 0.307971 | 766.461ms | 94653 | 1280 | 621163 | 7153 | 1.11424 | 1(Win) | true |
| simdjson (reflection) | 9637.85 | 0.295235 | 991.921ms | 94653 | 1280 | 978713 | 9366 | 0.317039 | 2(Loss) | true |
| Glaze | 6155.09 | 0.586178 | 1502.46ms | 94653 | 160 | 1.18244e+06 | 14665.6 | 0.972342 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1247.8 | 0.139419 | 5096.95ms | 124597 | 2560 | 4.51242e+07 | 95227.3 | 0.150884 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1195.14 | 0.142929 | 5131.99ms | 124597 | 2560 | 5.16964e+07 | 99423.4 | 1.01451 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1192.7 | 0.841491 | 5313.63ms | 124597 | 30 | 2.10849e+07 | 99626.7 | 0.417946 | 2(Tie) | true |
| simdjson (reflection) | 1160.69 | 0.129326 | 5499.17ms | 124597 | 30 | 525870 | 102374 | 0.249439 | 4(Loss) | true |
| simdjson (ondemand) | 979.662 | 0.181244 | 6064.53ms | 124597 | 2560 | 1.23717e+08 | 121292 | 0.305153 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1903.38 | 0.131136 | 8695.59ms | 124597 | 640 | 4.28934e+06 | 62428.4 | 0.105609 | 1(Win) | true |
| Jsonifier | 1853.73 | 0.131392 | 8809.78ms | 124597 | 4890 | 3.4687e+07 | 64100.5 | 0.2788 | 2(Loss) | true |
| Jsonifier (two-stage) | 1675.42 | 0.221834 | 8973.74ms | 124597 | 4890 | 1.2104e+08 | 70922.4 | 0.348648 | 3(Loss) | true |
| simdjson (reflection) | 1391.14 | 0.277523 | 5658.37ms | 124597 | 1280 | 7.19256e+07 | 85415.8 | 1.08554 | 4(Loss) | true |
| simdjson (ondemand) | 1359.79 | 0.196804 | 5794.14ms | 124597 | 2560 | 7.57151e+07 | 87385 | 1.31854 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12083.2 | 0.471779 | 1052.82ms | 136037 | 1280 | 3.28425e+06 | 10736.8 | 0.276449 | 1(Win) | true |
| Glaze | 4661.44 | 0.0761356 | 2909.6ms | 136076 | 2560 | 1.15011e+06 | 27839.5 | 0.776622 | 2(Loss) | true |
| simdjson (reflection) | 360.289 | 0.249894 | 9217.62ms | 136037 | 1280 | 1.03641e+09 | 360086 | 1.23158 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12911 | 0.293733 | 1018.11ms | 136037 | 2560 | 2.23017e+06 | 10048.4 | 0.778273 | 1(Win) | true |
| Glaze | 4869.87 | 0.462871 | 2672.6ms | 136076 | 640 | 9.73711e+06 | 26648 | 0.659092 | 2(Loss) | true |
| simdjson (reflection) | 355.341 | 0.281 | 9548.94ms | 136037 | 640 | 6.73623e+08 | 365100 | 2.72932 | 3(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 613.151 | 1.35581 | 5012.77ms | 2251027 | 40 | 9.01337e+10 | 3.50117e+06 | 3.23641 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 608.845 | 0.631976 | 5299.57ms | 2251027 | 30 | 1.4896e+10 | 3.52593e+06 | 3.68392 | 1(Tie) | true |
| Jsonifier (two-stage) | 574.896 | 0.376929 | 5661.72ms | 2251027 | 80 | 1.58486e+10 | 3.73415e+06 | 4.2201 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 541.669 | 1.11052 | 6006.23ms | 2251027 | 30 | 5.81124e+10 | 3.9632e+06 | 0.199627 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 541.107 | 1.14427 | 5473.89ms | 2251027 | 30 | 6.18261e+10 | 3.96733e+06 | 2.00087 | 4(Tie) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 786.751 | 0.47815 | 5020.67ms | 2251027 | 80 | 1.36177e+10 | 2.72862e+06 | 0.753172 | 1(Win) | true |
| Glaze | 731.316 | 0.626536 | 5485.97ms | 2251027 | 30 | 1.01476e+10 | 2.93546e+06 | 1.77687 | 2(Loss) | true |
| simdjson (reflection) | 703.454 | 0.694526 | 5272.62ms | 2251027 | 30 | 1.34769e+10 | 3.05172e+06 | 0.374414 | 3(Loss) | true |
| Jsonifier (two-stage) | 663.636 | 0.852547 | 5885.61ms | 2251027 | 30 | 2.28171e+10 | 3.23482e+06 | 3.69391 | 4(Loss) | true |
| simdjson (ondemand) | 624.811 | 0.65748 | 6056.54ms | 2251027 | 30 | 1.53091e+10 | 3.43584e+06 | 3.54904 | 5(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1970.18 | 1.03014 | 6460.63ms | 2090326 | 30 | 3.25935e+09 | 1.01183e+06 | 0.380586 | 1(Win) | true |
| Jsonifier | 1831.05 | 0.347152 | 7072.04ms | 2090326 | 320 | 4.57104e+09 | 1.08871e+06 | 2.52915 | 2(Loss) | true |
| Glaze | 1617.33 | 0.718439 | 7789.53ms | 2090234 | 30 | 2.35231e+09 | 1.23253e+06 | 0.19486 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1931.66 | 0.953885 | 6433.99ms | 2090326 | 80 | 7.75264e+09 | 1.03201e+06 | 0.327294 | 1(Win) | true |
| Jsonifier | 1776.12 | 0.286336 | 7037.8ms | 2090326 | 320 | 3.3051e+09 | 1.12238e+06 | 0.0248695 | 2(Loss) | true |
| Glaze | 1737.82 | 0.333295 | 7382.46ms | 2090234 | 160 | 2.33862e+09 | 1.14707e+06 | 0.00460281 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1301.01 | 0.478011 | 6027.06ms | 5373214 | 40 | 1.41788e+10 | 3.9387e+06 | 1.60364 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1209.81 | 0.815571 | 6589.21ms | 5373214 | 30 | 3.57998e+10 | 4.23563e+06 | 2.86514 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1209.58 | 1.16572 | 6143.78ms | 5373214 | 40 | 9.75552e+10 | 4.23643e+06 | 1.44315 | 2(Tie) | true |
| simdjson (ondemand) | 1174.56 | 0.759274 | 6963.06ms | 5373214 | 40 | 4.38911e+10 | 4.36275e+06 | 3.35437 | 4(Loss) | true |
| Glaze | 1121.74 | 1.16365 | 6952.38ms | 5373214 | 30 | 8.47708e+10 | 4.56815e+06 | 0.364464 | 5(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1540.1 | 0.38765 | 6004.2ms | 5373214 | 80 | 1.33088e+10 | 3.32724e+06 | 0.356928 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1437.67 | 0.650805 | 6201.79ms | 5373214 | 80 | 4.30469e+10 | 3.5643e+06 | 0.26131 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1418.24 | 0.871581 | 6461.3ms | 5373214 | 30 | 2.97515e+10 | 3.61315e+06 | 3.41849 | 2(Tie) | true |
| simdjson (ondemand) | 1331.08 | 0.68966 | 6862.49ms | 5373214 | 80 | 5.63921e+10 | 3.84972e+06 | 0.266034 | 4(Loss) | true |
| Glaze | 1253.51 | 0.821207 | 7144.62ms | 5373214 | 80 | 9.01588e+10 | 4.08796e+06 | 0.0337267 | 5(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5470.11 | 0.15728 | 7657.87ms | 6661989 | 320 | 1.06785e+09 | 1.16147e+06 | 2.26683 | 1(Win) | true |
| Glaze | 3432.95 | 0.311495 | 5981.6ms | 6661897 | 80 | 2.6586e+09 | 1.85068e+06 | 1.49024 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 346.225 | 0.621872 | 5896.11ms | 6661989 | 30 | 3.90675e+11 | 1.83504e+07 | 5.92507 | -(Loss) | false |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5432.84 | 0.584412 | 7712.67ms | 6661989 | 80 | 3.73665e+09 | 1.16944e+06 | 0.324842 | 1(Win) | true |
| Glaze | 3744.92 | 0.268401 | 5241ms | 6661897 | 160 | 3.3174e+09 | 1.69651e+06 | 1.69717 | 2(Loss) | true |
| simdjson (reflection) | 314.652 | 1.20784 | 5787.95ms | 6661989 | 30 | 1.78438e+12 | 2.01917e+07 | 4.99595 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2095.04 | 0.247351 | 5678.46ms | 500299 | 1280 | 4.06173e+08 | 227739 | 0.0197634 | 1(Win) | true |
| Jsonifier (two-stage) | 1372.18 | 0.467279 | 9618.92ms | 500299 | 160 | 4.22389e+08 | 347712 | 1.42533 | 2(Loss) | true |
| Glaze | 1240.18 | 0.186691 | 9577.55ms | 500299 | 1280 | 6.60305e+08 | 384719 | 0.288054 | 3(Loss) | true |
| simdjson (reflection) | 1054.31 | 0.431685 | 5565.25ms | 500299 | 160 | 6.10626e+08 | 452544 | 0.258054 | 4(Loss) | true |
| simdjson (ondemand) | 1039.49 | 0.554114 | 6052.27ms | 500299 | 320 | 2.06998e+09 | 458997 | 0.630005 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2792.17 | 0.27289 | 5543.01ms | 500299 | 320 | 6.95824e+07 | 170878 | 0.657638 | 1(Win) | true |
| Glaze | 1602.85 | 0.279431 | 9206.6ms | 500299 | 40 | 2.76746e+07 | 297670 | 0.0839215 | 2(Loss) | true |
| Jsonifier (two-stage) | 1548.29 | 0.692622 | 8697.39ms | 500299 | 160 | 7.28902e+08 | 308162 | 2.57283 | 3(Loss) | true |
| simdjson (reflection) | 1310.78 | 0.0839896 | 5185.87ms | 500299 | 320 | 2.9909e+07 | 363999 | 0.0349573 | 4(Loss) | true |
| simdjson (ondemand) | 1072.74 | 0.899501 | 5826.87ms | 500299 | 80 | 1.28044e+09 | 444768 | 3.38902 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9546.11 | 0.180819 | 5175.25ms | 500299 | 320 | 2.61362e+06 | 49980.8 | 0.00960277 | 1(Win) | true |
| simdjson (reflection) | 9241.97 | 0.258682 | 6071.7ms | 500299 | 80 | 1.42677e+06 | 51625.6 | 0.192523 | 2(Loss) | true |
| Glaze | 2228.95 | 0.0864835 | 5564.57ms | 500299 | 320 | 1.09667e+07 | 214057 | 0.383098 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9605.03 | 0.0899861 | 5219.69ms | 500299 | 1280 | 2.55754e+06 | 49674.2 | 0.0245661 | 1(Win) | true |
| simdjson (reflection) | 7642.27 | 0.805511 | 6049.59ms | 500299 | 160 | 4.04648e+07 | 62432 | 0.920753 | 2(Loss) | true |
| Glaze | 2361.28 | 0.123071 | 5297.06ms | 500299 | 160 | 9.89453e+06 | 202061 | 0.011087 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3020.54 | 0.257026 | 9264.75ms | 1151920 | 640 | 5.59257e+08 | 363696 | 0.433858 | 1(Win) | true |
| Jsonifier (two-stage) | 2996.54 | 0.0641895 | 9542.31ms | 1151920 | 640 | 3.54416e+07 | 366608 | 0.209593 | 2(Loss) | true |
| simdjson (reflection) | 2260.34 | 0.129556 | 6294.62ms | 1151920 | 80 | 3.17178e+07 | 486013 | 0.0494058 | 3(Loss) | true |
| simdjson (ondemand) | 2016.67 | 0.631837 | 6879.21ms | 1151920 | 80 | 9.47714e+08 | 544739 | 0.872848 | 4(Loss) | true |
| Glaze | 1674.72 | 1.26217 | 8060.87ms | 1151920 | 30 | 2.05645e+09 | 655966 | 0.066389 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3554.68 | 0.416443 | 8933.35ms | 1151920 | 160 | 2.65018e+08 | 309045 | 0.124927 | 1(Win) | true |
| Jsonifier (two-stage) | 3415.4 | 0.15441 | 9413.01ms | 1151920 | 80 | 1.97335e+07 | 321648 | 0.138097 | 2(Loss) | true |
| simdjson (reflection) | 2468.76 | 0.0602138 | 6214.84ms | 1151920 | 640 | 4.59473e+07 | 444984 | 0.0416022 | 3(Loss) | true |
| simdjson (ondemand) | 2455.24 | 0.0868295 | 6254.03ms | 1151920 | 160 | 2.41497e+07 | 447434 | 0.055816 | 4(Loss) | true |
| Glaze | 1919.67 | 0.355261 | 7996.48ms | 1151920 | 640 | 2.64524e+09 | 572262 | 1.81807 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 19058.8 | 0.155804 | 7337.23ms | 1439562 | 320 | 4.03067e+06 | 72033.6 | 0.00444217 | 1(Win) | true |
| Glaze | 3946.51 | 0.0764582 | 9011.1ms | 1439584 | 1280 | 9.05535e+07 | 347875 | 0.106128 | 2(Loss) | true |
| simdjson (reflection) | 360.087 | 0.0837573 | 5732.19ms | 1439562 | 80 | 8.15795e+08 | 3.81261e+06 | 0.117979 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 19143.8 | 0.222893 | 7307.5ms | 1439562 | 160 | 4.08806e+06 | 71713.6 | 0.00223115 | 1(Win) | true |
| Glaze | 4576.96 | 0.0575029 | 7676.63ms | 1439584 | 640 | 1.90405e+07 | 299958 | 0.0232087 | 2(Loss) | true |
| simdjson (reflection) | 360.42 | 0.107738 | 5850.68ms | 1439562 | 40 | 6.73656e+08 | 3.80909e+06 | 0.0323261 | 3(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1871.58 | 0.257682 | 2996.99ms | 56369 | 40 | 219125 | 28723.2 | 0.0297 | 1(Win) | true |
| Glaze | 1503.35 | 0.0539887 | 3621.01ms | 56369 | 4890 | 1.82253e+06 | 35758.5 | 0.233132 | 2(Loss) | true |
| Jsonifier (two-stage) | 1441.23 | 0.151463 | 3741.1ms | 56369 | 2560 | 8.17085e+06 | 37299.8 | 0.0531116 | 3(Loss) | true |
| simdjson (reflection) | 1163.88 | 0.103453 | 4655.14ms | 56369 | 1280 | 2.92254e+06 | 46188.2 | 0.0670717 | 4(Loss) | true |
| simdjson (ondemand) | 1027.64 | 0.265784 | 5762.39ms | 56369 | 160 | 3.09301e+06 | 52312 | 0.0949057 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2539.91 | 0.148133 | 2630.63ms | 56369 | 640 | 629110 | 21165.2 | 0.0397035 | 1(Win) | true |
| Glaze | 2044.2 | 0.312517 | 3159.25ms | 56369 | 160 | 1.08068e+06 | 26297.6 | 0.0121669 | 2(Loss) | true |
| Jsonifier (two-stage) | 1841.02 | 0.246026 | 3426.18ms | 56369 | 320 | 1.6515e+06 | 29200 | 0.158652 | 3(Loss) | true |
| simdjson (reflection) | 1327.38 | 0.231609 | 4591.43ms | 56369 | 30 | 263952 | 40499.2 | 0.0210748 | 4(Loss) | true |
| simdjson (ondemand) | 1225.51 | 0.420295 | 4993.65ms | 56369 | 40 | 1.35962e+06 | 43865.6 | 0.203844 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13517.8 | 0.204134 | 410.18ms | 56369 | 640 | 42177.3 | 3976.8 | 0.0201126 | 1(Win) | true |
| simdjson (reflection) | 9972.11 | 0.217969 | 550.975ms | 56369 | 2560 | 353455 | 5390.8 | 0.73654 | 2(Loss) | true |
| Glaze | 2889.45 | 0.447196 | 1943.59ms | 56369 | 40 | 276890 | 18604.8 | 0.0114679 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12199.9 | 1.22269 | 405.357ms | 56369 | 160 | 464430 | 4406.4 | 0.731529 | 1(Win) | true |
| simdjson (reflection) | 10947.7 | 0.23174 | 493.933ms | 56369 | 2560 | 331493 | 4910.4 | 0.0325945 | 2(Loss) | true |
| Glaze | 3246 | 0.162763 | 1694.22ms | 56369 | 1280 | 930044 | 16561.2 | 0.268817 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1954.54 | 0.0751158 | 4246.18ms | 83958 | 2560 | 2.42403e+06 | 40965.5 | 0.198553 | 1(Win) | true |
| Jsonifier | 1776.07 | 0.258325 | 4536.77ms | 83958 | 2560 | 3.472e+07 | 45082 | 0.637551 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1617.21 | 0.387178 | 4910.53ms | 83958 | 640 | 2.35176e+07 | 49510.4 | 1.52064 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1613.1 | 0.0547287 | 5058.16ms | 83958 | 4890 | 3.60864e+06 | 49636.6 | 0.207778 | 3(Tie) | true |
| simdjson (ondemand) | 1434.22 | 0.0639657 | 5755.44ms | 83958 | 4890 | 6.23587e+06 | 55827.3 | 0.104825 | 5(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2424.95 | 0.0674543 | 3777.77ms | 83958 | 2560 | 1.26992e+06 | 33018.6 | 0.00484599 | 1(Win) | true |
| Jsonifier | 2348.27 | 0.405998 | 3815.8ms | 83958 | 320 | 6.13231e+06 | 34096.8 | 0.792224 | 2(Loss) | true |
| Glaze | 2256.16 | 0.13972 | 4229.39ms | 83958 | 2560 | 6.29417e+06 | 35488.8 | 1.39425 | 3(Loss) | true |
| simdjson (reflection) | 1803.39 | 0.0654291 | 4942.71ms | 83958 | 4890 | 4.12662e+06 | 44398.8 | 0.0365653 | 4(Loss) | true |
| simdjson (ondemand) | 1717.33 | 0.0731471 | 5150.26ms | 83958 | 2560 | 2.97748e+06 | 46623.8 | 0.121115 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15699.5 | 0.13762 | 581.746ms | 94370 | 4890 | 304347 | 5732.57 | 0.448006 | 1(Win) | true |
| Glaze | 2518.56 | 0.103097 | 3836.14ms | 94370 | 1280 | 1.73727e+06 | 35734 | 0.0784182 | 2(Loss) | true |
| simdjson (reflection) | 362.952 | 0.218454 | 6798.46ms | 94370 | 30 | 8.80261e+06 | 247962 | 0.144748 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16491.8 | 0.153911 | 550.997ms | 94370 | 4890 | 344968 | 5457.15 | 0.00833344 | 1(Win) | true |
| Glaze | 2656.01 | 0.245172 | 3443.51ms | 94370 | 640 | 4.41705e+06 | 33884.8 | 1.15286 | 2(Loss) | true |
| simdjson (reflection) | 299.791 | 0.197166 | 7661.06ms | 94370 | 1280 | 4.48438e+08 | 300203 | 1.38198 | 3(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1464.42 | 0.516192 | 3874.12ms | 53331 | 30 | 964208 | 34730.7 | 1.33333 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1371.01 | 0.413604 | 4122.96ms | 53331 | 1280 | 3.0134e+07 | 37097 | 0.239337 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1349.23 | 1.47785 | 3772.67ms | 53331 | 40 | 1.2414e+07 | 37696 | 0.708024 | 2(Tie) | true |
| simdjson (reflection) | 1213.92 | 0.647099 | 4204.17ms | 53331 | 320 | 2.35218e+07 | 41897.6 | 1.789 | 4(Loss) | true |
| simdjson (ondemand) | 972.37 | 1.01712 | 4764.14ms | 53331 | 160 | 4.52853e+07 | 52305.6 | 2.81482 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2094.33 | 1.35406 | 3176.63ms | 53331 | 80 | 8.65033e+06 | 24284.8 | 0.432957 | 1(Win) | true |
| Jsonifier (two-stage) | 1700.27 | 0.214937 | 3543.88ms | 53331 | 4890 | 2.02141e+07 | 29913.1 | 0.447452 | 2(Loss) | true |
| Glaze | 1662.65 | 0.271392 | 3827.21ms | 53331 | 4890 | 3.37023e+07 | 30589.9 | 0.186947 | 3(Loss) | true |
| simdjson (reflection) | 1555.78 | 0.224662 | 3994.98ms | 53331 | 40 | 215765 | 32691.2 | 0.130344 | 4(Loss) | true |
| simdjson (ondemand) | 1382.57 | 0.333658 | 4301.37ms | 53331 | 1280 | 1.9284e+07 | 36786.8 | 0.423678 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16488.8 | 0.301861 | 343.574ms | 58581 | 2560 | 267789 | 3388.2 | 0.0707839 | 1(Win) | true |
| simdjson (reflection) | 12053.9 | 0.476999 | 469.675ms | 58581 | 640 | 312807 | 4634.8 | 0.077613 | 2(Loss) | true |
| Glaze | 3896.36 | 0.0714414 | 1482.8ms | 58581 | 4890 | 513103 | 14338.3 | 0.0516609 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17631.5 | 0.258715 | 320.914ms | 58581 | 2560 | 172035 | 3168.6 | 0.471165 | 1(Win) | true |
| simdjson (reflection) | 12700.6 | 0.368937 | 448.48ms | 58581 | 1280 | 337120 | 4398.8 | 0.308222 | 2(Loss) | true |
| Glaze | 4795.63 | 0.328931 | 1181.56ms | 58581 | 160 | 234938 | 11649.6 | 0.123457 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1748.2 | 0.0624471 | 3717.8ms | 65103 | 4890 | 2.40522e+06 | 35514.9 | 0.445437 | 1(Win) | true |
| Glaze | 1716.93 | 0.122554 | 3700.79ms | 65103 | 640 | 1.25698e+06 | 36161.6 | 0.0354092 | 2(Loss) | true |
| Jsonifier (two-stage) | 1682.49 | 0.0787042 | 4172.51ms | 65103 | 2560 | 2.15939e+06 | 36901.8 | 0.805879 | 3(Loss) | true |
| simdjson (reflection) | 1372.53 | 0.281554 | 4780.02ms | 65103 | 640 | 1.03816e+07 | 45235.6 | 0.847829 | 4(Loss) | true |
| simdjson (ondemand) | 1285.89 | 0.310916 | 5077.72ms | 65103 | 1280 | 2.88465e+07 | 48283.4 | 0.0766897 | 5(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2344.87 | 0.18546 | 3336.39ms | 65103 | 1280 | 3.08657e+06 | 26477.8 | 0.427078 | 1(Win) | true |
| Glaze | 2262.32 | 0.141449 | 3427.41ms | 65103 | 640 | 964435 | 27444 | 0.226856 | 2(Loss) | true |
| Jsonifier (two-stage) | 2219.93 | 0.669092 | 4045.8ms | 65103 | 80 | 2.80146e+06 | 27968 | 0.137112 | 3(Loss) | true |
| simdjson (reflection) | 1736.99 | 0.217126 | 4815.25ms | 65103 | 40 | 240929 | 35744 | 2.51468 | 4(Loss) | true |
| simdjson (ondemand) | 1524.24 | 0.173275 | 4678.46ms | 65103 | 4890 | 2.43596e+07 | 40733 | 0.0685488 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15488.5 | 0.351649 | 489.222ms | 78778 | 2560 | 744815 | 4850.6 | 0.148215 | 1(Win) | true |
| Glaze | 3299.64 | 0.178459 | 2378.9ms | 78778 | 2560 | 4.22662e+06 | 22768.7 | 1.75682 | 2(Loss) | true |
| simdjson (reflection) | 419.936 | 0.148691 | 9258.14ms | 78778 | 1280 | 9.05783e+07 | 178905 | 0.351129 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16511.8 | 0.292262 | 468.022ms | 78778 | 2560 | 452698 | 4550 | 0.105606 | 1(Win) | true |
| Glaze | 3957.09 | 0.236727 | 1902.91ms | 78778 | 1280 | 2.58562e+06 | 18985.8 | 0.894703 | 2(Loss) | true |
| simdjson (reflection) | 444.676 | 0.0920838 | 8784.15ms | 78778 | 640 | 1.54906e+07 | 168951 | 0.262062 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1851.24 | 0.170694 | 613.342ms | 11812 | 1280 | 138092 | 6085 | 0.121463 | 1(Win) | true |
| Jsonifier (two-stage) | 1445.17 | 0.290257 | 788.768ms | 11812 | 640 | 327608 | 7794.8 | 0.29165 | 2(Loss) | true |
| simdjson (reflection) | 1239.62 | 0.101785 | 925.468ms | 11812 | 2560 | 219016 | 9087.3 | 0.121999 | 3(Loss) | true |
| Glaze | 1091.11 | 0.173472 | 1041.01ms | 11812 | 1280 | 410562 | 10324.2 | 0.276254 | 4(Loss) | true |
| simdjson (ondemand) | 774.927 | 0.142087 | 1463.31ms | 11812 | 1280 | 546068 | 14536.6 | 0.33545 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2139.64 | 0.271993 | 602.323ms | 11812 | 1280 | 262476 | 5264.8 | 0.159805 | 1(Win) | true |
| Jsonifier (two-stage) | 1618.13 | 0.213767 | 853.775ms | 11812 | 640 | 141736 | 6961.6 | 0.0229779 | 2(Loss) | true |
| simdjson (reflection) | 1367.29 | 0.250107 | 922.281ms | 11812 | 640 | 271745 | 8238.8 | 0.0631558 | 3(Loss) | true |
| Glaze | 1214.4 | 0.116449 | 1013.55ms | 11812 | 2560 | 298699 | 9276 | 0.131695 | 4(Loss) | true |
| simdjson (ondemand) | 832.118 | 0.103891 | 1437.43ms | 11812 | 2560 | 506378 | 13537.5 | 0.0391352 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11038 | 0.292612 | 105.155ms | 11812 | 4890 | 43607.2 | 1020.54 | 0.093511 | 1(Win) | true |
| simdjson (reflection) | 9061.13 | 2.72558 | 142.68ms | 11812 | 160 | 183704 | 1243.2 | 0.384615 | 2(Loss) | true |
| Glaze | 1911.36 | 0.319084 | 600.961ms | 11812 | 320 | 113167 | 5893.6 | 0.0135722 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11282.9 | 1.23176 | 115.195ms | 11812 | 40 | 6049.48 | 998.4 | 0 | 1(Win) | true |
| simdjson (reflection) | 8309.83 | 1.03845 | 132.969ms | 11812 | 1280 | 253657 | 1355.6 | 0.803093 | 2(Loss) | true |
| Glaze | 2015.39 | 0.216583 | 562.941ms | 11812 | 2560 | 375164 | 5589.4 | 0.204374 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2600.91 | 0.204121 | 1016.05ms | 25388 | 2560 | 924320 | 9309 | 0.261427 | 1(Win) | true |
| Jsonifier (two-stage) | 2465.12 | 0.217607 | 1018.61ms | 25388 | 1280 | 584708 | 9821.8 | 0.0305536 | 2(Loss) | true |
| simdjson (reflection) | 2221.44 | 0.223865 | 1197.64ms | 25388 | 160 | 95253.9 | 10899.2 | 0 | 3(Loss) | true |
| Glaze | 1537.64 | 0.248074 | 1558.87ms | 25388 | 2560 | 3.90614e+06 | 15746.1 | 0.0247619 | 4(Loss) | true |
| simdjson (ondemand) | 1468.67 | 0.197857 | 1730.35ms | 25388 | 640 | 680917 | 16485.6 | 0.101803 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2705.42 | 0.161445 | 975.539ms | 25388 | 1280 | 267207 | 8949.4 | 0.0559009 | 1(Win) | true |
| Jsonifier | 2676.83 | 0.306315 | 978.973ms | 25388 | 1280 | 982573 | 9045 | 0.827128 | 2(Loss) | true |
| simdjson (reflection) | 2383.81 | 0.289276 | 1102.73ms | 25388 | 160 | 138120 | 10156.8 | 0.125865 | 3(Loss) | true |
| Glaze | 1857.42 | 0.490042 | 1505.95ms | 25388 | 160 | 652864 | 13035.2 | 1.02927 | 4(Loss) | true |
| simdjson (ondemand) | 1571.71 | 0.535152 | 1689.71ms | 25388 | 40 | 271848 | 15404.8 | 0.0138504 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 21345.2 | 0.516419 | 141.353ms | 31235 | 4890 | 253979 | 1395.54 | 0.688332 | 1(Win) | true |
| Glaze | 2963.44 | 0.0814367 | 1010.58ms | 31235 | 4890 | 327674 | 10051.8 | 0.142942 | 2(Loss) | true |
| simdjson (reflection) | 341.508 | 0.0562703 | 8821.45ms | 31235 | 2560 | 6.16708e+06 | 87224.9 | 0.0569467 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 24397.5 | 0.519917 | 124.388ms | 31235 | 4890 | 197048 | 1220.95 | 0.423362 | 1(Win) | true |
| Glaze | 3306.55 | 0.26968 | 931.153ms | 31235 | 320 | 188878 | 9008.8 | 0.454951 | 2(Loss) | true |
| simdjson (reflection) | 339.931 | 0.0498772 | 8841.45ms | 31235 | 4890 | 9.34146e+06 | 87629.6 | 0.295448 | 3(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2663.01 | 0.109982 | 3954.19ms | 108313 | 1280 | 2.32955e+06 | 38789 | 0.479782 | 1(Win) | true |
| Jsonifier (two-stage) | 1820.58 | 0.0828285 | 5731.2ms | 108313 | 1280 | 2.82691e+06 | 56737.6 | 0.12252 | 2(Loss) | true |
| Glaze | 1619.63 | 0.135616 | 6435.66ms | 108313 | 640 | 4.78774e+06 | 63777.2 | 0.100875 | 3(Loss) | true |
| simdjson (reflection) | 1251.18 | 0.24666 | 8938.67ms | 108313 | 1280 | 5.30793e+07 | 82558 | 0.142726 | 4(Loss) | true |
| simdjson (ondemand) | 1211.43 | 0.215296 | 8724.6ms | 108313 | 320 | 1.07841e+07 | 85267.2 | 0.708657 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3141.64 | 0.111365 | 3581.38ms | 108313 | 1280 | 1.71616e+06 | 32879.4 | 0.168211 | 1(Win) | true |
| Jsonifier (two-stage) | 2035.68 | 0.215804 | 5461.08ms | 108313 | 160 | 1.91859e+06 | 50742.4 | 0.113644 | 2(Loss) | true |
| Glaze | 1785.65 | 0.0514927 | 6097.8ms | 108313 | 4890 | 4.33882e+06 | 57847.6 | 0.0239025 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1188.92 | 0.81047 | 8563.4ms | 108313 | 160 | 7.93323e+07 | 86881.6 | 0.0534346 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1186.85 | 0.136005 | 9154.29ms | 108313 | 4890 | 6.85161e+07 | 87033.3 | 0.487813 | 4(Tie) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13632.4 | 0.272329 | 772.646ms | 108313 | 2560 | 1.09004e+06 | 7577.2 | 1.42693 | 1(Win) | true |
| simdjson (reflection) | 8388.85 | 0.385876 | 1224.21ms | 108313 | 1280 | 2.88975e+06 | 12313.4 | 2.74083 | 2(Loss) | true |
| Glaze | 1736.03 | 1.71656 | 5816.07ms | 108313 | 40 | 4.17276e+07 | 59500.8 | 1.58435 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14231.7 | 0.22354 | 727.689ms | 108313 | 2560 | 673899 | 7258.1 | 0.958382 | 1(Win) | true |
| simdjson (reflection) | 9491.26 | 0.544011 | 1146.83ms | 108313 | 320 | 1.1217e+06 | 10883.2 | 0.0294118 | 2(Loss) | true |
| Glaze | 2144.97 | 0.216328 | 5188.6ms | 108313 | 2560 | 2.77835e+07 | 48157.1 | 0.470191 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2959.58 | 0.0851281 | 6112.79ms | 183677 | 1280 | 3.24942e+06 | 59186.8 | 0.0642448 | 1(Win) | true |
| Jsonifier (two-stage) | 2201.51 | 0.227466 | 7954.5ms | 183677 | 2560 | 8.38575e+07 | 79567.4 | 0.516432 | 2(Loss) | true |
| Glaze | 2098.07 | 0.0529054 | 8543.91ms | 183677 | 4890 | 9.54066e+06 | 83490 | 0.0404332 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1859.28 | 0.211059 | 9247.62ms | 183677 | 1280 | 5.061e+07 | 94212.8 | 0.186886 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1852.64 | 0.172897 | 5633.01ms | 183677 | 160 | 4.27582e+06 | 94550.4 | 0.0405968 | 4(Tie) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3255.96 | 0.168941 | 5829.53ms | 183677 | 640 | 5.28688e+06 | 53799.2 | 0.337198 | 1(Win) | true |
| Jsonifier (two-stage) | 2509.4 | 0.202562 | 7208.15ms | 183677 | 2560 | 5.11829e+07 | 69804.8 | 1.06795 | 2(Loss) | true |
| Glaze | 2273.79 | 0.0542613 | 8018.84ms | 183677 | 4890 | 8.54471e+06 | 77037.8 | 0.090143 | 3(Loss) | true |
| simdjson (reflection) | 1991.64 | 0.254747 | 9045.49ms | 183677 | 640 | 3.21282e+07 | 87951.6 | 0.829432 | 4(Loss) | true |
| simdjson (ondemand) | 1647.08 | 0.203732 | 5317.27ms | 183677 | 2560 | 1.20181e+08 | 106350 | 0.374893 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18373 | 0.0978824 | 1119.88ms | 213963 | 2560 | 302527 | 11106 | 0.019813 | 1(Win) | true |
| Glaze | 2438.84 | 0.0640283 | 8475.99ms | 213963 | 2560 | 7.34673e+06 | 83667.2 | 0.11032 | 2(Loss) | true |
| simdjson (reflection) | 353.411 | 0.321881 | 7841.65ms | 213963 | 40 | 1.38156e+08 | 577376 | 0.152832 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18757.4 | 0.0920696 | 1099.86ms | 213963 | 4890 | 490539 | 10878.4 | 0.526077 | 1(Win) | true |
| Glaze | 2667.69 | 0.0588618 | 7721.01ms | 213963 | 2560 | 5.18937e+06 | 76489.9 | 0.0113753 | 2(Loss) | true |
| simdjson (reflection) | 315.98 | 0.499473 | 7732.75ms | 213963 | 40 | 4.16143e+08 | 645773 | 0.596188 | 3(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 661.346 | 0.165078 | 8308.83ms | 1834197 | 80 | 1.52512e+09 | 2.64495e+06 | 0.272838 | 1(Win) | true |
| Jsonifier (two-stage) | 569.183 | 0.308893 | 10288.4ms | 1834197 | 40 | 3.60467e+09 | 3.07322e+06 | 0.943618 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 520.753 | 1.18931 | 5049.15ms | 1834197 | 30 | 4.78784e+10 | 3.35904e+06 | 2.35637 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 514.14 | 1.29508 | 5361.7ms | 1834197 | 30 | 5.82432e+10 | 3.40224e+06 | 2.81683 | 3(Tie) | true |
| simdjson (ondemand) | 450.179 | 1.07417 | 6116.08ms | 1834197 | 30 | 5.22622e+10 | 3.88563e+06 | 0.595158 | 5(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 755.402 | 0.217454 | 8277.07ms | 1834197 | 40 | 1.01422e+09 | 2.31562e+06 | 0.22869 | 1(Win) | true |
| Glaze | 593.282 | 0.24835 | 10285.6ms | 1834197 | 40 | 2.14467e+09 | 2.94839e+06 | 1.60263 | 2(Loss) | true |
| Jsonifier (two-stage) | 579.455 | 0.505198 | 5070.26ms | 1834197 | 30 | 6.97744e+09 | 3.01874e+06 | 0.559942 | 3(Loss) | true |
| simdjson (reflection) | 528.311 | 0.677529 | 5642.08ms | 1834197 | 30 | 1.50969e+10 | 3.31098e+06 | 0.603799 | 4(Loss) | true |
| simdjson (ondemand) | 474.951 | 0.697337 | 6156.38ms | 1834197 | 80 | 5.27678e+10 | 3.68296e+06 | 0.183406 | 5(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1375.14 | 0.255501 | 8726.48ms | 1922245 | 320 | 3.71243e+09 | 1.3331e+06 | 0.887236 | 1(Win) | true |
| simdjson (reflection) | 1074.37 | 0.513042 | 5183.94ms | 1922245 | 80 | 6.13062e+09 | 1.70629e+06 | 0.184387 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 741.441 | 0.643747 | 7393.27ms | 1833577 | 160 | 3.68804e+10 | 2.35843e+06 | 5.26049 | -(Loss) | false |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1297.65 | 1.12365 | 8316.22ms | 1922245 | 30 | 7.55937e+09 | 1.4127e+06 | 0.467287 | 1(Win) | true |
| simdjson (reflection) | 1062.42 | 0.539552 | 5060.39ms | 1922245 | 80 | 6.93394e+09 | 1.72549e+06 | 2.20884 | 2(Loss) | true |
| Glaze | 725.952 | 0.972576 | 7272.01ms | 1833577 | 80 | 4.39056e+10 | 2.40875e+06 | 1.08072 | 3(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1874.38 | 0.330432 | 5763.14ms | 7351818 | 40 | 6.11083e+09 | 3.74057e+06 | 0.824123 | 1(Win) | true |
| Jsonifier | 1829.58 | 0.36893 | 5844.38ms | 7351818 | 40 | 7.9953e+09 | 3.83216e+06 | 0.794768 | 2(Loss) | true |
| simdjson (reflection) | 1767.4 | 0.479119 | 5844.99ms | 7351818 | 40 | 1.44499e+10 | 3.96697e+06 | 0.622779 | 3(Loss) | true |
| simdjson (ondemand) | 1468.91 | 0.560262 | 7547.88ms | 7351818 | 40 | 2.86051e+10 | 4.7731e+06 | 0.934822 | 4(Loss) | true |
| Glaze | 1391.27 | 0.56803 | 7370.39ms | 7351818 | 30 | 2.45826e+10 | 5.03944e+06 | 0.546181 | 5(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2030.81 | 0.107974 | 5757.32ms | 7351818 | 30 | 4.16878e+08 | 3.45244e+06 | 1.19904 | 1(Win) | true |
| simdjson (reflection) | 1971.63 | 0.277949 | 5873.93ms | 7351818 | 80 | 7.81552e+09 | 3.55606e+06 | 0.476492 | 2(Loss) | true |
| Jsonifier | 1934.62 | 0.550674 | 5935.21ms | 7351818 | 30 | 1.19484e+10 | 3.62409e+06 | 0.0926221 | 3(Loss) | true |
| simdjson (ondemand) | 1616.74 | 0.268443 | 6917.63ms | 7351818 | 30 | 4.06567e+09 | 4.33665e+06 | 1.04812 | 4(Loss) | true |
| Glaze | 1579.78 | 0.580427 | 7189.83ms | 7351818 | 30 | 1.99073e+10 | 4.43811e+06 | 0.732731 | 5(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6174.77 | 0.651073 | 10026.8ms | 10018896 | 80 | 8.11986e+09 | 1.54739e+06 | 0.462121 | 1(Win) | true |
| Glaze | 3038 | 0.166603 | 9655.01ms | 9930228 | 80 | 2.15773e+09 | 3.11725e+06 | 0.553273 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 281.541 | 0.758215 | 9727.71ms | 10018896 | 30 | 1.98639e+12 | 3.39374e+07 | 5.86843 | -(Loss) | false |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6820.4 | 1.42013 | 8990.94ms | 10018896 | 30 | 1.18739e+10 | 1.40091e+06 | 0.229558 | 1(Win) | true |
| Glaze | 3306.2 | 0.190274 | 9850.68ms | 9930228 | 40 | 1.18817e+09 | 2.86438e+06 | 1.05578 | 2(Loss) | true |
| simdjson (reflection) | 294.294 | 1.03079 | 9598.74ms | 10018896 | 30 | 3.35999e+12 | 3.24668e+07 | 2.65679 | 3(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 645.234 | 0.120608 | 8343.25ms | 1834197 | 30 | 3.20725e+08 | 2.711e+06 | 0.435956 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 508.586 | 1.02991 | 5172.16ms | 1834197 | 30 | 3.76431e+10 | 3.43939e+06 | 2.1722 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 505.349 | 0.883849 | 5112.74ms | 1834197 | 40 | 3.74391e+10 | 3.46142e+06 | 0.571797 | 2(Tie) | true |
| Glaze | 490.479 | 0.104361 | 5314.82ms | 1834197 | 80 | 1.10821e+09 | 3.56636e+06 | 1.08313 | 4(Loss) | true |
| simdjson (ondemand) | 395.65 | 0.538808 | 6865.68ms | 1834197 | 80 | 4.53971e+10 | 4.42115e+06 | 1.95451 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 742.58 | 0.417175 | 8775.7ms | 1834197 | 160 | 1.54512e+10 | 2.35561e+06 | 2.14207 | 1(Win) | true |
| Jsonifier (two-stage) | 607.608 | 1.16406 | 5395.28ms | 1834197 | 30 | 3.3691e+10 | 2.87887e+06 | 0.971592 | 2(Loss) | true |
| Glaze | 555.048 | 0.213292 | 5329.07ms | 1834197 | 40 | 1.80734e+09 | 3.15149e+06 | 0.137903 | 3(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 542.755 | 0.56817 | 5318.26ms | 1834197 | 80 | 2.68245e+10 | 3.22287e+06 | 10.5238 | -(Loss) | false |
| simdjson (ondemand) | 446.086 | 0.922377 | 6452.44ms | 1834197 | 40 | 5.23278e+10 | 3.92128e+06 | 1.67223 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1532.35 | 0.554091 | 7404.87ms | 1922245 | 80 | 3.51521e+09 | 1.19633e+06 | 0.417408 | 1(Win) | true |
| simdjson (reflection) | 1184.53 | 0.461688 | 10042.2ms | 1922245 | 160 | 8.16847e+09 | 1.54761e+06 | 0.354519 | 2(Loss) | true |
| Glaze | 777.051 | 0.555211 | 7030.79ms | 1833577 | 80 | 1.24884e+10 | 2.25035e+06 | 0.286987 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1693.53 | 0.165207 | 7521.37ms | 1922245 | 30 | 9.59429e+07 | 1.08247e+06 | 0.0827052 | 1(Win) | true |
| simdjson (reflection) | 1081.98 | 0.563652 | 5273.3ms | 1922245 | 80 | 7.29606e+09 | 1.69429e+06 | 1.56649 | 2(Loss) | true |
| Glaze | 746.792 | 2.01728 | 7510.25ms | 1833577 | 30 | 6.69348e+10 | 2.34153e+06 | 3.72686 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2077.6 | 0.166935 | 5077.82ms | 7351818 | 80 | 2.53891e+09 | 3.37468e+06 | 0.428536 | 1(Win) | true |
| Jsonifier | 1776.82 | 0.942903 | 5748.63ms | 7351818 | 40 | 5.5373e+10 | 3.94595e+06 | 0.0807825 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 1662.84 | 1.02596 | 6269.49ms | 7351818 | 80 | 1.49708e+11 | 4.21643e+06 | 10.2974 | -(Loss) | false |
| simdjson (ondemand) | 1607.2 | 0.314535 | 6563.62ms | 7351818 | 30 | 5.64822e+09 | 4.3624e+06 | 0.271264 | 4(Loss) | true |
| Glaze | 1414.43 | 0.594165 | 7582.97ms | 7351818 | 30 | 2.60232e+10 | 4.95693e+06 | 3.19484 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2303.29 | 0.149735 | 5123.01ms | 7351818 | 80 | 1.66199e+09 | 3.04401e+06 | 0.177133 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2289.64 | 0.413422 | 5114.86ms | 7351818 | 40 | 6.41064e+09 | 3.06216e+06 | 0.250592 | 1(Tie) | true |
| simdjson (reflection) | 1745.7 | 0.819442 | 6419.57ms | 7351818 | 30 | 3.24943e+10 | 4.01629e+06 | 2.68192 | 3(Loss) | true |
| simdjson (ondemand) | 1672.42 | 0.712868 | 6748.74ms | 7351818 | 80 | 7.14508e+10 | 4.19227e+06 | 4.2482 | 4(Loss) | true |
| Glaze | 1428.74 | 0.811269 | 7709.61ms | 7351818 | 80 | 1.26795e+11 | 4.90729e+06 | 3.43582 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6441.12 | 0.623313 | 9652.86ms | 10018896 | 30 | 2.56478e+09 | 1.4834e+06 | 4.5476 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 2471.59 | 0.617406 | 5733.7ms | 9930228 | 80 | 4.47711e+10 | 3.83163e+06 | 5.17242 | -(Loss) | false |
| simdjson (reflection) DID NOT CONVERGE | 272.723 | 1.55495 | 11458.4ms | 10018896 | 30 | 8.90328e+12 | 3.50347e+07 | 12.9295 | -(Loss) | false |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5803.79 | 1.00168 | 10023.2ms | 10018896 | 40 | 1.08777e+10 | 1.6463e+06 | 0.680771 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 3053.45 | 0.421877 | 10014.9ms | 9930228 | 40 | 6.84807e+09 | 3.10147e+06 | 8.44625 | -(Loss) | false |
| simdjson (reflection) | 266.592 | 1.18692 | 11013.5ms | 10018896 | 30 | 5.42886e+12 | 3.58405e+07 | 0.525903 | 3(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1029.49 | 1.26411 | 5507.42ms | 461466 | 40 | 1.16806e+09 | 427482 | 1.41786 | 1(Win) | true |
| Jsonifier (two-stage) | 979.653 | 0.170487 | 6128.76ms | 461466 | 30 | 1.75971e+07 | 449229 | 0.0893587 | 2(Loss) | true |
| simdjson (reflection) | 783.189 | 0.502339 | 7269.46ms | 461466 | 160 | 1.27485e+09 | 561918 | 0.0344653 | 3(Loss) | true |
| Glaze | 590.511 | 0.51737 | 8130.18ms | 461466 | 30 | 4.46013e+08 | 745267 | 0.894157 | 4(Loss) | true |
| simdjson (ondemand) | 572.984 | 0.302063 | 8842.66ms | 461466 | 80 | 4.30607e+08 | 768064 | 0.37722 | 5(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1721.25 | 0.155725 | 9199.44ms | 461466 | 320 | 5.07294e+07 | 255680 | 0.128121 | 1(Win) | true |
| Jsonifier (two-stage) | 1144.73 | 0.390146 | 6103.62ms | 461466 | 640 | 1.43982e+09 | 384448 | 0.631906 | 2(Loss) | true |
| Glaze | 998.197 | 0.565783 | 7354.55ms | 461466 | 40 | 2.4889e+08 | 440883 | 3.73034 | 3(Loss) | true |
| simdjson (ondemand) | 847.008 | 0.30568 | 7933.63ms | 461466 | 640 | 1.61443e+09 | 519580 | 0.802546 | 4(Loss) | true |
| simdjson (reflection) | 827.976 | 0.669489 | 8243.33ms | 461466 | 160 | 2.02606e+09 | 531523 | 0.00120407 | 5(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10326.4 | 1.5295 | 3971.26ms | 461466 | 40 | 1.69956e+07 | 42617.6 | 0.493126 | 1(Win) | true |
| simdjson (reflection) | 7734.04 | 0.425036 | 5807.88ms | 461466 | 640 | 3.74368e+07 | 56902.8 | 0.207802 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 2050.77 | 0.778099 | 5733.92ms | 461466 | 160 | 4.46105e+08 | 214597 | 5.76618 | -(Loss) | false |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11632 | 0.306813 | 3856.55ms | 461466 | 640 | 8.62388e+06 | 37834.4 | 0.244679 | 1(Win) | true |
| simdjson (reflection) | 7054.37 | 0.499126 | 6096.43ms | 461466 | 640 | 6.20531e+07 | 62385.2 | 0.987189 | 2(Loss) | true |
| Glaze | 2375.58 | 0.181606 | 9499.88ms | 461466 | 2560 | 2.89762e+08 | 185255 | 2.31408 | 3(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1429.59 | 0.216306 | 6255.59ms | 728486 | 640 | 7.07197e+08 | 485972 | 0.412227 | 1(Win) | true |
| Jsonifier (two-stage) | 1372.21 | 0.176913 | 6464.77ms | 728486 | 30 | 2.40682e+07 | 506291 | 0.139698 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1080.13 | 0.180454 | 8491.85ms | 728486 | 40 | 5.38874e+07 | 643200 | 0.0318509 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1069.22 | 1.06119 | 8702.42ms | 728486 | 80 | 3.80346e+09 | 649760 | 1.27101 | 3(Tie) | true |
| simdjson (reflection) | 989.234 | 0.244844 | 8552.83ms | 728486 | 640 | 1.89235e+09 | 702299 | 0.507648 | 5(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2182.32 | 0.148423 | 5282.63ms | 728486 | 160 | 3.57215e+07 | 318349 | 0.0351692 | 1(Win) | true |
| Jsonifier (two-stage) | 1879.61 | 0.20581 | 6069.3ms | 728486 | 80 | 4.62946e+07 | 369619 | 1.36551 | 2(Loss) | true |
| Glaze | 1342.33 | 1.27463 | 8243.35ms | 728486 | 40 | 1.7408e+09 | 517562 | 4.97015 | 3(Loss) | true |
| simdjson (ondemand) | 1268.72 | 0.696327 | 9089.64ms | 728486 | 160 | 2.32626e+09 | 547590 | 2.42533 | 4(Loss) | true |
| simdjson (reflection) | 1199.63 | 0.289036 | 8671.6ms | 728486 | 640 | 1.7932e+09 | 579125 | 0.470147 | 5(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13405.8 | 0.457927 | 6045.68ms | 837491 | 1280 | 9.52754e+07 | 59578.4 | 0.357238 | 1(Win) | true |
| Glaze | 2732.74 | 0.170193 | 7969.18ms | 837491 | 320 | 7.9177e+07 | 292269 | 1.34799 | 2(Loss) | true |
| simdjson (reflection) | 310.573 | 0.539652 | 8164.86ms | 837491 | 160 | 3.08164e+10 | 2.57168e+06 | 0.616655 | 3(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12486.9 | 0.342722 | 6138.05ms | 837491 | 1280 | 6.15102e+07 | 63962.6 | 1.03272 | 1(Win) | true |
| Glaze | 2834.29 | 0.357771 | 7741.61ms | 837491 | 30 | 3.04931e+07 | 281796 | 0.151639 | 2(Loss) | true |
| simdjson (reflection) | 283.799 | 0.667268 | 8268.99ms | 837491 | 80 | 2.82118e+10 | 2.8143e+06 | 1.14059 | 3(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5377.8 | 0.0922003 | 9687.04ms | 466906 | 30 | 174838 | 82798.9 | 0.0825168 | 1(Win) | true |
| Jsonifier | 5356.93 | 0.0721297 | 8433.45ms | 466906 | 1280 | 4.60115e+06 | 83121.6 | 0.0303078 | 2(Loss) | true |
| simdjson (ondemand) | 4078.86 | 0.416571 | 6735.33ms | 466906 | 30 | 6.20415e+06 | 109167 | 0 | 3(Loss) | true |
| simdjson (reflection) | 3764.34 | 0.65726 | 5854.51ms | 466906 | 160 | 9.67111e+07 | 118288 | 0.481908 | 4(Loss) | true |
| Glaze | 2551.83 | 0.0584085 | 9478.88ms | 466906 | 2560 | 2.65917e+07 | 174493 | 0.0877598 | 5(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5369.03 | 0.0958885 | 8705.35ms | 466906 | 4890 | 3.0925e+07 | 82934.2 | 0.839874 | 1(Win) | true |
| Jsonifier (two-stage) | 4780.04 | 0.304525 | 5086.6ms | 466906 | 640 | 5.15018e+07 | 93153.2 | 0.439482 | 2(Loss) | true |
| simdjson (reflection) | 4268.43 | 0.142665 | 5749.06ms | 466906 | 320 | 7.08775e+06 | 104318 | 0.142844 | 3(Loss) | true |
| simdjson (ondemand) | 3933.66 | 0.0858692 | 6542.42ms | 466906 | 2560 | 2.41869e+07 | 113196 | 1.85431 | 4(Loss) | true |
| Glaze | 2595.36 | 0.13014 | 8978.49ms | 466906 | 160 | 7.97633e+06 | 171566 | 0.0494025 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5638.87 | 0.179454 | 5841.35ms | 631514 | 160 | 5.87771e+06 | 106805 | 0.0974688 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5633.98 | 0.0953063 | 5557.5ms | 631514 | 640 | 6.64293e+06 | 106898 | 0.308872 | 1(Tie) | true |
| simdjson (reflection) | 4820.85 | 0.184657 | 6616.65ms | 631514 | 80 | 4.25735e+06 | 124928 | 0.138511 | 3(Loss) | true |
| simdjson (ondemand) | 4653.8 | 0.0753473 | 6665.55ms | 631514 | 2560 | 2.43403e+07 | 129412 | 0.298853 | 4(Loss) | true |
| Glaze | 2769.04 | 0.342133 | 5312.36ms | 631514 | 320 | 1.77194e+08 | 217498 | 0.542148 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5739.38 | 0.111054 | 5586.88ms | 631514 | 320 | 4.34567e+06 | 104934 | 0.17656 | 1(Win) | true |
| Jsonifier (two-stage) | 5003.54 | 0.375963 | 6105.82ms | 631514 | 640 | 1.31063e+08 | 120366 | 0.225821 | 2(Loss) | true |
| simdjson (reflection) | 4862.26 | 0.149343 | 6482.64ms | 631514 | 160 | 5.47497e+06 | 123864 | 0.0813134 | 3(Loss) | true |
| simdjson (ondemand) | 4766.36 | 0.130949 | 6614.69ms | 631514 | 320 | 8.76088e+06 | 126356 | 0.00949788 | 4(Loss) | true |
| Glaze | 3118.33 | 0.22832 | 5047.51ms | 631514 | 30 | 5.83353e+06 | 193135 | 0.00441852 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2115.98 | 0.175779 | 5532.87ms | 466906 | 80 | 1.09462e+07 | 210435 | 0.126056 | 1(Win) | true |
| Jsonifier (two-stage) | 1836 | 0.0976505 | 6270.35ms | 466906 | 320 | 1.79478e+07 | 242525 | 0.0211157 | 2(Loss) | true |
| Glaze | 1704.02 | 0.0716122 | 6780.1ms | 466906 | 1280 | 4.48223e+07 | 261310 | 0.125059 | 3(Loss) | true |
| simdjson (reflection) | 1381.77 | 0.083255 | 8316.81ms | 466906 | 320 | 2.30332e+07 | 322250 | 0.0377205 | 4(Loss) | true |
| simdjson (ondemand) | 1057.58 | 0.265486 | 5479.89ms | 466906 | 30 | 3.74836e+07 | 421035 | 0.0546924 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2836.13 | 0.131073 | 9801.81ms | 466906 | 160 | 6.77567e+06 | 157002 | 0.241958 | 1(Win) | true |
| Jsonifier (two-stage) | 2370.56 | 0.332039 | 5825.37ms | 466906 | 30 | 1.16696e+07 | 187836 | 0.245924 | 2(Loss) | true |
| Glaze | 2173.59 | 0.170333 | 6189.04ms | 466906 | 80 | 9.74077e+06 | 204858 | 0.134518 | 3(Loss) | true |
| simdjson (reflection) | 1534.67 | 0.101889 | 8384.75ms | 466906 | 320 | 2.79662e+07 | 290144 | 0.347854 | 4(Loss) | true |
| simdjson (ondemand) | 1196.81 | 0.134256 | 5243.43ms | 466906 | 640 | 1.59681e+08 | 372051 | 0.0526532 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16812.3 | 0.0531904 | 2804.86ms | 475954 | 80 | 16498.1 | 26998.4 | 0.0118511 | 1(Win) | true |
| simdjson (reflection) | 12214.5 | 0.120018 | 3765.38ms | 475954 | 1280 | 2.54616e+06 | 37161.2 | 0.110991 | 2(Loss) | true |
| Glaze | 4046.12 | 0.0989625 | 5718.18ms | 475954 | 2560 | 3.15526e+07 | 112183 | 0.0785942 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16921.4 | 0.105467 | 2703.02ms | 475954 | 1280 | 1.02447e+06 | 26824.4 | 0.108975 | 1(Win) | true |
| simdjson (reflection) | 12333 | 0.0719516 | 3875.61ms | 475954 | 2560 | 1.79519e+06 | 36804 | 0.0244598 | 2(Loss) | true |
| Glaze | 4510.85 | 0.0585518 | 5184.43ms | 475954 | 2560 | 8.88656e+06 | 100625 | 0.0872312 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2418.59 | 0.173982 | 6652.22ms | 631514 | 320 | 6.00623e+07 | 249013 | 0.925602 | 1(Win) | true |
| Jsonifier (two-stage) | 2114.86 | 0.110511 | 7260.98ms | 631514 | 320 | 3.16933e+07 | 284775 | 0.294994 | 2(Loss) | true |
| Glaze | 1993.54 | 0.0928911 | 7924.48ms | 631514 | 640 | 5.04017e+07 | 302105 | 0.208175 | 3(Loss) | true |
| simdjson (reflection) | 1672.82 | 0.235399 | 9373.49ms | 631514 | 40 | 2.87301e+07 | 360026 | 0.150282 | 4(Loss) | true |
| simdjson (ondemand) | 1361.15 | 0.101771 | 5705.2ms | 631514 | 320 | 6.48857e+07 | 442462 | 0.1318 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3145.83 | 0.10954 | 5797.04ms | 631514 | 320 | 1.40731e+07 | 191446 | 0.0962029 | 1(Win) | true |
| Jsonifier (two-stage) | 2721.88 | 0.0768372 | 6734.39ms | 631514 | 640 | 1.84991e+07 | 221266 | 1.78022 | 2(Loss) | true |
| Glaze | 2449.69 | 0.0877535 | 7189.01ms | 631514 | 320 | 1.48944e+07 | 245851 | 0.835103 | 3(Loss) | true |
| simdjson (reflection) | 1589.93 | 0.994048 | 9660.95ms | 631514 | 80 | 1.13427e+09 | 378797 | 0.502623 | 4(Loss) | true |
| simdjson (ondemand) | 1544.75 | 0.179173 | 5581.72ms | 631514 | 80 | 3.90377e+07 | 389875 | 0.0558439 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18127.4 | 0.107175 | 3786.47ms | 716365 | 1280 | 2.08832e+06 | 37687.6 | 0.0890746 | 1(Win) | true |
| Glaze | 3806.18 | 0.160404 | 9357.92ms | 716365 | 1280 | 1.06104e+08 | 179492 | 0.00178278 | 2(Loss) | true |
| simdjson (reflection) | 438.778 | 0.123708 | 9959.98ms | 716365 | 320 | 1.1872e+09 | 1.557e+06 | 0.714639 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18206.8 | 0.0667452 | 3802.75ms | 716365 | 4890 | 3.06727e+06 | 37523.3 | 0.0455035 | 1(Win) | true |
| Glaze | 4620.12 | 0.0600871 | 7859.14ms | 716365 | 2560 | 2.02099e+07 | 147870 | 0.0709577 | 2(Loss) | true |
| simdjson (reflection) | 436.807 | 0.104807 | 10043ms | 716365 | 320 | 8.59838e+08 | 1.56403e+06 | 0.0119194 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1667.93 | 0.695582 | 153.018ms | 2632 | 2560 | 280512 | 1504.9 | 0.258484 | 1(Win) | true |
| Jsonifier (two-stage) | 1528.95 | 0.464042 | 166.86ms | 2632 | 4890 | 283798 | 1641.7 | 0.317639 | 2(Loss) | true |
| Glaze | 1288.25 | 0.231254 | 198.524ms | 2632 | 4890 | 99278.6 | 1948.43 | 0.263829 | 3(Loss) | true |
| simdjson (reflection) | 1189.14 | 0.237052 | 215.906ms | 2632 | 4890 | 122433 | 2110.82 | 0.400034 | 4(Loss) | true |
| simdjson (ondemand) | 1022.35 | 0.46228 | 248.109ms | 2632 | 2560 | 329779 | 2455.2 | 0.00814531 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2276.5 | 0.596269 | 140.939ms | 2632 | 2560 | 110652 | 1102.6 | 0 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2014.5 | 1.38996 | 155.75ms | 2632 | 640 | 191963 | 1246 | 0.613695 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1980.8 | 0.997685 | 166.446ms | 2632 | 1280 | 204591 | 1267.2 | 0.158078 | 2(Tie) | true |
| simdjson (reflection) | 1505.38 | 0.811161 | 199.86ms | 2632 | 1280 | 234155 | 1667.4 | 0.0119933 | 4(Loss) | true |
| simdjson (ondemand) | 1431.53 | 0.396992 | 205.643ms | 2632 | 4890 | 236942 | 1753.42 | 0.292671 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9893.99 | 2.48918 | 27.349ms | 2632 | 4890 | 195008 | 253.697 | 1.76355 | 1(Win) | true |
| simdjson (reflection) | 7426.62 | 2.00981 | 36.3259ms | 2632 | 4890 | 225636 | 337.983 | 1.80627 | 2(Loss) | true |
| Glaze | 3070.13 | 0.824035 | 83.3641ms | 2632 | 4890 | 221951 | 817.577 | 0.748872 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11042.4 | 2.64457 | 25.079ms | 2632 | 4890 | 176710 | 227.311 | 2.99558 | 1(Win) | true |
| simdjson (reflection) | 7926.31 | 2.13583 | 33.954ms | 2632 | 4890 | 223703 | 316.676 | 0.627793 | 2(Loss) | true |
| Glaze | 3431.4 | 1.24321 | 75.744ms | 2632 | 2560 | 211717 | 731.5 | 0.232941 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 1782.91 | 0.469297 | 184.189ms | 3370 | 2560 | 183204 | 1802.6 | 0 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1777.79 | 0.490391 | 185.117ms | 3370 | 2560 | 201199 | 1807.8 | 0.506329 | 1(Tie) | true |
| Glaze | 1487.08 | 0.360133 | 222.157ms | 3370 | 2560 | 155080 | 2161.2 | 0.231889 | 3(Loss) | true |
| simdjson (ondemand) | 1275 | 0.310342 | 256.52ms | 3370 | 4890 | 299244 | 2520.68 | 0.305764 | 4(Loss) | true |
| simdjson (reflection) | 1199.12 | 0.485329 | 267.844ms | 3370 | 2560 | 433158 | 2680.2 | 1.47772 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 2261.98 | 0.508449 | 172.058ms | 3370 | 4890 | 255203 | 1420.83 | 0.187835 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2261.73 | 0.513226 | 173.697ms | 3370 | 4890 | 260079 | 1420.98 | 0.183813 | 1(Tie) | true |
| Glaze | 2167.59 | 0.693143 | 175.566ms | 3370 | 2560 | 270391 | 1482.7 | 1.09778 | 3(Loss) | true |
| simdjson (reflection) | 1812.07 | 0.520985 | 207.069ms | 3370 | 2560 | 218576 | 1773.6 | 0.449035 | 4(Loss) | true |
| simdjson (ondemand) | 1760.84 | 0.692297 | 213.095ms | 3370 | 1280 | 204369 | 1825.2 | 0.24049 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11276.7 | 2.23836 | 33.1238ms | 3643 | 4890 | 232553 | 308.09 | 0.847784 | 1(Win) | true |
| Glaze | 4091.61 | 0.624427 | 88.4951ms | 3682 | 4890 | 140427 | 858.202 | 0.175329 | 2(Loss) | true |
| simdjson (reflection) | 373.895 | 0.0985028 | 948.588ms | 3643 | 4890 | 409662 | 9292.01 | 0.341397 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12956.5 | 2.37194 | 29.676ms | 3643 | 4890 | 197814 | 268.146 | 0.760324 | 1(Win) | true |
| Glaze | 4693.17 | 1.70754 | 77.719ms | 3682 | 1280 | 208923 | 748.2 | 0.889968 | 2(Loss) | true |
| simdjson (reflection) | 357.803 | 0.127264 | 976.976ms | 3643 | 2560 | 390916 | 9709.9 | 0.216833 | 3(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 711.523 | 0.121136 | 628.606ms | 4630 | 4890 | 276336 | 6205.72 | 0.336893 | 1(Win) | true |
| Jsonifier (two-stage) | 614.674 | 0.142399 | 720.323ms | 4630 | 2560 | 267871 | 7183.5 | 0.389904 | 2(Loss) | true |
| simdjson (reflection) | 588.713 | 0.118015 | 767.018ms | 4630 | 4890 | 383121 | 7500.28 | 0.121495 | 3(Loss) | true |
| Glaze | 539.108 | 0.171903 | 833.613ms | 4630 | 1280 | 253738 | 8190.4 | 0.220254 | 4(Loss) | true |
| simdjson (ondemand) | 482.76 | 0.284048 | 959.481ms | 4630 | 320 | 215991 | 9146.4 | 0.0262467 | 5(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 862.759 | 0.174392 | 624.79ms | 4630 | 2560 | 203928 | 5117.9 | 0.339176 | 1(Win) | true |
| Jsonifier (two-stage) | 733.523 | 0.129724 | 715.102ms | 4630 | 2560 | 156106 | 6019.6 | 0.103103 | 2(Loss) | true |
| simdjson (reflection) | 683.791 | 0.256603 | 758.968ms | 4630 | 1280 | 351437 | 6457.4 | 0.126825 | 3(Loss) | true |
| Glaze | 619.669 | 0.341851 | 825.044ms | 4630 | 320 | 189874 | 7125.6 | 0.0561672 | 4(Loss) | true |
| simdjson (ondemand) | 544.459 | 0.080973 | 921.984ms | 4630 | 4890 | 210874 | 8109.91 | 0.0606104 | 5(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 2108.95 | 0.388963 | 216.461ms | 4630 | 2560 | 169779 | 2093.7 | 0.0908309 | 1(Win) | true |
| Jsonifier | 1988.94 | 0.285336 | 224.894ms | 4630 | 4890 | 196217 | 2220.03 | 0.0257673 | 2(Loss) | true |
| Glaze | 1757.77 | 0.802755 | 255.551ms | 4630 | 640 | 260247 | 2512 | 0.25413 | 3(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 2046.68 | 0.371309 | 220.259ms | 4630 | 2560 | 164275 | 2157.4 | 0.0648508 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2041.57 | 0.700487 | 221.201ms | 4630 | 640 | 146897 | 2162.8 | 0.276651 | 1(Tie) | true |
| Glaze | 2013.46 | 0.520307 | 225.755ms | 4630 | 1280 | 166651 | 2193 | 0.173579 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1501.8 | 0.112146 | 744.914ms | 11579 | 4890 | 332504 | 7352.91 | 0.115381 | 1(Win) | true |
| Jsonifier (two-stage) | 1426.95 | 0.151489 | 781.45ms | 11579 | 2560 | 351827 | 7738.6 | 0.147531 | 2(Loss) | true |
| simdjson (reflection) | 1338.32 | 0.0991566 | 832.225ms | 11579 | 4890 | 327323 | 8251.11 | 0.24295 | 3(Loss) | true |
| simdjson (ondemand) | 1105.34 | 0.201873 | 1002.53ms | 11579 | 1280 | 520611 | 9990.2 | 0.234779 | 4(Loss) | true |
| Glaze | 1084.61 | 0.109267 | 1027.68ms | 11579 | 2560 | 316820 | 10181.2 | 0.206689 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1745.23 | 0.127299 | 775.559ms | 11579 | 4890 | 317244 | 6327.28 | 0.361384 | 1(Win) | true |
| Jsonifier (two-stage) | 1658.61 | 0.126171 | 813.698ms | 11579 | 4890 | 345050 | 6657.73 | 0.31835 | 2(Loss) | true |
| simdjson (reflection) | 1464.34 | 0.248027 | 833.51ms | 11579 | 2560 | 895563 | 7541 | 0.572227 | 3(Loss) | true |
| simdjson (ondemand) | 1249.22 | 0.288678 | 1001.18ms | 11579 | 640 | 416747 | 8839.6 | 0.0316857 | 4(Loss) | true |
| Glaze | 1215.5 | 0.254784 | 1028.64ms | 11579 | 160 | 85722.3 | 9084.8 | 0.0352361 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5712.39 | 0.878458 | 253.623ms | 14795 | 640 | 301312 | 2470 | 0.701239 | 1(Win) | true |
| Glaze | 3322.25 | 0.229728 | 432.158ms | 14795 | 2560 | 243688 | 4247 | 0.288089 | 2(Loss) | true |
| simdjson (reflection) | 337.848 | 0.211722 | 4411.82ms | 14795 | 160 | 1.25094e+06 | 41763.2 | 0.0306584 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5868.98 | 0.421033 | 245.777ms | 14795 | 2560 | 262287 | 2404.1 | 1.0577 | 1(Win) | true |
| Glaze | 3714.82 | 0.277361 | 386.032ms | 14795 | 2560 | 284111 | 3798.2 | 0.0368732 | 2(Loss) | true |
| simdjson (reflection) | 337.131 | 0.198128 | 4214.1ms | 14795 | 320 | 2.20027e+06 | 41852 | 0.00573482 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1381.27 | 0.288331 | 227.351ms | 3223 | 4890 | 201305 | 2225.26 | 0.502437 | 1(Win) | true |
| Glaze STATISTICAL TIE | 968.824 | 0.372845 | 322.752ms | 3223 | 1280 | 179101 | 3172.6 | 0.284486 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 968.519 | 0.484188 | 299.909ms | 3223 | 1280 | 302234 | 3173.6 | 0.544925 | 2(Tie) | true |
| simdjson (ondemand) | 855.729 | 0.307801 | 362.252ms | 3223 | 2560 | 312917 | 3591.9 | 0.269325 | 4(Loss) | true |
| simdjson (reflection) | 798.134 | 0.368159 | 379.618ms | 3223 | 2560 | 514612 | 3851.1 | 1.1159 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1964.87 | 0.46679 | 213.369ms | 3223 | 4890 | 260738 | 1564.32 | 0.633787 | 1(Win) | true |
| Jsonifier (two-stage) | 1435.77 | 0.50501 | 272.542ms | 3223 | 1280 | 149611 | 2140.8 | 0.0560224 | 2(Loss) | true |
| Glaze | 1268.39 | 0.428 | 300.25ms | 3223 | 2560 | 275385 | 2423.3 | 0.119815 | 3(Loss) | true |
| simdjson (reflection) | 1128.82 | 0.265264 | 328.631ms | 3223 | 4890 | 255113 | 2722.92 | 0.0837146 | 4(Loss) | true |
| simdjson (ondemand) | 1090.05 | 0.23708 | 334.093ms | 3223 | 4890 | 218537 | 2819.77 | 0.18869 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9486.7 | 2.86601 | 35.23ms | 3223 | 2560 | 220742 | 324 | 0.247525 | 1(Win) | true |
| simdjson (reflection) | 8505.33 | 1.91023 | 38.1801ms | 3223 | 4890 | 233033 | 361.384 | 0.362821 | 2(Loss) | true |
| Glaze | 1979.71 | 0.937775 | 158.423ms | 3223 | 1280 | 271348 | 1552.6 | 0.525372 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10129.8 | 2.19717 | 32.8709ms | 3223 | 4890 | 217347 | 303.431 | 1.41953 | 1(Win) | true |
| simdjson (reflection) | 9312.03 | 2.04599 | 36.514ms | 3223 | 4890 | 223023 | 330.078 | 0.308756 | 2(Loss) | true |
| Glaze | 2169.31 | 0.707769 | 143.485ms | 3223 | 2560 | 257455 | 1416.9 | 0.546409 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1897.75 | 0.189303 | 297.433ms | 5839 | 4890 | 150877 | 2934.26 | 0.089803 | 1(Win) | true |
| Jsonifier (two-stage) | 1759.07 | 0.267834 | 319.932ms | 5839 | 2560 | 184028 | 3165.6 | 0.327456 | 2(Loss) | true |
| simdjson (reflection) | 1498.28 | 0.408483 | 373.773ms | 5839 | 1280 | 295019 | 3716.6 | 0.102349 | 3(Loss) | true |
| simdjson (ondemand) | 1451.34 | 0.580223 | 425.583ms | 5839 | 320 | 158591 | 3836.8 | 0.292765 | 4(Loss) | true |
| Glaze | 1384.65 | 0.268765 | 407.723ms | 5839 | 320 | 37384.7 | 4021.6 | 0.179354 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2500.23 | 0.325677 | 282.011ms | 5839 | 4890 | 257277 | 2227.2 | 0.469145 | 1(Win) | true |
| Jsonifier (two-stage) | 2259.21 | 1.15334 | 303.626ms | 5839 | 320 | 258599 | 2464.8 | 0.423729 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1702.96 | 0.312703 | 383.186ms | 5839 | 2560 | 267654 | 3269.9 | 0.192296 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1694.05 | 0.305822 | 385.391ms | 5839 | 2560 | 258703 | 3287.1 | 1.52487 | 3(Tie) | true |
| simdjson (reflection) | 1611.26 | 1.07151 | 383.709ms | 5839 | 320 | 438824 | 3456 | 0.465116 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16504 | 1.75665 | 42.9791ms | 6938 | 4890 | 242535 | 400.91 | 0.419868 | 1(Win) | true |
| Glaze | 2637.52 | 0.418283 | 253.45ms | 6960 | 2560 | 283667 | 2516.6 | 0.535315 | 2(Loss) | true |
| simdjson (reflection) | 339.41 | 0.405982 | 1996.36ms | 6938 | 40 | 250549 | 19494.4 | 0.109553 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17348.2 | 3.57794 | 41.313ms | 6938 | 1280 | 238362 | 381.4 | 0.262881 | 1(Win) | true |
| Glaze | 2838.03 | 0.595544 | 235.859ms | 6960 | 1280 | 248327 | 2338.8 | 0.879917 | 2(Loss) | true |
| simdjson (reflection) | 347.463 | 0.112767 | 1931.2ms | 6938 | 1280 | 590240 | 19042.6 | 0.131457 | 3(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1814.76 | 0.79206 | 261.633ms | 4857 | 640 | 261573 | 2552.4 | 0.10958 | 1(Win) | true |
| Jsonifier (two-stage) | 1481.18 | 0.195056 | 316.919ms | 4857 | 4890 | 181948 | 3127.23 | 0.145101 | 2(Loss) | true |
| Glaze | 1322.67 | 0.641291 | 355.694ms | 4857 | 640 | 322792 | 3502 | 0.0114207 | 3(Loss) | true |
| simdjson (reflection) | 1087.32 | 0.349916 | 430.176ms | 4857 | 1280 | 284417 | 4260 | 0.121917 | 4(Loss) | true |
| simdjson (ondemand) | 980 | 0.163373 | 484.506ms | 4857 | 4890 | 291578 | 4726.52 | 0.408261 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2547.15 | 0.598365 | 224.847ms | 4857 | 2560 | 303109 | 1818.5 | 0.268729 | 1(Win) | true |
| Glaze | 2137.67 | 0.267284 | 261.794ms | 4857 | 4890 | 164024 | 2166.84 | 0.386307 | 2(Loss) | true |
| Jsonifier (two-stage) | 1976.78 | 0.809104 | 277.503ms | 4857 | 640 | 230042 | 2343.2 | 0.136379 | 3(Loss) | true |
| simdjson (reflection) | 1340.08 | 0.321184 | 390.334ms | 4857 | 2560 | 315515 | 3456.5 | 0.217454 | 4(Loss) | true |
| simdjson (ondemand) | 1064.43 | 0.258489 | 451.509ms | 4857 | 4890 | 618725 | 4351.63 | 0.251884 | 5(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11520.6 | 1.78333 | 43.6449ms | 4857 | 4890 | 251395 | 402.061 | 4.32313 | 1(Win) | true |
| simdjson (reflection) | 9315.47 | 1.45848 | 52.107ms | 4857 | 4890 | 257181 | 497.237 | 0.869855 | 2(Loss) | true |
| Glaze | 2729.2 | 0.572368 | 171.327ms | 4857 | 2560 | 241578 | 1697.2 | 0.469153 | 3(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14492.8 | 2.11274 | 34.4581ms | 4857 | 4890 | 222963 | 319.607 | 0.526809 | 1(Win) | true |
| simdjson (reflection) | 10133.8 | 1.57774 | 48.756ms | 4857 | 4890 | 254315 | 457.083 | 0.435734 | 2(Loss) | true |
| Glaze | 2851.16 | 0.877751 | 164.095ms | 4857 | 1280 | 260283 | 1624.6 | 0.0615157 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1880.46 | 2.19103 | 362.346ms | 6701 | 40 | 221772 | 3398.4 | 0.18797 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1851.7 | 0.439971 | 352.409ms | 6701 | 1280 | 295120 | 3451.2 | 0.023175 | 1(Tie) | true |
| Glaze | 1561.11 | 0.247868 | 424.582ms | 6701 | 1280 | 131784 | 4093.6 | 0.0391007 | 3(Loss) | true |
| simdjson (reflection) | 1426.21 | 0.548733 | 451.334ms | 6701 | 1280 | 773826 | 4480.8 | 0.0356952 | 4(Loss) | true |
| simdjson (ondemand) | 1295.68 | 0.122531 | 498.3ms | 6701 | 4890 | 178603 | 4932.21 | 0.0855178 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2408.36 | 0.384242 | 310.678ms | 6701 | 2560 | 266127 | 2653.5 | 0.230415 | 1(Win) | true |
| Jsonifier | 2109.67 | 0.399574 | 338.001ms | 6701 | 4890 | 716394 | 3029.18 | 0.0322396 | 2(Loss) | true |
| Glaze | 2078.63 | 0.288353 | 350.529ms | 6701 | 4890 | 384309 | 3074.41 | 0.488487 | 3(Loss) | true |
| simdjson (reflection) | 1742.98 | 0.22327 | 411.84ms | 6701 | 4890 | 327690 | 3666.45 | 0.2244 | 4(Loss) | true |
| simdjson (ondemand) | 1629.18 | 0.140857 | 432.939ms | 6701 | 4890 | 149281 | 3922.56 | 0.316063 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14791.5 | 1.52238 | 50.0411ms | 7376 | 4890 | 256312 | 475.563 | 0.175653 | 1(Win) | true |
| Glaze | 2473.38 | 0.469441 | 294.532ms | 7376 | 1280 | 228156 | 2844 | 0.183176 | 2(Loss) | true |
| simdjson (reflection) | 356.066 | 0.0991048 | 2047.13ms | 7376 | 2560 | 981318 | 19755.6 | 0.0324064 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15774.4 | 1.63821 | 47.8589ms | 7376 | 4890 | 260968 | 445.932 | 0.164444 | 1(Win) | true |
| Glaze | 2512.25 | 1.36299 | 304.191ms | 7376 | 160 | 233034 | 2800 | 0.459242 | 2(Loss) | true |
| simdjson (reflection) | 357.857 | 0.0683091 | 1978.6ms | 7376 | 4890 | 881632 | 19656.7 | 0.0922498 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze STATISTICAL TIE | 1463.4 | 1.13346 | 114.713ms | 1691 | 640 | 99851.2 | 1102 | 0.397686 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1451.87 | 0.521954 | 115.403ms | 1691 | 4890 | 164363 | 1110.75 | 0.121402 | 1(Tie) | true |
| Jsonifier (two-stage) | 1348.29 | 0.507617 | 123.038ms | 1691 | 4890 | 180261 | 1196.08 | 0.14067 | 3(Loss) | true |
| simdjson (ondemand) | 1215.36 | 0.740363 | 135.629ms | 1691 | 2560 | 247062 | 1326.9 | 0.477056 | 4(Loss) | true |
| simdjson (reflection) | 1167.45 | 0.519109 | 141.524ms | 1691 | 4890 | 251441 | 1381.35 | 0.41432 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 2063.39 | 0.766897 | 101.502ms | 1691 | 4890 | 175674 | 781.559 | 1.93738 | 1(Win) | true |
| Jsonifier | 1954.27 | 1.85046 | 100.652ms | 1691 | 640 | 149230 | 825.2 | 1.48042 | 2(Loss) | true |
| Jsonifier (two-stage) | 1836.33 | 1.17454 | 111.07ms | 1691 | 1280 | 136186 | 878.2 | 0.204545 | 3(Loss) | true |
| simdjson (ondemand) | 1549.3 | 0.431424 | 124.898ms | 1691 | 2560 | 51625.8 | 1040.9 | 0.0288295 | 4(Loss) | true |
| simdjson (reflection) | 1401.34 | 0.6462 | 138.677ms | 1691 | 2560 | 141571 | 1150.8 | 0.0869716 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11654 | 3.29731 | 18.9089ms | 1996 | 4890 | 141840 | 163.337 | 1.24702 | 1(Win) | true |
| simdjson (reflection) | 8768.01 | 3.93841 | 22.558ms | 1996 | 2560 | 187155 | 217.1 | 2.50236 | 2(Loss) | true |
| Glaze | 3170.44 | 1.62496 | 62.1279ms | 1996 | 2560 | 243673 | 600.4 | 0.133422 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15585.3 | 3.84424 | 14.9898ms | 1996 | 4890 | 107800 | 122.137 | 1.26386 | 1(Win) | true |
| simdjson (reflection) | 12039.9 | 3.31141 | 18.5042ms | 1996 | 4890 | 134033 | 158.102 | 4.08311 | 2(Loss) | true |
| Glaze | 3836.22 | 2.00198 | 52.639ms | 1996 | 2560 | 252623 | 496.2 | 0.567491 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1658.9 | 0.693225 | 128.894ms | 2158 | 2560 | 189344 | 1240.6 | 0.0483403 | 1(Win) | true |
| Jsonifier (two-stage) | 1561.95 | 1.03129 | 135.954ms | 2158 | 1280 | 236339 | 1317.6 | 0.0606796 | 2(Loss) | true |
| simdjson (ondemand) | 1493.6 | 0.515412 | 141.318ms | 2158 | 4890 | 246633 | 1377.9 | 0.34731 | 3(Loss) | true |
| simdjson (reflection) | 1432.22 | 0.580126 | 150.482ms | 2158 | 4890 | 339811 | 1436.95 | 0.0451787 | 4(Loss) | true |
| Glaze | 1391.12 | 1.04832 | 147.584ms | 2158 | 1280 | 307872 | 1479.4 | 0.666848 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2275.11 | 0.482627 | 113.723ms | 2158 | 4890 | 93203.5 | 904.586 | 0.0678651 | 1(Win) | true |
| Glaze | 2182.89 | 0.72441 | 116.751ms | 2158 | 1280 | 59706 | 942.8 | 0.212585 | 2(Loss) | true |
| Jsonifier (two-stage) | 2018.27 | 0.997132 | 124.879ms | 2158 | 2560 | 264661 | 1019.7 | 0.403702 | 3(Loss) | true |
| simdjson (ondemand) | 1879.82 | 0.772788 | 139.228ms | 2158 | 1280 | 91622.1 | 1094.8 | 1.48313 | 4(Loss) | true |
| simdjson (reflection) | 1703.24 | 0.723444 | 143.11ms | 2158 | 2560 | 195614 | 1208.3 | 0.518689 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14857.4 | 3.02014 | 21.0199ms | 2866 | 4890 | 150949 | 183.964 | 1.20085 | 1(Win) | true |
| Glaze | 3009.51 | 0.493211 | 94.582ms | 2866 | 4890 | 98115 | 908.198 | 2.08108 | 2(Loss) | true |
| simdjson (reflection) | 396.722 | 0.114718 | 694.585ms | 2866 | 4890 | 305460 | 6889.54 | 0.0820701 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16973 | 3.29155 | 18.5421ms | 2866 | 4890 | 137387 | 161.034 | 1.85575 | 1(Win) | true |
| Glaze | 3357.71 | 0.721209 | 83.4258ms | 2866 | 4890 | 168538 | 814.017 | 0.669945 | 2(Loss) | true |
| simdjson (reflection) | 399.642 | 0.327015 | 693.305ms | 2866 | 320 | 160064 | 6839.2 | 0.19925 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1667.45 | 0.427811 | 253.985ms | 4390 | 2560 | 295372 | 2510.8 | 0.143175 | 1(Win) | true |
| Jsonifier (two-stage) | 1324.8 | 0.250696 | 320.218ms | 4390 | 2560 | 160680 | 3160.2 | 0.126735 | 2(Loss) | true |
| simdjson (reflection) | 1104.3 | 0.558604 | 385.521ms | 4390 | 640 | 287040 | 3791.2 | 0.231579 | 3(Loss) | true |
| Glaze | 1086.36 | 0.295758 | 389.7ms | 4390 | 1280 | 166288 | 3853.8 | 0.202808 | 4(Loss) | true |
| simdjson (ondemand) | 782.482 | 0.15067 | 541.245ms | 4390 | 4890 | 317791 | 5350.45 | 0.220943 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2073.41 | 0.326907 | 246.224ms | 4390 | 640 | 27886.1 | 2019.2 | 0.039604 | 1(Win) | true |
| Jsonifier (two-stage) | 1563.58 | 0.532261 | 310.344ms | 4390 | 1280 | 259986 | 2677.6 | 0.0897129 | 2(Loss) | true |
| Glaze | 1302.06 | 0.277366 | 370.09ms | 4390 | 2560 | 203618 | 3215.4 | 0.405946 | 3(Loss) | true |
| simdjson (reflection) | 1246.91 | 0.818611 | 380.462ms | 4390 | 320 | 241748 | 3357.6 | 0.0238322 | 4(Loss) | true |
| simdjson (ondemand) | 885.362 | 0.168793 | 528.26ms | 4390 | 4890 | 311535 | 4728.72 | 0.0555026 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10376.4 | 1.78333 | 42.8129ms | 4390 | 4890 | 253165 | 403.475 | 0.217299 | 1(Win) | true |
| simdjson (reflection) | 8564.98 | 1.48135 | 51.0961ms | 4390 | 4890 | 256392 | 488.808 | 0.536442 | 2(Loss) | true |
| Glaze | 1865.13 | 0.288744 | 229.065ms | 4390 | 4890 | 205421 | 2244.69 | 0.324801 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11208.3 | 1.87524 | 40.201ms | 4390 | 4890 | 239923 | 373.53 | 0.438196 | 1(Win) | true |
| simdjson (reflection) | 9148.97 | 1.56486 | 48.4739ms | 4390 | 4890 | 250753 | 457.607 | 0.107718 | 2(Loss) | true |
| Glaze | 1972.78 | 0.483077 | 234.903ms | 4390 | 1280 | 134529 | 2122.2 | 0.0282646 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2469.78 | 0.427372 | 367.59ms | 9378 | 1280 | 306568 | 3621.2 | 0.0662325 | 1(Win) | true |
| Jsonifier (two-stage) | 2303.99 | 0.166966 | 401.687ms | 9378 | 4890 | 205412 | 3881.78 | 0.0999687 | 2(Loss) | true |
| simdjson (reflection) | 1799.51 | 0.611686 | 484.79ms | 9378 | 640 | 591493 | 4970 | 1.99558 | 3(Loss) | true |
| Glaze | 1675.83 | 0.513877 | 543.828ms | 9378 | 320 | 240675 | 5336.8 | 0.105042 | 4(Loss) | true |
| simdjson (ondemand) | 1490.86 | 0.392683 | 603.766ms | 9378 | 30 | 16647.7 | 5998.93 | 0 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2841.75 | 0.693682 | 370.409ms | 9378 | 320 | 152518 | 3147.2 | 0.459653 | 1(Win) | true |
| Jsonifier (two-stage) | 2624.28 | 1.65069 | 387.827ms | 9378 | 80 | 253174 | 3408 | 0.0938086 | 2(Loss) | true |
| simdjson (reflection) | 2239.41 | 0.116503 | 461.914ms | 9378 | 4890 | 105860 | 3993.7 | 0.377126 | 3(Loss) | true |
| Glaze | 1908.08 | 0.405721 | 518.722ms | 9378 | 640 | 231452 | 4687.2 | 0.0683177 | 4(Loss) | true |
| simdjson (ondemand) | 1664.44 | 0.195871 | 588.162ms | 9378 | 2560 | 283572 | 5373.3 | 0.117384 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 22589 | 1.4778 | 51.4491ms | 11521 | 4890 | 252655 | 486.4 | 0.0616396 | 1(Win) | true |
| Glaze | 2864.85 | 0.479662 | 391.185ms | 11521 | 640 | 216584 | 3835.2 | 0.313873 | 2(Loss) | true |
| simdjson (reflection) | 336.321 | 0.074538 | 3326.62ms | 11521 | 2560 | 1.51799e+06 | 32669 | 0.00979618 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 23497.2 | 3.00114 | 50.2108ms | 11521 | 1280 | 252075 | 467.6 | 3.22848 | 1(Win) | true |
| Glaze | 3193.14 | 0.314297 | 350.702ms | 11521 | 2560 | 299409 | 3440.9 | 0.323634 | 2(Loss) | true |
| simdjson (reflection) | 336.455 | 0.281887 | 3432.04ms | 11521 | 160 | 1.3558e+06 | 32656 | 1.22919 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2684.29 | 0.822977 | 169.583ms | 4669 | 1280 | 238547 | 1658.8 | 0.432173 | 1(Win) | true |
| Jsonifier (two-stage) | 1852.82 | 0.421232 | 244.777ms | 4669 | 2560 | 262339 | 2403.2 | 0.0916285 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1354.06 | 0.652581 | 327.096ms | 4669 | 640 | 294726 | 3288.4 | 0.0364786 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1345.23 | 0.444834 | 335.332ms | 4669 | 1280 | 277499 | 3310 | 0.31519 | 3(Tie) | true |
| simdjson (ondemand) | 1142.07 | 0.203443 | 397.018ms | 4669 | 2560 | 161060 | 3898.8 | 0.0102606 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3096.03 | 0.982346 | 168.98ms | 4669 | 1280 | 255492 | 1438.2 | 0.0139082 | 1(Win) | true |
| Jsonifier (two-stage) | 2010.25 | 0.558893 | 238.013ms | 4669 | 1280 | 196162 | 2215 | 0.243199 | 2(Loss) | true |
| Glaze | 1529.51 | 0.428868 | 309.876ms | 4669 | 2560 | 399054 | 2911.2 | 0.66198 | 3(Loss) | true |
| simdjson (reflection) | 1433.52 | 1.7554 | 342.326ms | 4669 | 30 | 89189.2 | 3106.13 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1162.34 | 0.725808 | 401.992ms | 4669 | 640 | 494768 | 3830.8 | 1.14575 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14892.9 | 2.19864 | 32.5688ms | 4669 | 4890 | 211302 | 298.981 | 0.49774 | 1(Win) | true |
| simdjson (reflection) | 9116.14 | 1.4978 | 52.8069ms | 4669 | 4890 | 261723 | 488.442 | 0.297669 | 2(Loss) | true |
| Glaze | 1994.46 | 0.288352 | 227.202ms | 4669 | 4890 | 202653 | 2232.54 | 0.119011 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16127 | 2.32385 | 30.0439ms | 4669 | 4890 | 201311 | 276.103 | 3.86383 | 1(Win) | true |
| simdjson (reflection) | 9708.21 | 1.57494 | 49.462ms | 4669 | 4890 | 255155 | 458.654 | 0.493773 | 2(Loss) | true |
| Glaze | 2276.67 | 0.321386 | 200.266ms | 4669 | 1280 | 50572.3 | 1955.8 | 0.0102249 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2896.07 | 1.1403 | 263.924ms | 7932 | 320 | 283879 | 2612 | 1.24017 | 1(Win) | true |
| Jsonifier (two-stage) | 2691.28 | 0.23975 | 286.339ms | 7932 | 4890 | 222063 | 2810.76 | 0.166239 | 2(Loss) | true |
| simdjson (reflection) | 2073.05 | 0.299423 | 369.418ms | 7932 | 2560 | 305603 | 3649 | 0.0548396 | 3(Loss) | true |
| Glaze | 1988.58 | 0.509204 | 387.451ms | 7932 | 640 | 240129 | 3804 | 0.0841928 | 4(Loss) | true |
| simdjson (ondemand) | 1777.01 | 0.233068 | 432.123ms | 7932 | 2560 | 251995 | 4256.9 | 0.119949 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3276.4 | 0.613479 | 250.26ms | 7932 | 1280 | 256792 | 2308.8 | 0.172951 | 1(Win) | true |
| Jsonifier (two-stage) | 2896.15 | 0.289228 | 276.198ms | 7932 | 4890 | 279071 | 2611.93 | 0.216499 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 2217.56 | 1.1932 | 412.029ms | 7932 | 160 | 265070 | 3411.2 | 0.28222 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2187.99 | 0.316462 | 363.89ms | 7932 | 2560 | 306448 | 3457.3 | 0.0144642 | 3(Tie) | true |
| simdjson (ondemand) | 1934.98 | 0.17394 | 433.621ms | 7932 | 4890 | 226112 | 3909.37 | 1.60267 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16530.2 | 3.72504 | 59.2202ms | 9249 | 640 | 252857 | 533.6 | 0.149701 | 1(Win) | true |
| Glaze | 2406.83 | 0.391275 | 372.666ms | 9249 | 1280 | 263194 | 3664.8 | 0.951351 | 2(Loss) | true |
| simdjson (reflection) | 344.529 | 0.115522 | 2583.05ms | 9249 | 2560 | 2.23926e+06 | 25601.7 | 0.0950057 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18999.3 | 1.54392 | 50.0739ms | 9249 | 4890 | 251231 | 464.255 | 0.119736 | 1(Win) | true |
| Glaze | 2597.09 | 0.226318 | 344.679ms | 9249 | 4890 | 288910 | 3396.32 | 0.0288753 | 2(Loss) | true |
| simdjson (reflection) | 342.806 | 0.235186 | 2593.13ms | 9249 | 320 | 1.17184e+06 | 25730.4 | 0.245022 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 633.288 | 0.0936448 | 702.067ms | 4604 | 4890 | 206132 | 6933.2 | 0.0533026 | 1(Win) | true |
| Jsonifier (two-stage) | 537.604 | 0.124022 | 848.586ms | 4604 | 2560 | 262656 | 8167.2 | 0.122591 | 2(Loss) | true |
| simdjson (reflection) | 533.061 | 0.378282 | 831.793ms | 4604 | 320 | 310669 | 8236.8 | 0.155642 | 3(Loss) | true |
| Glaze | 453.305 | 0.250024 | 980.728ms | 4604 | 640 | 375347 | 9686 | 0.0123906 | 4(Loss) | true |
| simdjson (ondemand) | 391.441 | 0.249521 | 1129.28ms | 4604 | 640 | 501340 | 11216.8 | 0.156662 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 808.112 | 0.217181 | 683.788ms | 4604 | 2560 | 356459 | 5433.3 | 0.308311 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 645.922 | 0.23311 | 819.712ms | 4604 | 1280 | 321397 | 6797.6 | 0.129625 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 644.714 | 0.115735 | 815.927ms | 4604 | 4890 | 303789 | 6810.33 | 0.0651336 | 2(Tie) | true |
| Glaze | 534.339 | 0.15762 | 977.589ms | 4604 | 2560 | 429439 | 8217.1 | 0.340693 | 4(Loss) | true |
| simdjson (ondemand) | 452.615 | 0.102812 | 1109.95ms | 4604 | 4890 | 486416 | 9700.78 | 0.0410145 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2507.84 | 0.577264 | 191.851ms | 4918 | 1280 | 149189 | 1870.2 | 0.203601 | 1(Win) | true |
| simdjson (reflection) | 2090.28 | 0.291066 | 228.033ms | 4918 | 4890 | 208572 | 2243.8 | 0.120276 | 2(Loss) | true |
| Glaze | 1097.68 | 0.496139 | 461.665ms | 4604 | 40 | 15753.8 | 4000 | 0.160256 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2525.94 | 0.641657 | 187.94ms | 4918 | 1280 | 181697 | 1856.8 | 0.27927 | 1(Win) | true |
| simdjson (reflection) | 2108.44 | 0.285069 | 226.152ms | 4918 | 4890 | 196637 | 2224.48 | 0.0574716 | 2(Loss) | true |
| Glaze | 1168.37 | 0.473198 | 388.275ms | 4604 | 640 | 202386 | 3758 | 0.244213 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1854.36 | 0.187594 | 949.564ms | 18245 | 1280 | 396597 | 9383.2 | 0.00852515 | 1(Win) | true |
| simdjson (reflection) | 1817.36 | 0.0976852 | 989.677ms | 18245 | 4890 | 427731 | 9574.19 | 0.43479 | 2(Loss) | true |
| Jsonifier | 1748.72 | 0.257856 | 1004.74ms | 18245 | 640 | 421288 | 9950 | 0.036194 | 3(Loss) | true |
| simdjson (ondemand) | 1388.63 | 0.160197 | 1268.42ms | 18245 | 1280 | 515745 | 12530.2 | 0.421197 | 4(Loss) | true |
| Glaze | 1317.17 | 0.141554 | 1367.47ms | 18245 | 1280 | 447571 | 13210 | 0.154667 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2203.56 | 0.208548 | 954.148ms | 18245 | 1280 | 347103 | 7896.2 | 0.139502 | 1(Win) | true |
| simdjson (reflection) | 2127.34 | 0.0896632 | 952.063ms | 18245 | 4890 | 262997 | 8179.12 | 0.0700011 | 2(Loss) | true |
| Jsonifier | 2039.15 | 0.150556 | 992.226ms | 18245 | 4890 | 807044 | 8532.86 | 0.159572 | 3(Loss) | true |
| simdjson (ondemand) | 1582.66 | 0.176404 | 1246.11ms | 18245 | 640 | 240718 | 10994 | 0.0618137 | 4(Loss) | true |
| Glaze | 1492.42 | 0.0885674 | 1309.71ms | 18245 | 4890 | 521390 | 11658.8 | 0.305287 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8679.8 | 0.253304 | 276.966ms | 24893 | 4890 | 234707 | 2735.06 | 0.137818 | 1(Win) | true |
| Glaze | 3333.64 | 0.544603 | 720.874ms | 24579 | 30 | 43992 | 7031.47 | 0 | 2(Loss) | true |
| simdjson (reflection) | 325.738 | 0.13458 | 7447.61ms | 24893 | 160 | 1.53922e+06 | 72880 | 0.214686 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9302.47 | 0.313275 | 261.033ms | 24893 | 4890 | 312549 | 2551.99 | 0.349581 | 1(Win) | true |
| Glaze | 3783.09 | 0.117982 | 626.167ms | 24579 | 4890 | 261320 | 6196.09 | 0.171207 | 2(Loss) | true |
| simdjson (reflection) | 323.495 | 0.0719406 | 7505.82ms | 24893 | 2560 | 7.13523e+06 | 73385.4 | 0.146409 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 714.844 | 0.147762 | 624.44ms | 4604 | 2560 | 210870 | 6142.2 | 0.300467 | 1(Win) | true |
| Jsonifier (two-stage) | 595.225 | 0.118709 | 746.014ms | 4604 | 4890 | 374961 | 7376.57 | 0.0519034 | 2(Loss) | true |
| simdjson (reflection) | 530.877 | 0.101071 | 837.375ms | 4604 | 4890 | 341702 | 8270.68 | 0.267884 | 3(Loss) | true |
| Glaze | 424.109 | 0.281775 | 1008.42ms | 4604 | 2560 | 2.17851e+06 | 10352.8 | 0.170292 | 4(Loss) | true |
| simdjson (ondemand) | 383.603 | 0.195715 | 1160.18ms | 4604 | 640 | 321170 | 11446 | 0.00349479 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 954.777 | 0.183347 | 599.972ms | 4604 | 4890 | 347633 | 4598.68 | 0.416661 | 1(Win) | true |
| Jsonifier (two-stage) | 745.985 | 0.17489 | 729.281ms | 4604 | 2560 | 271256 | 5885.8 | 0.172999 | 2(Loss) | true |
| simdjson (reflection) | 644.85 | 0.157238 | 824.481ms | 4604 | 2560 | 293434 | 6808.9 | 0.338115 | 3(Loss) | true |
| Glaze | 535.813 | 0.139053 | 959.61ms | 4604 | 2560 | 332386 | 8194.5 | 0.3097 | 4(Loss) | true |
| simdjson (ondemand) | 352.351 | 0.82852 | 1202.7ms | 4604 | 640 | 6.8219e+06 | 12461.2 | 1.36461 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2545.45 | 0.343709 | 187.598ms | 4918 | 4890 | 196128 | 1842.57 | 0.0853764 | 1(Win) | true |
| simdjson (reflection) | 1864.12 | 0.319164 | 253.763ms | 4918 | 4890 | 315330 | 2516.02 | 2.2234 | 2(Loss) | true |
| Glaze | 1087.83 | 0.162239 | 416.452ms | 4604 | 2560 | 109772 | 4036.2 | 0.942424 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2574.47 | 0.653401 | 197.823ms | 4918 | 1280 | 181372 | 1821.8 | 0.0109794 | 1(Win) | true |
| simdjson (reflection) | 2135.39 | 0.522013 | 226.812ms | 4918 | 1280 | 168266 | 2196.4 | 0.344828 | 2(Loss) | true |
| Glaze | 1170.92 | 0.195686 | 385.225ms | 4604 | 4890 | 263295 | 3749.8 | 0.0987148 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2031.75 | 0.111941 | 860.479ms | 18245 | 4890 | 449405 | 8563.96 | 0.558441 | 1(Win) | true |
| Jsonifier | 1978.73 | 0.191437 | 924.235ms | 18245 | 1280 | 362723 | 8793.4 | 0.0568285 | 2(Loss) | true |
| simdjson (reflection) | 1804 | 0.131411 | 978.63ms | 18245 | 2560 | 411259 | 9645.1 | 0.473978 | 3(Loss) | true |
| simdjson (ondemand) | 1354.81 | 0.0969887 | 1297.4ms | 18245 | 2560 | 397205 | 12843 | 0.139958 | 4(Loss) | true |
| Glaze | 1321.91 | 0.0781783 | 1328.25ms | 18245 | 4890 | 517806 | 13162.6 | 0.0816649 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2484.34 | 0.162065 | 853.945ms | 18245 | 2560 | 329826 | 7003.8 | 0.249055 | 1(Win) | true |
| Jsonifier | 2390.61 | 0.414616 | 869.581ms | 18245 | 320 | 291417 | 7278.4 | 0.198238 | 2(Loss) | true |
| simdjson (reflection) | 2112.6 | 0.207454 | 957.767ms | 18245 | 1280 | 373686 | 8236.2 | 0.00728438 | 3(Loss) | true |
| simdjson (ondemand) | 1529.35 | 0.093841 | 1278.46ms | 18245 | 4890 | 557401 | 11377.2 | 0.258522 | 4(Loss) | true |
| Glaze | 1493.45 | 0.0956618 | 1312.06ms | 18245 | 4890 | 607424 | 11650.7 | 0.0259475 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8874.03 | 0.836692 | 315.843ms | 24893 | 640 | 320644 | 2675.2 | 0.238663 | 1(Win) | true |
| Glaze | 3333.64 | 0.6469 | 723.118ms | 24579 | 30 | 62070.9 | 7031.47 | 0.483092 | 2(Loss) | true |
| simdjson (reflection) | 322.313 | 0.0808065 | 7768.25ms | 24893 | 4890 | 1.73221e+07 | 73654.4 | 1.06884 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7829.24 | 0.621799 | 311.643ms | 24893 | 1280 | 455015 | 3032.2 | 0.817928 | 1(Win) | true |
| Glaze | 3839.16 | 0.433867 | 720.93ms | 24579 | 160 | 112277 | 6105.6 | 0.521376 | 2(Loss) | true |
| simdjson (reflection) | 323.729 | 0.0793921 | 7476.51ms | 24893 | 1280 | 4.33867e+06 | 73332.4 | 0.0343523 | 3(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1318.68 | 0.689673 | 365.067ms | 5094 | 640 | 413148 | 3684 | 0.392413 | 1(Win) | true |
| Jsonifier (two-stage) | 1131.9 | 0.228357 | 439.581ms | 5094 | 2560 | 245905 | 4291.9 | 0.281134 | 2(Loss) | true |
| simdjson (reflection) | 904.457 | 0.203606 | 543.125ms | 5094 | 2560 | 306170 | 5371.2 | 0.253845 | 3(Loss) | true |
| Glaze | 869.476 | 0.158043 | 563.989ms | 5094 | 4890 | 381297 | 5587.29 | 0.272637 | 4(Loss) | true |
| simdjson (ondemand) | 755.844 | 0.131834 | 654.955ms | 5094 | 4890 | 351091 | 6427.28 | 0.0936494 | 5(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1846.28 | 0.295622 | 361.2ms | 5094 | 4890 | 295873 | 2631.25 | 0.318377 | 1(Win) | true |
| Jsonifier (two-stage) | 1451.54 | 0.618232 | 433.046ms | 5094 | 640 | 273995 | 3346.8 | 0.299688 | 2(Loss) | true |
| Glaze | 1147.6 | 0.447681 | 529.461ms | 5094 | 640 | 229855 | 4233.2 | 0.198826 | 3(Loss) | true |
| simdjson (reflection) | 1085.64 | 0.347592 | 571.822ms | 5094 | 1280 | 309668 | 4474.8 | 0.356284 | 4(Loss) | true |
| simdjson (ondemand) | 949.945 | 0.164829 | 613.569ms | 5094 | 2560 | 181897 | 5114 | 0.00782228 | 5(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13112.3 | 1.97727 | 39.1201ms | 5094 | 4890 | 262424 | 370.493 | 1.67213 | 1(Win) | true |
| simdjson (reflection) | 9426.63 | 1.40595 | 54.0301ms | 5094 | 4890 | 256717 | 515.351 | 0.321299 | 2(Loss) | true |
| Glaze | 2282.9 | 1.86066 | 219.782ms | 5094 | 80 | 125421 | 2128 | 0.150602 | 3(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14517.5 | 2.02536 | 36.6039ms | 5094 | 4890 | 224619 | 334.632 | 0.377401 | 1(Win) | true |
| simdjson (reflection) | 9862.44 | 1.47171 | 52.234ms | 5094 | 4890 | 256981 | 492.578 | 0.267766 | 2(Loss) | true |
| Glaze | 2534.04 | 0.350591 | 195.077ms | 5094 | 2560 | 115646 | 1917.1 | 0.193373 | 3(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1746.75 | 0.18687 | 446.209ms | 8051 | 4890 | 329933 | 4395.61 | 0.231309 | 1(Win) | true |
| Jsonifier (two-stage) | 1614.29 | 0.249668 | 482.181ms | 8051 | 2560 | 360996 | 4756.3 | 0.195149 | 2(Loss) | true |
| simdjson (reflection) | 1341.47 | 0.390233 | 579.636ms | 8051 | 640 | 319276 | 5723.6 | 0.895501 | 3(Loss) | true |
| Glaze | 1238.25 | 0.152919 | 628.664ms | 8051 | 2560 | 230168 | 6200.7 | 0.11759 | 4(Loss) | true |
| simdjson (ondemand) | 1132.97 | 0.161649 | 695.623ms | 8051 | 2560 | 307218 | 6776.9 | 0.00737746 | 5(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2220.37 | 0.438815 | 439.922ms | 8051 | 1280 | 294729 | 3458 | 0.848721 | 1(Win) | true |
| Jsonifier (two-stage) | 2005.49 | 0.219572 | 494.518ms | 8051 | 2560 | 180905 | 3828.5 | 0.101971 | 2(Loss) | true |
| simdjson (reflection) | 1596.2 | 0.197009 | 575.462ms | 8051 | 2560 | 229899 | 4810.2 | 0.0332737 | 3(Loss) | true |
| Glaze | 1576.14 | 0.315478 | 591.557ms | 8051 | 1280 | 302313 | 4871.4 | 1.04123 | 4(Loss) | true |
| simdjson (ondemand) | 1409.74 | 0.304336 | 646.999ms | 8051 | 1280 | 351671 | 5446.4 | 0.0953848 | 5(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16055.2 | 1.31308 | 58.0631ms | 9255 | 4890 | 254807 | 549.746 | 0.593889 | 1(Win) | true |
| Glaze | 2594.13 | 0.454129 | 362.56ms | 9255 | 1280 | 305590 | 3402.4 | 0.306604 | 2(Loss) | true |
| simdjson (reflection) | 345.145 | 0.145916 | 2643.62ms | 9255 | 1280 | 1.78225e+06 | 25572.6 | 0.245752 | 3(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17043.6 | 1.41216 | 54.388ms | 9255 | 4890 | 261520 | 517.863 | 0.128267 | 1(Win) | true |
| Glaze | 2975.21 | 0.314755 | 311.415ms | 9255 | 1280 | 111602 | 2966.6 | 0.356039 | 2(Loss) | true |
| simdjson (reflection) | 344.788 | 0.0955464 | 2607.08ms | 9255 | 2560 | 1.5315e+06 | 25599.1 | 0.169433 | 3(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 4253.8 | 1.07369 | 67.4788ms | 2889 | 4890 | 236488 | 647.696 | 0.107528 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 4250.02 | 1.07132 | 67.5251ms | 2889 | 4890 | 235863 | 648.272 | 0.398262 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 3773.7 | 0.892491 | 76.694ms | 2889 | 4890 | 207624 | 730.097 | 0.518144 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 3684.85 | 1.18542 | 78.379ms | 2889 | 2560 | 201113 | 747.7 | 0.226848 | 3(Tie) | true |
| Glaze | 2610 | 0.373453 | 107.766ms | 2889 | 4890 | 75997 | 1055.62 | 0.0927078 | 5(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 4390.7 | 1.5601 | 67.894ms | 2889 | 2560 | 245341 | 627.5 | 1.21222 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4388.95 | 1.11977 | 66.912ms | 2889 | 4890 | 241625 | 627.75 | 0.343621 | 1(Tie) | true |
| simdjson (reflection) | 3993.57 | 1.37359 | 74.2479ms | 2889 | 2560 | 229894 | 689.9 | 0.83309 | 3(Loss) | true |
| simdjson (ondemand) | 3802.33 | 1.25546 | 76.566ms | 2889 | 2560 | 211857 | 724.6 | 0.467033 | 4(Loss) | true |
| Glaze | 2680.04 | 0.264921 | 108.131ms | 2889 | 4890 | 36270.5 | 1028.03 | 0.307304 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4531.56 | 0.997389 | 83.3221ms | 3808 | 2560 | 163556 | 801.4 | 0.224104 | 1(Win) | true |
| simdjson (reflection) | 4390.73 | 0.674462 | 85.994ms | 3808 | 4890 | 152176 | 827.105 | 0.145915 | 2(Loss) | true |
| simdjson (ondemand) | 4305.43 | 0.657985 | 87.1171ms | 3808 | 4890 | 150627 | 843.491 | 0.249384 | 3(Loss) | true |
| Jsonifier | 3837.27 | 1.08673 | 88.832ms | 3808 | 1280 | 135396 | 946.4 | 2.47321 | 4(Loss) | true |
| Glaze | 3164.36 | 0.479196 | 118.503ms | 3808 | 4890 | 147896 | 1147.65 | 0.600877 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 4791.01 | 0.826495 | 81.858ms | 3808 | 4890 | 191924 | 758.001 | 2.69566 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4763.38 | 0.81704 | 81.8929ms | 3808 | 4890 | 189740 | 762.398 | 0.0522787 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 4612.13 | 1.54263 | 83.766ms | 3808 | 1280 | 188853 | 787.4 | 0.126839 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4476.58 | 0.733097 | 86.1932ms | 3808 | 4890 | 172955 | 811.243 | 1.32932 | 3(Tie) | true |
| Glaze | 2837.3 | 0.530371 | 127.815ms | 3808 | 4890 | 225348 | 1279.95 | 0.254378 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2260.74 | 0.678969 | 125.764ms | 2889 | 2560 | 175280 | 1218.7 | 1.01527 | 1(Win) | true |
| Glaze | 2009.75 | 0.716569 | 140.999ms | 2889 | 2560 | 247040 | 1370.9 | 0.385118 | 2(Loss) | true |
| Jsonifier (two-stage) | 1970.57 | 0.516436 | 143.679ms | 2889 | 4890 | 254949 | 1398.16 | 0.13158 | 3(Loss) | true |
| simdjson (reflection) | 1405.62 | 0.210572 | 199.731ms | 2889 | 4890 | 83304.2 | 1960.1 | 0.27633 | 4(Loss) | true |
| simdjson (ondemand) | 1162.59 | 0.312397 | 240.863ms | 2889 | 4890 | 268020 | 2369.86 | 0.133455 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2754.89 | 0.212785 | 116.417ms | 2889 | 2560 | 11593.3 | 1000.1 | 0.250601 | 1(Win) | true |
| Glaze STATISTICAL TIE | 2377.19 | 1.00497 | 130.819ms | 2889 | 1280 | 173655 | 1159 | 0.051742 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2326.92 | 0.490172 | 134.243ms | 2889 | 4890 | 164717 | 1184.04 | 0.15558 | 2(Tie) | true |
| simdjson (reflection) | 1595.56 | 0.398168 | 189.557ms | 2889 | 4890 | 231159 | 1726.77 | 0.0330051 | 4(Loss) | true |
| simdjson (ondemand) | 1229.22 | 0.562189 | 237.58ms | 2889 | 1280 | 203242 | 2241.4 | 0.349212 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12408.3 | 2.83901 | 25.044ms | 2963 | 4890 | 204401 | 227.73 | 2.13577 | 1(Win) | true |
| simdjson (reflection) | 9319.71 | 4.2564 | 33.738ms | 2963 | 1280 | 213184 | 303.2 | 0.263158 | 2(Loss) | true |
| Glaze | 2886.35 | 1.05115 | 94.9678ms | 2963 | 1280 | 135553 | 979 | 1.42972 | 3(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14249.2 | 2.92068 | 22.6371ms | 2963 | 4890 | 164043 | 198.308 | 0.54745 | 1(Win) | true |
| simdjson (reflection) | 10310.6 | 2.3367 | 30.026ms | 2963 | 4890 | 200544 | 274.061 | 0.0223904 | 2(Loss) | true |
| Glaze | 4019.96 | 0.938534 | 74.3739ms | 2963 | 4890 | 212828 | 702.927 | 1.90807 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2611.59 | 0.521007 | 141.306ms | 3808 | 4890 | 256672 | 1390.57 | 0.503532 | 1(Win) | true |
| Jsonifier (two-stage) | 2321.74 | 0.47629 | 159.939ms | 3808 | 4890 | 271404 | 1564.17 | 0.524758 | 2(Loss) | true |
| Glaze | 2254.44 | 0.46222 | 168.862ms | 3808 | 4890 | 271096 | 1610.86 | 0.354881 | 3(Loss) | true |
| simdjson (reflection) | 1512.16 | 0.446923 | 240.967ms | 3808 | 2560 | 294922 | 2401.6 | 2.43744 | 4(Loss) | true |
| simdjson (ondemand) | 1484.22 | 0.817028 | 269.37ms | 3808 | 640 | 255771 | 2446.8 | 0.407034 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3109.51 | 0.664701 | 135.096ms | 3808 | 2560 | 154278 | 1167.9 | 0.756288 | 1(Win) | true |
| Jsonifier (two-stage) | 2696.06 | 0.725053 | 149.818ms | 3808 | 2560 | 244182 | 1347 | 0.133452 | 2(Loss) | true |
| Glaze | 2608.34 | 0.712982 | 155.516ms | 3808 | 2560 | 252268 | 1392.3 | 0.578406 | 3(Loss) | true |
| simdjson (reflection) | 1997.25 | 0.43605 | 201.148ms | 3808 | 2560 | 160933 | 1818.3 | 1.16861 | 4(Loss) | true |
| simdjson (ondemand) | 1574.1 | 0.304491 | 246.746ms | 3808 | 4890 | 241317 | 2307.09 | 0.108731 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15572.9 | 2.40079 | 28.6021ms | 4300 | 4890 | 195442 | 263.329 | 0.89243 | 1(Win) | true |
| Glaze | 3206.51 | 0.719549 | 130.322ms | 4300 | 2560 | 216787 | 1278.9 | 0.0859375 | 2(Loss) | true |
| simdjson (reflection) | 421.621 | 0.0942247 | 979.771ms | 4300 | 4890 | 410706 | 9726.27 | 0.116031 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18003.1 | 2.6438 | 25.492ms | 4300 | 4890 | 177340 | 227.782 | 0.618493 | 1(Win) | true |
| Glaze | 3974.41 | 0.50559 | 106.389ms | 4300 | 1280 | 34833.6 | 1031.8 | 1.1307 | 2(Loss) | true |
| simdjson (reflection) | 422.354 | 0.198747 | 979.67ms | 4300 | 1280 | 476647 | 9709.4 | 0.0144169 | 3(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7698.22 | 0.0447206 | 5856.38ms | 466906 | 4890 | 3.27192e+06 | 57841.4 | 0.161998 | 1(Win) | true |
| simdjson (ondemand) | 6796.7 | 0.74426 | 6048.77ms | 466906 | 160 | 3.80392e+07 | 65513.6 | 0.374696 | 2(Loss) | true |
| Glaze | 1708.21 | 0.235283 | 6821.08ms | 466906 | 30 | 1.12843e+07 | 260668 | 0.0655158 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7740.81 | 0.113744 | 5826.06ms | 466906 | 640 | 2.73984e+06 | 57523.2 | 0.0792096 | 1(Win) | true |
| simdjson (ondemand) | 7580.98 | 0.180579 | 6058.96ms | 466906 | 320 | 3.59991e+06 | 58736 | 0.016347 | 2(Loss) | true |
| Glaze | 1705.97 | 0.149834 | 6696.91ms | 466906 | 80 | 1.22358e+07 | 261011 | 0.264117 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3232.41 | 1.1334 | 5408.6ms | 699405 | 40 | 2.18793e+08 | 206349 | 0.284079 | 1(Win) | true |
| Glaze | 2179.29 | 0.972909 | 8569.47ms | 699405 | 30 | 2.66007e+08 | 306065 | 0.194785 | 2(Loss) | true |
| simdjson (ondemand) | 1393.88 | 0.790572 | 6711.69ms | 767297 | 40 | 6.88996e+08 | 524973 | 0.0678178 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2965.62 | 0.246442 | 5729.36ms | 699405 | 1280 | 3.93247e+08 | 224912 | 1.83723 | 1(Win) | true |
| Glaze | 2079.78 | 0.445712 | 8094.49ms | 699405 | 320 | 6.53852e+08 | 320709 | 1.50452 | 2(Loss) | true |
| simdjson (ondemand) | 1398.86 | 0.970039 | 6477.35ms | 767297 | 40 | 1.02995e+09 | 523104 | 0.281013 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2298.91 | 0.0518668 | 6998.57ms | 631514 | 1280 | 2.36327e+07 | 261976 | 0.515901 | 1(Win) | true |
| Glaze | 2073.16 | 0.109437 | 7450.57ms | 631514 | 1280 | 1.29371e+08 | 290502 | 0.256207 | 2(Loss) | true |
