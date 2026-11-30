# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512)
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26100 using the MSVC 19.52.37029.0 compiler).  

Latest results: (Nov 30, 2026)
#### Here are the commits we used:
----
| Jsonifier: [b2e57bf](https://github.com/nihilai-collective/Jsonifier/commit/b2e57bf)  
| Glaze: [283c9664](https://github.com/stephenberry/glaze/commit/283c9664)  
| simdjson: [6584ccc9c](https://github.com/simdjson/simdjson/commit/6584ccc9c)  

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
*Generated with BenchmarkSuite commit: [23af44c](https://github.com/nihilai-collective/benchmarksuite/commit/23af44c)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 608.335 | 0.309523 | 147.681ms | 905 | 80 | 1542.72 | 1418.75 | 0.0880282 | 3.98493 | 1(Win) | true |
| Glaze | 508.439 | 0.147275 | 176.339ms | 905 | 40 | 250 | 1697.5 | 0.147059 | 4.77895 | 2(Loss) | true |
| simdjson (ondemand) | 162.742 | 0.14247 | 558.588ms | 905 | 30 | 1712.64 | 5303.33 | 0.0628931 | 15.0933 | 3(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 749.141 | 0.253678 | 118.501ms | 905 | 4890 | 41768 | 1152.09 | 0.00813392 | 3.23045 | 1(Win) | true |
| Glaze | 608.871 | 0.429231 | 154.902ms | 905 | 40 | 1480.77 | 1417.5 | 0.294811 | 3.99873 | 2(Loss) | true |
| simdjson (ondemand) | 170.779 | 0.0782407 | 520.023ms | 905 | 160 | 2501.57 | 5053.75 | 0.0247402 | 14.3818 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 958.973 | 0 | 94.0467ms | 905 | 30 | 0 | 900 | 0 | 2.50405 | 1(Win) | true |
| Glaze | 91.3349 | 0.451578 | 1019.04ms | 905 | 2560 | 4.66154e+06 | 9449.57 | 0.180144 | 27.0173 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1629.64 | 0.225886 | 62.75ms | 905 | 2560 | 3663.78 | 529.609 | 0.370151 | 1.43556 | 1(Win) | true |
| Glaze | 525.502 | 0.35147 | 180.806ms | 905 | 2560 | 85303.4 | 1642.38 | 0.37202 | 4.63435 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 789.533 | 0.220846 | 226.675ms | 1811 | 80 | 1867.09 | 2187.5 | 0.568182 | 3.09148 | 1(Win) | true |
| Glaze | 401.419 | 0.101499 | 410.406ms | 1811 | 40 | 762.821 | 4302.5 | 0.213509 | 6.09872 | 2(Loss) | true |
| simdjson (ondemand) | 298.259 | 0.101333 | 594.49ms | 1811 | 160 | 5509.04 | 5790.62 | 0.0323694 | 8.26127 | 3(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1100.07 | 0.467388 | 163.3ms | 1811 | 40 | 2153.85 | 1570 | 0 | 2.21052 | 1(Win) | true |
| Glaze | 385.299 | 0.103298 | 360.528ms | 1811 | 80 | 1715.19 | 4482.5 | 0.111421 | 6.36663 | 2(Loss) | true |
| simdjson (ondemand) | 336.231 | 0.174209 | 527.793ms | 1811 | 30 | 2402.3 | 5136.67 | 0.0649351 | 7.32049 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 477.619 | 0.216088 | 409.451ms | 1997 | 2560 | 190062 | 3987.46 | 0.0636357 | 5.12589 | 1(Win) | true |
| Glaze | 133.486 | 0.584663 | 1273.48ms | 1798 | 1280 | 7.21981e+06 | 12845.5 | 0.132151 | 18.4969 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 712.978 | 0.253539 | 276.098ms | 1997 | 2560 | 117418 | 2671.17 | 0.154772 | 3.43935 | 1(Win) | true |
| Glaze | 389.411 | 0.132615 | 465.025ms | 1798 | 30 | 1022.99 | 4403.33 | 0.151172 | 6.32501 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 927.466 | 0.334334 | 138.607ms | 1313 | 4890 | 99632.8 | 1350.1 | 0.22339 | 2.61623 | 1(Win) | true |
| Glaze | 370.41 | 0.277335 | 341.515ms | 1313 | 2560 | 225017 | 3380.51 | 0.17247 | 6.59807 | 2(Loss) | true |
| simdjson (ondemand) | 293.938 | 0.129385 | 433.892ms | 1313 | 80 | 2430.38 | 4260 | 0.117509 | 8.35773 | 3(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1545 | 0.149434 | 84.8309ms | 1313 | 640 | 938.747 | 810.469 | 0.290023 | 1.55041 | 1(Win) | true |
| Glaze | 433.573 | 0.212452 | 291.869ms | 1313 | 4890 | 184093 | 2888.04 | 0.161044 | 5.62221 | 2(Loss) | true |
| simdjson (ondemand) | 330.912 | 0.176565 | 381.893ms | 1313 | 4890 | 218284 | 3784.01 | 0.145363 | 7.41677 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 605.281 | 0.206384 | 210.925ms | 1313 | 160 | 2916.67 | 2068.75 | 0 | 4.03973 | 1(Win) | true |
| Glaze | 138.457 | 0.089804 | 937.512ms | 1313 | 80 | 5276.9 | 9043.75 | 0.0414479 | 17.8185 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1302.65 | 0.412382 | 110.312ms | 1313 | 160 | 2514.15 | 961.25 | 0.517464 | 1.86191 | 1(Win) | true |
| Glaze | 733.696 | 0.27141 | 180.679ms | 1313 | 30 | 643.678 | 1706.67 | 0.195695 | 3.32011 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 687.135 | 0.229013 | 596.632ms | 4215 | 40 | 7179.49 | 5850 | 0.11383 | 3.58229 | 1(Win) | true |
| Glaze | 547.835 | 0.116376 | 705.912ms | 4215 | 40 | 2916.67 | 7337.5 | 0.170068 | 4.50044 | 2(Loss) | true |
| simdjson (ondemand) | 418.297 | 0.133479 | 966.534ms | 4215 | 4890 | 804564 | 9609.78 | 0.0478445 | 5.89456 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1070.87 | 0.28581 | 472.38ms | 4215 | 2560 | 294656 | 3753.71 | 0.1908 | 2.29554 | 1(Win) | true |
| Glaze | 861.406 | 0.336658 | 561.109ms | 4215 | 1280 | 315913 | 4666.48 | 0.0251189 | 2.85706 | 2(Loss) | true |
| simdjson (ondemand) | 542.395 | 0.223666 | 836.307ms | 4215 | 2560 | 703402 | 7411.09 | 0.619445 | 4.54865 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 524.791 | 0.407969 | 776.653ms | 4215 | 1280 | 1.24993e+06 | 7659.69 | 0.201543 | 4.69976 | 1(Win) | true |
| Glaze | 424.321 | 0.142554 | 945.514ms | 4215 | 30 | 5471.26 | 9473.33 | 0.105448 | 5.81292 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3683.61 | 0.248947 | 121.125ms | 4215 | 160 | 1180.82 | 1091.25 | 0.114416 | 0.657682 | 1(Win) | true |
| Glaze | 1919.87 | 0.0916858 | 221.564ms | 4215 | 160 | 589.623 | 2093.75 | 0.0596659 | 1.27427 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 836.481 | 0.282537 | 141.35ms | 1213 | 4890 | 74656.9 | 1382.94 | 0.0158533 | 2.90236 | 1(Win) | true |
| Glaze | 350.813 | 0.0930497 | 341.412ms | 1213 | 80 | 753.165 | 3297.5 | 0.0758725 | 6.95972 | 2(Loss) | true |
| simdjson (ondemand) | 268.458 | 0.172182 | 435.084ms | 1213 | 4890 | 269187 | 4309.08 | 0.00130696 | 9.16636 | 3(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1390.66 | 0.342354 | 86.4303ms | 1213 | 4890 | 39658.9 | 831.84 | 0.0945549 | 1.72509 | 1(Win) | true |
| Glaze | 412.501 | 0.0437802 | 286.1ms | 1213 | 320 | 482.367 | 2804.38 | 0.0222816 | 5.90713 | 2(Loss) | true |
| simdjson (ondemand) | 309.859 | 0.234476 | 397.836ms | 1213 | 30 | 2298.85 | 3733.33 | 0.0892061 | 7.91772 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 591.717 | 0.20181 | 197.589ms | 1213 | 160 | 2490.57 | 1955 | 0.255102 | 4.12405 | 1(Win) | true |
| Glaze | 122.706 | 0.250072 | 965.652ms | 1213 | 4890 | 2.71789e+06 | 9427.48 | 0.105709 | 20.1071 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1405.9 | 0.446614 | 90.8853ms | 1213 | 4890 | 66036.6 | 822.822 | 0.0794773 | 1.70545 | 1(Win) | true |
| Glaze | 664.235 | 0.158439 | 183.448ms | 1213 | 320 | 2436.42 | 1741.56 | 0.233813 | 3.66487 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 867.194 | 0.464823 | 5376.28ms | 94653 | 1280 | 2.99656e+08 | 104092 | 0.617428 | 2.85421 | 1(Win) | true |
| simdjson (ondemand) | 815.382 | 0.205428 | 5685.23ms | 94653 | 2560 | 1.32406e+08 | 110707 | 0.243527 | 3.03557 | 2(Loss) | true |
| Glaze | 803.553 | 0.347696 | 6129.14ms | 94653 | 320 | 4.8819e+07 | 112336 | 0.506059 | 3.08031 | 3(Loss) | true |
| Jsonifier (two-stage) | 743.451 | 0.423057 | 6244.18ms | 94653 | 1280 | 3.37733e+08 | 121418 | 0.344652 | 3.32925 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1305.99 | 0.147216 | 8849.39ms | 94653 | 640 | 6.62646e+06 | 69118.6 | 0.028718 | 1.89504 | 1(Win) | true |
| simdjson (ondemand) | 1208.26 | 0.1818 | 9171.84ms | 94653 | 1280 | 2.36127e+07 | 74709.1 | 0.0501152 | 2.04842 | 2(Loss) | true |
| Glaze | 1055.43 | 0.221515 | 5236.97ms | 94653 | 320 | 1.14859e+07 | 85527.2 | 0.100581 | 2.34504 | 3(Loss) | true |
| Jsonifier (two-stage) | 1041.91 | 0.218375 | 5440.6ms | 94653 | 640 | 2.29082e+07 | 86636.9 | 0.172351 | 2.37536 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12225.9 | 0.114028 | 763.003ms | 94653 | 30 | 2126.44 | 7383.33 | 0.49416 | 0.201398 | 1(Win) | true |
| Glaze | 5223.97 | 0.317104 | 1745.55ms | 94653 | 4890 | 1.46818e+07 | 17279.6 | 0.078172 | 0.4731 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12361.3 | 0.154225 | 748.411ms | 94653 | 4890 | 620235 | 7302.45 | 0.0925511 | 0.19949 | 1(Win) | true |
| Glaze | 5873.37 | 0.252502 | 1597.75ms | 94653 | 1280 | 1.92767e+06 | 15369.1 | 0.0416654 | 0.42082 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1057.49 | 0.313135 | 5797.77ms | 124597 | 1280 | 1.58466e+08 | 112365 | 0.481563 | 2.34058 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1018.47 | 0.401497 | 6334.3ms | 124597 | 320 | 7.0215e+07 | 116670 | 0.493392 | 2.43018 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1016.56 | 0.235531 | 6009.16ms | 124597 | 1280 | 9.70189e+07 | 116889 | 0.169411 | 2.43477 | 2(Tie) | true |
| Jsonifier (two-stage) | 960.291 | 0.197519 | 6244.35ms | 124597 | 2560 | 1.52921e+08 | 123738 | 0.00757589 | 2.57756 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1512.36 | 0.119176 | 5025.3ms | 124597 | 1280 | 1.12226e+07 | 78569.4 | 0.108068 | 1.63652 | 1(Win) | true |
| simdjson (ondemand) | 1469.5 | 0.148314 | 5114.35ms | 124597 | 640 | 9.20483e+06 | 80860.6 | 0.0951615 | 1.68426 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1330.24 | 0.305516 | 5342.23ms | 124597 | 160 | 1.19163e+07 | 89325.6 | 0.422914 | 1.86057 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1324.93 | 0.312257 | 5660.97ms | 124597 | 160 | 1.25479e+07 | 89683.8 | 0.570961 | 1.86797 | 3(Tie) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11423.7 | 0.0913655 | 1163.47ms | 136037 | 30 | 3229.89 | 11356.7 | 0.888362 | 0.216613 | 1(Win) | true |
| Glaze | 4003.92 | 0.220477 | 3272.95ms | 136076 | 2560 | 1.30725e+07 | 32411.3 | 0.205307 | 0.617689 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11542.3 | 0.502116 | 1133.43ms | 136037 | 320 | 1.01927e+06 | 11240 | 1.58156 | 0.214005 | 1(Win) | true |
| Glaze | 4257.88 | 0.423567 | 3086.44ms | 136076 | 160 | 2.6665e+06 | 30478.1 | 0.00205069 | 0.580996 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 587.587 | 1.00025 | 5492.59ms | 2251027 | 80 | 1.06838e+11 | 3.6535e+06 | 6.21086 | 4.21348 | -(Win) | false |
| Jsonifier (two-stage) | 560.433 | 0.751608 | 5852.21ms | 2251027 | 80 | 6.63112e+10 | 3.83051e+06 | 0.721455 | 4.41767 | 2(Loss) | true |
| simdjson (ondemand) | 192.061 | 1.59237 | 7683.13ms | 2251027 | 30 | 9.5037e+11 | 1.11774e+07 | 0.853299 | 12.8907 | 3(Loss) | true |
| Glaze | 179.524 | 0.994814 | 8393.58ms | 2251027 | 40 | 5.66058e+11 | 1.1958e+07 | 1.34263 | 13.791 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 713.683 | 1.83986 | 5468.98ms | 2251027 | 40 | 1.22512e+11 | 3.00798e+06 | 1.38307 | 3.46901 | 1(Win) | true |
| Jsonifier (two-stage) | 668.804 | 0.765717 | 5851.03ms | 2251027 | 80 | 4.83272e+10 | 3.20983e+06 | 1.33228 | 3.70182 | 2(Loss) | true |
| simdjson (ondemand) | 212.101 | 0.26261 | 7632.86ms | 2251027 | 40 | 2.8259e+10 | 1.01213e+07 | 0.517809 | 11.6728 | 3(Loss) | true |
| Glaze | 189.038 | 1.23014 | 8336.81ms | 2251027 | 30 | 5.85452e+11 | 1.13562e+07 | 0.313673 | 13.0968 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1093.54 | 0.11893 | 5676.62ms | 2090326 | 160 | 7.52076e+08 | 1.82297e+06 | 1.56487 | 2.26392 | 1(Win) | true |
| Glaze | 678.634 | 0.0713342 | 9108.3ms | 2090234 | 160 | 7.02481e+08 | 2.93738e+06 | 0.181656 | 3.64814 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1356.78 | 0.0656724 | 9365.91ms | 2090326 | 160 | 1.48969e+08 | 1.46928e+06 | 0.23814 | 1.82473 | 1(Win) | true |
| Glaze | 886.099 | 0.0735376 | 7037.8ms | 2090234 | 80 | 2.18945e+08 | 2.24964e+06 | 0.279658 | 2.79403 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 1205.91 | 0.749275 | 6554.63ms | 5373214 | 40 | 4.05488e+10 | 4.24931e+06 | 3.73768 | 2.05302 | -(Win) | false |
| Jsonifier (two-stage) | 1167.81 | 1.28276 | 6604.3ms | 5373214 | 30 | 9.50463e+10 | 4.38795e+06 | 1.46573 | 2.12 | 2(Loss) | true |
| simdjson (ondemand) | 426.634 | 0.359272 | 8558.18ms | 5373214 | 40 | 7.4484e+10 | 1.2011e+07 | 0.637914 | 5.80311 | 3(Loss) | true |
| Glaze | 403.814 | 0.25065 | 8900.06ms | 5373214 | 30 | 3.03503e+10 | 1.26897e+07 | 0.867628 | 6.13107 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1476.71 | 0.788722 | 6516.62ms | 5373214 | 40 | 2.99631e+10 | 3.47008e+06 | 0.415906 | 1.67655 | 1(Win) | true |
| Jsonifier (two-stage) | 1365.22 | 1.63031 | 6613.25ms | 5373214 | 80 | 2.99565e+11 | 3.75345e+06 | 1.37904 | 1.81346 | 2(Loss) | true |
| simdjson (ondemand) | 453.985 | 0.253354 | 8466.65ms | 5373214 | 30 | 2.45337e+10 | 1.12874e+07 | 1.83348 | 5.45349 | 3(Loss) | true |
| Glaze | 395.277 | 0.913059 | 9514.23ms | 5373214 | 40 | 5.60431e+11 | 1.29638e+07 | 1.82382 | 6.26349 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2274.44 | 0.103171 | 8884.85ms | 6661989 | 80 | 6.64459e+08 | 2.79338e+06 | 0.949046 | 1.08851 | 1(Win) | true |
| Glaze | 1105.23 | 0.130676 | 8751.76ms | 6661897 | 30 | 1.6928e+09 | 5.74838e+06 | 0.816758 | 2.24002 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3410.48 | 0.0849187 | 5956.86ms | 6661989 | 30 | 7.50765e+07 | 1.86289e+06 | 0.831509 | 0.725929 | 1(Win) | true |
| Glaze | 2258.94 | 0.0917403 | 8676.08ms | 6661897 | 40 | 2.66298e+08 | 2.81251e+06 | 0.141636 | 1.096 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1346.58 | 0.233001 | 9339.62ms | 500299 | 80 | 5.45255e+07 | 354321 | 0.342313 | 1.83834 | 1(Win) | true |
| Jsonifier (two-stage) | 1092.12 | 0.485628 | 5794.43ms | 500299 | 30 | 1.35035e+08 | 436877 | 1.74377 | 2.2667 | 2(Loss) | true |
| Glaze | 621.275 | 0.284506 | 9587.52ms | 500299 | 30 | 1.43217e+08 | 767973 | 0.015628 | 3.98489 | 3(Loss) | true |
| simdjson (ondemand) | 560.681 | 0.34819 | 5652.69ms | 500299 | 40 | 3.51173e+08 | 850970 | 0.0704581 | 4.41558 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1514.24 | 0.0944986 | 9165.18ms | 500299 | 1280 | 1.13483e+08 | 315091 | 0.376469 | 1.63485 | 1(Win) | true |
| Jsonifier (two-stage) | 1226.84 | 0.288818 | 5534.81ms | 500299 | 160 | 2.0186e+08 | 388902 | 0.309528 | 2.01782 | 2(Loss) | true |
| Glaze | 742.756 | 0.126675 | 8998.28ms | 500299 | 320 | 2.11886e+08 | 642368 | 0.195314 | 3.3331 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 543.927 | 0.228288 | 6005.51ms | 500299 | 80 | 3.20801e+08 | 877181 | 4.35167 | 4.55149 | -(Loss) | false |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5379.78 | 0.473568 | 9101.55ms | 500299 | 160 | 2.82238e+07 | 88688.1 | 0.13442 | 0.460003 | 1(Win) | true |
| Glaze | 2874.16 | 0.133715 | 8541.3ms | 500299 | 2560 | 1.26137e+08 | 166004 | 0.104768 | 0.861208 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5377.31 | 0.0753137 | 9190.98ms | 500299 | 4890 | 2.18367e+07 | 88728.9 | 0.126577 | 0.460208 | 1(Win) | true |
| Glaze | 3058.08 | 0.615496 | 8177.14ms | 500299 | 40 | 3.68868e+07 | 156020 | 0.0363333 | 0.809454 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2365.07 | 0.289642 | 6116.03ms | 1151920 | 160 | 2.89601e+08 | 464492 | 0.48146 | 1.04672 | 1(Win) | true |
| Jsonifier (two-stage) | 2265.58 | 0.324593 | 6226.99ms | 1151920 | 160 | 3.96356e+08 | 484891 | 1.04349 | 1.09269 | 2(Loss) | true |
| Glaze | 1320.56 | 0.351477 | 5355.25ms | 1151920 | 30 | 2.56475e+08 | 831890 | 0.0810058 | 1.87471 | 3(Loss) | true |
| simdjson (ondemand) | 1275.45 | 0.168788 | 5666.2ms | 1151920 | 80 | 1.69079e+08 | 861308 | 0.255352 | 1.94104 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2654.16 | 0.384283 | 6115.18ms | 1151920 | 30 | 7.58952e+07 | 413900 | 1.12594 | 0.932719 | 1(Win) | true |
| Jsonifier (two-stage) | 2559.23 | 0.37137 | 6088.05ms | 1151920 | 40 | 1.01648e+08 | 429252 | 0.938837 | 0.967297 | 2(Loss) | true |
| Glaze | 1452.23 | 0.176971 | 5276.95ms | 1151920 | 80 | 1.43372e+08 | 756460 | 2.17289 | 1.70476 | 3(Loss) | true |
| simdjson (ondemand) | 1203.68 | 0.113795 | 6172.22ms | 1151920 | 160 | 1.7258e+08 | 912664 | 0.113617 | 2.05681 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3254.43 | 0.891084 | 5620.51ms | 1439562 | 80 | 1.13042e+09 | 421848 | 0.331364 | 0.760553 | 1(Win) | true |
| Glaze | 1977.33 | 0.2067 | 8990.43ms | 1439584 | 80 | 1.64773e+08 | 694319 | 0.85339 | 1.25187 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9384.04 | 0.115869 | 7542.39ms | 1439562 | 2560 | 7.35622e+07 | 146299 | 0.653736 | 0.263758 | 1(Win) | true |
| Glaze | 5362.29 | 0.396352 | 6557.98ms | 1439584 | 640 | 6.59047e+08 | 256028 | 0.480764 | 0.461624 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1237.55 | 0.269167 | 4402.26ms | 56369 | 640 | 8.74939e+06 | 43438.8 | 0.274846 | 1.9993 | 1(Win) | true |
| Jsonifier (two-stage) | 918.052 | 0.862327 | 5875.63ms | 56369 | 80 | 2.03977e+07 | 58556.2 | 0.517123 | 2.69507 | 2(Loss) | true |
| Glaze | 876.465 | 0.233401 | 6061.06ms | 56369 | 2560 | 5.24636e+07 | 61334.6 | 0.301255 | 2.82326 | 3(Loss) | true |
| simdjson (ondemand) | 720.953 | 0.300784 | 7515.06ms | 56369 | 640 | 3.21926e+07 | 74564.7 | 0.653271 | 3.43245 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1792.48 | 0.479016 | 3652.78ms | 56369 | 160 | 3.30211e+06 | 29990.6 | 0.282132 | 1.38007 | 1(Win) | true |
| Jsonifier (two-stage) | 1246.45 | 0.101436 | 4964.86ms | 56369 | 2560 | 4.89951e+06 | 43128.7 | 0.145671 | 1.98484 | 2(Loss) | true |
| Glaze | 1152.66 | 0.240575 | 5192.2ms | 56369 | 1280 | 1.61134e+07 | 46637.7 | 0.575693 | 2.14658 | 3(Loss) | true |
| simdjson (ondemand) | 949.887 | 0.512161 | 6447.24ms | 56369 | 80 | 6.7211e+06 | 56593.8 | 0.156574 | 2.60542 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9827.73 | 0.155569 | 569.996ms | 56369 | 30 | 2172.41 | 5470 | 0 | 0.24981 | 1(Win) | true |
| Glaze | 2747.44 | 0.238999 | 2009.27ms | 56369 | 1280 | 2.79915e+06 | 19566.5 | 0.396503 | 0.899465 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10419.2 | 0.262717 | 533.464ms | 56369 | 2560 | 470359 | 5159.49 | 0.308698 | 0.236256 | 1(Win) | true |
| Glaze | 2967.05 | 0.0942297 | 1837.88ms | 56369 | 4890 | 1.42533e+06 | 18118.2 | 0.605476 | 0.833048 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1374.05 | 0.106425 | 5922.62ms | 83958 | 4890 | 1.88069e+07 | 58271.9 | 0.469135 | 1.8008 | 1(Win) | true |
| Jsonifier (two-stage) | 1326.19 | 0.711562 | 6027.69ms | 83958 | 40 | 7.38244e+06 | 60375 | 0.168676 | 1.86617 | 2(Loss) | true |
| Glaze | 1179.68 | 0.117535 | 6726.56ms | 83958 | 4890 | 3.11196e+07 | 67872.9 | 0.498044 | 2.09768 | 3(Loss) | true |
| simdjson (ondemand) | 1059.91 | 0.228351 | 7650.71ms | 83958 | 1280 | 3.80894e+07 | 75542.8 | 0.406632 | 2.33473 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1860.9 | 0.512644 | 4792.72ms | 83958 | 640 | 3.11378e+07 | 43026.7 | 0.39118 | 1.32944 | 1(Win) | true |
| Jsonifier (two-stage) | 1735.69 | 0.184636 | 5204.05ms | 83958 | 640 | 4.64295e+06 | 46130.8 | 0.0944111 | 1.42544 | 2(Loss) | true |
| Glaze | 1495.84 | 0.187555 | 6045.45ms | 83958 | 1280 | 1.2901e+07 | 53527.6 | 0.197572 | 1.65418 | 3(Loss) | true |
| simdjson (ondemand) | 1358.77 | 0.222618 | 6566.67ms | 83958 | 640 | 1.10138e+07 | 58927.3 | 0.00556799 | 1.82122 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10246.5 | 0.0958531 | 926.538ms | 94370 | 30 | 2126.44 | 8783.33 | 0.189394 | 0.240852 | 1(Win) | true |
| Glaze | 2841.75 | 0.0987447 | 3150.95ms | 94370 | 4890 | 4.78226e+06 | 31670 | 0.0524517 | 0.870387 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10408.6 | 0.457291 | 905.845ms | 94370 | 640 | 1.00058e+06 | 8646.56 | 0.043351 | 0.237155 | 1(Win) | true |
| Glaze | 3108.08 | 0.14259 | 2948.43ms | 94370 | 1280 | 2.18209e+06 | 28956.2 | 0.0458456 | 0.795766 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1010.74 | 0.339641 | 5169.75ms | 53331 | 2560 | 7.4775e+07 | 50319.7 | 0.625617 | 2.44765 | 1(Win) | true |
| Jsonifier (two-stage) | 906.087 | 0.415537 | 5699.49ms | 53331 | 1280 | 6.96386e+07 | 56132 | 0.0171222 | 2.73023 | 2(Loss) | true |
| Glaze | 883.624 | 0.181363 | 5738.4ms | 53331 | 2560 | 2.78974e+07 | 57558.9 | 0.109043 | 2.80001 | 3(Loss) | true |
| simdjson (ondemand) | 631.374 | 0.146132 | 8307.15ms | 53331 | 1280 | 1.77373e+07 | 80555.1 | 0.101632 | 3.91958 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1603.99 | 0.275276 | 4018.54ms | 53331 | 640 | 4.87606e+06 | 31708.6 | 0.451931 | 1.54193 | 1(Win) | true |
| Jsonifier (two-stage) | 1239.05 | 0.13948 | 4932.79ms | 53331 | 2560 | 8.39166e+06 | 41048 | 0.0478899 | 1.99653 | 2(Loss) | true |
| Glaze | 1220.67 | 0.105894 | 5038.09ms | 53331 | 4890 | 9.51955e+06 | 41665.9 | 0.77156 | 2.02672 | 3(Loss) | true |
| simdjson (ondemand) | 776.681 | 0.204255 | 7346.07ms | 53331 | 4890 | 8.74842e+07 | 65484.3 | 0.479562 | 3.18629 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10406.6 | 0.728588 | 554.954ms | 58581 | 320 | 489565 | 5368.44 | 0.27434 | 0.236318 | 1(Win) | true |
| Glaze | 4509.97 | 0.108873 | 1239.58ms | 58581 | 40 | 7275.64 | 12387.5 | 0.466342 | 0.547409 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11026 | 0.0985589 | 530.47ms | 58581 | 160 | 3990.17 | 5066.88 | 0.284513 | 0.223378 | 1(Win) | true |
| Glaze | 5248.2 | 0.165376 | 1083.43ms | 58581 | 4890 | 1.51547e+06 | 10645 | 0.134951 | 0.470269 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1070.04 | 0.211466 | 5805.26ms | 65103 | 4890 | 7.36198e+07 | 58023.3 | 0.543563 | 2.31221 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 1064.33 | 0.38151 | 5918.76ms | 65103 | 160 | 7.92466e+06 | 58334.4 | 0.222275 | 2.325 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1054.26 | 0.985632 | 6084.07ms | 65103 | 320 | 1.07818e+08 | 58891.9 | 0.281502 | 2.3471 | 1(Tie) | true |
| simdjson (ondemand) | 737.748 | 0.477193 | 8362.85ms | 65103 | 80 | 1.29022e+07 | 84157.5 | 0.0593771 | 3.35453 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1563.78 | 0.153814 | 4820.05ms | 65103 | 2560 | 9.54725e+06 | 39703.1 | 0.394804 | 1.58192 | 1(Win) | true |
| Glaze | 1430.29 | 0.612564 | 5201.49ms | 65103 | 80 | 5.6565e+06 | 43408.8 | 0.55887 | 1.72958 | 2(Loss) | true |
| Jsonifier (two-stage) | 1409.84 | 0.308774 | 5190.37ms | 65103 | 640 | 1.18337e+07 | 44038.3 | 0.00816118 | 1.75469 | 3(Loss) | true |
| simdjson (ondemand) | 907.254 | 0.308936 | 7716.38ms | 65103 | 320 | 1.43032e+07 | 68434.1 | 0.458641 | 2.72769 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9126.17 | 0.184088 | 827.693ms | 78778 | 4890 | 1.12303e+06 | 8232.21 | 0.387334 | 0.270068 | 1(Win) | true |
| Glaze | 3982.1 | 0.377014 | 1887.63ms | 78778 | 640 | 3.23804e+06 | 18866.6 | 0.00165634 | 0.620737 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9563.19 | 0.347482 | 816.62ms | 78778 | 1280 | 953850 | 7856.02 | 1.50548 | 0.257864 | 1(Win) | true |
| Glaze | 4524.27 | 0.124823 | 1703.78ms | 78778 | 4890 | 2.10093e+06 | 16605.7 | 0.079812 | 0.546145 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1116.06 | 0.125081 | 1017.22ms | 11812 | 30 | 4781.61 | 10093.3 | 0.0660066 | 2.21032 | 1(Win) | true |
| Jsonifier (two-stage) | 947.95 | 0.121602 | 1233.54ms | 11812 | 30 | 6264.37 | 11883.3 | 0.140056 | 2.60477 | 2(Loss) | true |
| Glaze | 737.444 | 0.343208 | 1519.7ms | 11812 | 640 | 1.75907e+06 | 15275.5 | 0.267687 | 3.34967 | 3(Loss) | true |
| simdjson (ondemand) | 559.973 | 0.12464 | 2016.67ms | 11812 | 4890 | 3.07423e+06 | 20116.7 | 0.15348 | 4.41442 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1268.2 | 0.0978099 | 1027.78ms | 11812 | 40 | 3019.23 | 8882.5 | 0.0657154 | 1.94318 | 1(Win) | true |
| Jsonifier (two-stage) | 1015.4 | 0.346368 | 1226.46ms | 11812 | 640 | 944986 | 11093.9 | 0.026753 | 2.43146 | 2(Loss) | true |
| Glaze | 856.629 | 0.183266 | 1451.04ms | 11812 | 2560 | 1.48684e+06 | 13150.2 | 0.0955586 | 2.88355 | 3(Loss) | true |
| simdjson (ondemand) | 632.38 | 0.103314 | 1950.95ms | 11812 | 30 | 10160.9 | 17813.3 | 0.0747943 | 3.90822 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6504.4 | 0.150649 | 178.95ms | 11812 | 320 | 2178.29 | 1731.88 | 0.0721241 | 0.374132 | 1(Win) | true |
| Glaze | 2417.34 | 0.227933 | 456.783ms | 11812 | 40 | 4512.82 | 4660 | 0.0714796 | 1.01666 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6996.09 | 0.492675 | 163.086ms | 11812 | 2560 | 161100 | 1610.16 | 0 | 0.347286 | 1(Win) | true |
| Glaze | 2855.46 | 0.201933 | 421.096ms | 11812 | 40 | 2538.46 | 3945 | 0.126904 | 0.86065 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1906.68 | 0.353289 | 1292.26ms | 25388 | 640 | 1.28807e+06 | 12698.4 | 0.494621 | 1.29524 | 1(Win) | true |
| Jsonifier (two-stage) | 1815.44 | 0.121827 | 1350.13ms | 25388 | 30 | 7919.54 | 13336.7 | 0.373506 | 1.36199 | 2(Loss) | true |
| Glaze | 1283.23 | 0.19721 | 1930.55ms | 25388 | 2560 | 3.54442e+06 | 18867.9 | 0.043044 | 1.92584 | 3(Loss) | true |
| simdjson (ondemand) | 1158.17 | 0.119398 | 2140.79ms | 25388 | 4890 | 3.0466e+06 | 20905.2 | 0.178394 | 2.13435 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2141.38 | 0.094187 | 1285.08ms | 25388 | 30 | 3402.3 | 11306.7 | 0 | 1.15383 | 1(Win) | true |
| Jsonifier (two-stage) | 2020.37 | 0.210955 | 1349.35ms | 25388 | 2560 | 1.63611e+06 | 11983.9 | 1.03198 | 1.22217 | 2(Loss) | true |
| Glaze | 1440.61 | 0.14245 | 1865.37ms | 25388 | 30 | 17195.4 | 16806.7 | 0.17882 | 1.71558 | 3(Loss) | true |
| simdjson (ondemand) | 1325.16 | 0.118355 | 1980.05ms | 25388 | 4890 | 2.28669e+06 | 18270.9 | 0.718171 | 1.86535 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10715.1 | 0.161883 | 283.43ms | 31235 | 80 | 1620.25 | 2780 | 0 | 0.228847 | 1(Win) | true |
| Glaze | 3722.05 | 0.321196 | 810.016ms | 31235 | 640 | 422901 | 8003.12 | 0.744128 | 0.662899 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11209 | 0.209287 | 272.779ms | 31235 | 80 | 2474.68 | 2657.5 | 0.188501 | 0.21815 | 1(Win) | true |
| Glaze | 3993.2 | 0.463758 | 749.582ms | 31235 | 320 | 382978 | 7459.69 | 0.0544891 | 0.617664 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1435.28 | 0.507372 | 7357.95ms | 108313 | 80 | 1.06667e+07 | 71968.8 | 0.247756 | 1.72391 | 1(Win) | true |
| Jsonifier (two-stage) | 1054.95 | 0.125955 | 5015.76ms | 108313 | 1280 | 1.94685e+07 | 97914.7 | 0.163141 | 2.34611 | 2(Loss) | true |
| Glaze | 965.68 | 0.190457 | 5611.04ms | 108313 | 640 | 2.65625e+07 | 106966 | 0.231477 | 2.56304 | 3(Loss) | true |
| simdjson (ondemand) | 763.373 | 0.220904 | 7079.18ms | 108313 | 640 | 5.71842e+07 | 135314 | 0.832265 | 3.24239 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1717.23 | 0.127833 | 6434.79ms | 108313 | 1280 | 7.56833e+06 | 60152.3 | 0.978322 | 1.4411 | 1(Win) | true |
| Jsonifier (two-stage) | 1197.71 | 0.357728 | 9350.49ms | 108313 | 160 | 1.52295e+07 | 86244.4 | 0.2521 | 2.06639 | 2(Loss) | true |
| Glaze | 1040.78 | 0.106819 | 5423.03ms | 108313 | 1280 | 1.43865e+07 | 99248.4 | 0.310158 | 2.37809 | 3(Loss) | true |
| simdjson (ondemand) | 832.602 | 0.61776 | 6516.02ms | 108313 | 30 | 1.76217e+07 | 124063 | 0.289335 | 2.97265 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12586.8 | 0.100062 | 863.037ms | 108313 | 30 | 2022.99 | 8206.67 | 0.285132 | 0.195765 | 1(Win) | true |
| Glaze | 2731.29 | 0.23246 | 3784.39ms | 108313 | 640 | 4.94653e+06 | 37819.2 | 0.324546 | 0.905599 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13125.2 | 0.241766 | 814.64ms | 108313 | 80 | 28962 | 7870 | 0.286716 | 0.187883 | 1(Win) | true |
| Glaze | 2955.7 | 0.196526 | 3533.14ms | 108313 | 640 | 3.01899e+06 | 34947.8 | 0.117002 | 0.836988 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1801.75 | 0.423019 | 9750.51ms | 183677 | 80 | 1.35311e+07 | 97221.2 | 0.251347 | 1.37368 | 1(Win) | true |
| Jsonifier (two-stage) | 1750.85 | 0.418702 | 5467.04ms | 183677 | 80 | 1.40382e+07 | 100048 | 0.14223 | 1.41343 | 2(Loss) | true |
| Glaze | 1276.51 | 0.222327 | 7109.04ms | 183677 | 320 | 2.97846e+07 | 137224 | 0.353097 | 1.93906 | 3(Loss) | true |
| simdjson (ondemand) | 1247.38 | 0.174543 | 7176ms | 183677 | 640 | 3.845e+07 | 140429 | 0.223922 | 1.98427 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2012.64 | 0.120914 | 9010.94ms | 183677 | 1280 | 1.41755e+07 | 87034.1 | 0.21103 | 1.22971 | 1(Win) | true |
| Jsonifier (two-stage) | 1888.71 | 0.357228 | 9729.73ms | 183677 | 160 | 1.75627e+07 | 92745 | 0.203102 | 1.31044 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1406.68 | 0.611645 | 6813.7ms | 183677 | 160 | 9.28189e+07 | 124526 | 0.4651 | 1.75963 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1404.86 | 0.095179 | 6628.12ms | 183677 | 2560 | 3.60548e+07 | 124687 | 0.809101 | 1.7619 | 3(Tie) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12024.6 | 0.240569 | 1742.82ms | 213963 | 2560 | 4.26639e+06 | 16969.5 | 0.00920683 | 0.20552 | 1(Win) | true |
| Glaze | 3196.16 | 0.133413 | 6480.53ms | 213963 | 2560 | 1.85719e+07 | 63842.6 | 0.159213 | 0.774235 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12593.1 | 0.325828 | 1666.89ms | 213963 | 640 | 1.7839e+06 | 16203.4 | 0.240496 | 0.196224 | 1(Win) | true |
| Glaze | 3440.67 | 0.10955 | 6010.68ms | 213963 | 1280 | 5.40285e+06 | 59305.5 | 0.463866 | 0.719219 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 609.02 | 0.185799 | 9321.18ms | 1834197 | 30 | 8.54357e+08 | 2.8722e+06 | 2.58445 | 4.0652 | -(Win) | false |
| Jsonifier (two-stage) | 572.951 | 0.395999 | 9502.74ms | 1834197 | 160 | 2.33866e+10 | 3.05301e+06 | 0.297783 | 4.32109 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 182.418 | 0.485221 | 6905.52ms | 1834197 | 40 | 8.6596e+10 | 9.58913e+06 | 3.01305 | 13.5722 | -(Loss) | false |
| simdjson (ondemand) | 114.26 | 0.312963 | 10685.3ms | 1834197 | 40 | 9.18226e+10 | 1.53092e+07 | 0.772035 | 21.6678 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 705.015 | 0.200865 | 8905.13ms | 1834197 | 30 | 7.45121e+08 | 2.48112e+06 | 1.16477 | 3.51169 | 1(Win) | true |
| Jsonifier (two-stage) | 638.775 | 0.145614 | 10013.1ms | 1834197 | 30 | 4.77008e+08 | 2.73841e+06 | 0.246613 | 3.87577 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 187.023 | 0.515444 | 6742.83ms | 1834197 | 40 | 9.29657e+10 | 9.35298e+06 | 3.4836 | 13.2379 | -(Loss) | false |
| simdjson (ondemand) | 117.123 | 0.199575 | 10648.4ms | 1834197 | 40 | 3.55366e+10 | 1.49349e+07 | 1.2254 | 21.1383 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1083.32 | 0.225063 | 5350.68ms | 1922245 | 80 | 1.16038e+09 | 1.6922e+06 | 1.57796 | 2.28521 | 1(Win) | true |
| Glaze | 456.358 | 0.0880067 | 5969ms | 1833577 | 80 | 9.09723e+08 | 3.83172e+06 | 1.62342 | 5.42503 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1408.74 | 0.0869722 | 8396.53ms | 1922245 | 320 | 4.09891e+08 | 1.3013e+06 | 0.804148 | 1.75742 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 497.112 | 1.14828 | 5142.61ms | 1833577 | 80 | 1.30519e+11 | 3.51759e+06 | 4.48824 | 4.98036 | -(Loss) | false |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2018.23 | 0.206886 | 5352.12ms | 7351818 | 30 | 1.54965e+09 | 3.47396e+06 | 1.41317 | 1.22671 | 1(Win) | true |
| Jsonifier | 1882.88 | 0.72897 | 5674.05ms | 7351818 | 40 | 2.9473e+10 | 3.72368e+06 | 0.913998 | 1.31487 | 2(Loss) | true |
| Glaze | 639.575 | 1.62141 | 7720.97ms | 7351818 | 30 | 9.47791e+11 | 1.09623e+07 | 1.76236 | 3.87094 | 3(Loss) | true |
| simdjson (ondemand) | 452.816 | 1.62391 | 10876.5ms | 7351818 | 40 | 2.52888e+12 | 1.54836e+07 | 1.14317 | 5.46744 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2187.4 | 0.129372 | 5498.37ms | 7351818 | 40 | 6.8782e+08 | 3.20528e+06 | 0.392207 | 1.13183 | 1(Win) | true |
| Jsonifier (two-stage) | 2166.35 | 0.303219 | 5327.51ms | 7351818 | 40 | 3.85215e+09 | 3.23642e+06 | 1.10479 | 1.14277 | 2(Loss) | true |
| Glaze | 673.079 | 0.540847 | 7636.45ms | 7351818 | 30 | 9.52196e+10 | 1.04167e+07 | 0.127996 | 3.67828 | 3(Loss) | true |
| simdjson (ondemand) | 476.381 | 1.32785 | 10579.3ms | 7351818 | 40 | 1.52771e+12 | 1.47177e+07 | 0.397266 | 5.1971 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2893.52 | 0.18121 | 10304.5ms | 10018896 | 30 | 1.07417e+09 | 3.30212e+06 | 0.0422129 | 0.85562 | 1(Win) | true |
| Glaze | 1286.75 | 0.268817 | 5211.13ms | 9930228 | 40 | 1.56568e+10 | 7.35978e+06 | 1.42322 | 1.92397 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5446.83 | 0.2564 | 5542.2ms | 10018896 | 30 | 6.06889e+08 | 1.75419e+06 | 0.14004 | 0.454517 | 1(Win) | true |
| Glaze | 2465.23 | 0.213646 | 5712.76ms | 9930228 | 30 | 2.02076e+09 | 3.8415e+06 | 0.768143 | 1.00427 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 595.437 | 0.770696 | 9144.38ms | 1834197 | 80 | 4.10088e+10 | 2.93772e+06 | 0.306186 | 4.15783 | 1(Win) | true |
| Jsonifier (two-stage) | 555.627 | 0.366759 | 9693.11ms | 1834197 | 40 | 5.33272e+09 | 3.1482e+06 | 0.881157 | 4.45581 | 2(Loss) | true |
| simdjson (ondemand) | 205.255 | 1.68201 | 6014.99ms | 1834197 | 40 | 8.21906e+11 | 8.5222e+06 | 1.38679 | 12.0617 | 3(Loss) | true |
| Glaze | 181.662 | 0.137453 | 6865.07ms | 1834197 | 30 | 5.25522e+09 | 9.62899e+06 | 1.45821 | 13.6286 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 732.641 | 0.187856 | 8744.76ms | 1834197 | 30 | 6.03504e+08 | 2.38756e+06 | 0.545959 | 3.37926 | 1(Win) | true |
| Jsonifier (two-stage) | 652.247 | 0.433582 | 9467.31ms | 1834197 | 80 | 1.08168e+10 | 2.68185e+06 | 1.84499 | 3.79577 | 2(Loss) | true |
| simdjson (ondemand) | 222.239 | 0.282616 | 5991.51ms | 1834197 | 30 | 1.48445e+10 | 7.87091e+06 | 0.360156 | 11.1403 | 3(Loss) | true |
| Glaze | 186.755 | 0.647105 | 6979.99ms | 1834197 | 40 | 1.46947e+11 | 9.36645e+06 | 0.326156 | 13.257 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1141.32 | 0.135486 | 5066.19ms | 1922245 | 40 | 1.89431e+08 | 1.60621e+06 | 0.17738 | 2.16912 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 455.422 | 0.0686854 | 6039.14ms | 1833577 | 80 | 5.56404e+08 | 3.8396e+06 | 7.17642 | 5.43618 | -(Loss) | false |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1450.49 | 0.193956 | 8430.03ms | 1922245 | 30 | 1.80267e+08 | 1.26385e+06 | 0.298719 | 1.70684 | 1(Win) | true |
| Glaze | 538.605 | 0.0906645 | 10119.7ms | 1833577 | 40 | 3.46571e+08 | 3.2466e+06 | 1.75681 | 4.59672 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2085.44 | 0.289531 | 5167.41ms | 7351818 | 40 | 3.79004e+09 | 3.36199e+06 | 0.0753841 | 1.18716 | 1(Win) | true |
| Jsonifier (two-stage) | 2000.84 | 0.253182 | 5388.82ms | 7351818 | 40 | 3.14841e+09 | 3.50415e+06 | 0.431247 | 1.23735 | 2(Loss) | true |
| simdjson (ondemand) | 737.329 | 1.12823 | 6494.72ms | 7351818 | 30 | 3.45289e+11 | 9.50897e+06 | 1.62358 | 3.35766 | 3(Loss) | true |
| Glaze | 645.49 | 1.23708 | 7701.33ms | 7351818 | 40 | 7.22217e+11 | 1.08619e+07 | 0.265865 | 3.83549 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2303.27 | 0.848438 | 5174.75ms | 7351818 | 40 | 2.66808e+10 | 3.04403e+06 | 0.158993 | 1.07486 | 1(Win) | true |
| Jsonifier | 2222.01 | 0.34917 | 5360.76ms | 7351818 | 80 | 9.71096e+09 | 3.15537e+06 | 0.404555 | 1.11421 | 2(Loss) | true |
| simdjson (ondemand) | 843.338 | 0.502147 | 6188.57ms | 7351818 | 40 | 6.9712e+10 | 8.31368e+06 | 0.496589 | 2.93564 | 3(Loss) | true |
| Glaze | 666.032 | 1.73501 | 7613.14ms | 7351818 | 30 | 1.00075e+12 | 1.05269e+07 | 2.47143 | 3.71726 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2593.46 | 0.390188 | 5516.12ms | 10018896 | 40 | 8.26589e+09 | 3.68418e+06 | 0.944108 | 0.954545 | 1(Win) | true |
| Glaze | 1021.3 | 0.290244 | 6731.93ms | 9930228 | 30 | 2.17301e+10 | 9.27272e+06 | 0.981459 | 2.42388 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5229.85 | 0.144457 | 5873.86ms | 10018896 | 30 | 2.08957e+08 | 1.82697e+06 | 0.622458 | 0.473391 | 1(Win) | true |
| Glaze | 2405.64 | 0.11025 | 6008.76ms | 9930228 | 40 | 7.53487e+08 | 3.93667e+06 | 1.74367 | 1.02916 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 773.623 | 0.136691 | 7421.45ms | 461466 | 160 | 9.67435e+07 | 568867 | 0.88715 | 3.20008 | 1(Win) | true |
| Jsonifier (two-stage) | 650.137 | 0.365013 | 9005.52ms | 461466 | 30 | 1.8315e+08 | 676917 | 0.0880671 | 3.8079 | 2(Loss) | true |
| Glaze | 583.529 | 0.335989 | 9831.36ms | 461466 | 320 | 2.05473e+09 | 754184 | 0.0411285 | 4.24258 | 3(Loss) | true |
| simdjson (ondemand) | 453.091 | 0.132807 | 6006.56ms | 461466 | 160 | 2.66237e+08 | 971302 | 1.46489 | 5.46403 | 4(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1012.74 | 0.388528 | 6731ms | 461466 | 40 | 1.14022e+08 | 434552 | 0.0569227 | 2.4445 | 1(Win) | true |
| Jsonifier (two-stage) | 791.49 | 0.337997 | 8369.93ms | 461466 | 40 | 1.41278e+08 | 556025 | 0.110729 | 3.12782 | 2(Loss) | true |
| Glaze | 734.828 | 0.111567 | 9126.2ms | 461466 | 640 | 2.85733e+08 | 598900 | 1.12234 | 3.36904 | 3(Loss) | true |
| simdjson (ondemand) | 578.085 | 0.201782 | 5513.77ms | 461466 | 80 | 1.88777e+08 | 761286 | 0.0652282 | 4.28261 | 4(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3062.04 | 0.401389 | 7444.39ms | 461466 | 320 | 1.06498e+08 | 143724 | 0.363738 | 0.80803 | 1(Win) | true |
| Glaze | 2418.94 | 0.33035 | 9444.37ms | 461466 | 320 | 1.15592e+08 | 181934 | 0.127802 | 1.02327 | 2(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9452.38 | 0.0951066 | 4704.55ms | 461466 | 4890 | 9.58798e+06 | 46558.4 | 0.17302 | 0.261751 | 1(Win) | true |
| Glaze | 2602.98 | 0.141386 | 8657.12ms | 461466 | 640 | 3.65704e+07 | 169071 | 0.201318 | 0.950931 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1082.41 | 0.791253 | 8045.63ms | 728486 | 80 | 2.06337e+09 | 641842 | 0.115426 | 2.28709 | 1(Win) | true |
| Jsonifier (two-stage) | 952.669 | 0.241289 | 9421.62ms | 728486 | 40 | 1.2385e+08 | 729255 | 0.159549 | 2.5987 | 2(Loss) | true |
| Glaze | 840.857 | 0.284092 | 5372.56ms | 728486 | 30 | 1.65286e+08 | 826227 | 0.0701494 | 2.94428 | 3(Loss) | true |
| simdjson (ondemand) | 716.341 | 0.135833 | 6341.26ms | 728486 | 80 | 1.38837e+08 | 969842 | 0.0620849 | 3.45606 | 4(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1469.26 | 0.359676 | 7571.34ms | 728486 | 40 | 1.15699e+08 | 472850 | 0.62351 | 1.68489 | 1(Win) | true |
| Jsonifier (two-stage) | 1231.2 | 0.258456 | 8394.27ms | 728486 | 80 | 1.70158e+08 | 564279 | 0.021049 | 2.01075 | 2(Loss) | true |
| Glaze | 1023.42 | 0.35748 | 9854.02ms | 728486 | 30 | 1.76667e+08 | 678837 | 0.173036 | 2.41903 | 3(Loss) | true |
| simdjson (ondemand) | 829.248 | 0.278021 | 5956.43ms | 728486 | 30 | 1.62761e+08 | 837793 | 0.31651 | 2.98553 | 4(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3421.7 | 0.995927 | 6303.27ms | 837491 | 40 | 2.16168e+08 | 233420 | 0.199527 | 0.723207 | 1(Win) | true |
| Glaze | 1837.03 | 0.4178 | 5579.29ms | 837491 | 30 | 9.89882e+07 | 434773 | 0.2575 | 1.34726 | 2(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11270.4 | 0.123855 | 7297.49ms | 837491 | 2560 | 1.97217e+07 | 70866.3 | 0.00490557 | 0.219567 | 1(Win) | true |
| Glaze | 3187.89 | 0.201876 | 6421.15ms | 837491 | 160 | 4.09302e+07 | 250540 | 0.945905 | 0.776531 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7525.44 | 0.0817248 | 6044.59ms | 466906 | 4890 | 1.14344e+07 | 59169.4 | 0.669118 | 0.328788 | 1(Win) | true |
| Jsonifier (two-stage) | 7158.69 | 0.0949649 | 6213.18ms | 466906 | 4890 | 1.70619e+07 | 62200.8 | 0.450257 | 0.345622 | 2(Loss) | true |
| simdjson (ondemand) | 3177.95 | 0.107608 | 7218.18ms | 466906 | 1280 | 2.90981e+07 | 140114 | 0.00334537 | 0.77882 | 3(Loss) | true |
| Glaze | 2610.69 | 0.0907451 | 8746.77ms | 466906 | 1280 | 3.06624e+07 | 170559 | 0.140379 | 0.948116 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 7689.2 | 0.153122 | 6073.77ms | 466906 | 1280 | 1.00642e+07 | 57909.3 | 0.336809 | 0.321753 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 7675.52 | 0.700964 | 6010.48ms | 466906 | 40 | 6.61446e+06 | 58012.5 | 0.102094 | 0.322374 | 1(Tie) | true |
| simdjson (ondemand) | 3258.22 | 0.163521 | 7134.19ms | 466906 | 640 | 3.19613e+07 | 136662 | 0.0851055 | 0.759633 | 3(Loss) | true |
| Glaze | 2782.47 | 0.165356 | 8373.68ms | 466906 | 320 | 2.24072e+07 | 160029 | 0.746205 | 0.88962 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8118.47 | 0.457486 | 7508.03ms | 631514 | 160 | 1.84287e+07 | 74183.8 | 0.258819 | 0.304774 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 8057.22 | 0.178808 | 7564.14ms | 631514 | 1280 | 2.28654e+07 | 74747.7 | 0.496406 | 0.30709 | 1(Tie) | true |
| simdjson (ondemand) | 3920.85 | 0.135616 | 7933.45ms | 631514 | 640 | 2.77721e+07 | 153604 | 0.480053 | 0.631287 | 3(Loss) | true |
| Glaze | 3213.38 | 0.144687 | 9898.98ms | 631514 | 640 | 4.70634e+07 | 187422 | 0.551502 | 0.77032 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8904.62 | 0.403986 | 7309.39ms | 631514 | 160 | 1.1945e+07 | 67634.4 | 0.238056 | 0.277859 | 1(Win) | true |
| Jsonifier | 8554.39 | 0.203452 | 7321.89ms | 631514 | 640 | 1.31308e+07 | 70403.4 | 0.0168642 | 0.289266 | 2(Loss) | true |
| simdjson (ondemand) | 4063.07 | 0.287847 | 7763.55ms | 631514 | 160 | 2.91273e+07 | 148228 | 0.0741552 | 0.609163 | 3(Loss) | true |
| Glaze | 3198.99 | 0.349498 | 9663.28ms | 631514 | 80 | 3.46352e+07 | 188265 | 0.250273 | 0.773766 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1332.23 | 0.850689 | 8247.58ms | 466906 | 320 | 2.587e+09 | 334235 | 1.03362 | 1.85805 | 1(Win) | true |
| Jsonifier (two-stage) | 1061.71 | 1.41236 | 5162.13ms | 466906 | 80 | 2.80687e+09 | 419394 | 0.481872 | 2.33166 | 2(Loss) | true |
| Glaze | 1026.7 | 0.920536 | 5552.51ms | 466906 | 160 | 2.5502e+09 | 433697 | 0.511454 | 2.4111 | 3(Loss) | true |
| simdjson (ondemand) | 950.11 | 0.797661 | 5716.84ms | 466906 | 160 | 2.23598e+09 | 468658 | 0.503947 | 2.60557 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2123.9 | 0.565399 | 6648.61ms | 466906 | 30 | 4.21522e+07 | 209650 | 0.0683212 | 1.16548 | 1(Win) | true |
| Jsonifier (two-stage) | 1515.35 | 0.269675 | 9038.32ms | 466906 | 80 | 5.02349e+07 | 293844 | 0.076088 | 1.63361 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1305.14 | 0.443346 | 9812.65ms | 466906 | 40 | 9.15139e+07 | 341170 | 0.0889889 | 1.89683 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1294.5 | 0.384938 | 9973.72ms | 466906 | 30 | 5.2597e+07 | 343977 | 0.0590776 | 1.91237 | 3(Tie) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 5046.18 | 0.160423 | 9127.41ms | 475954 | 2560 | 5.33064e+07 | 89950.3 | 0.114517 | 0.490406 | 1(Win) | true |
| Jsonifier | 3578.46 | 0.123267 | 6646.02ms | 475954 | 2560 | 6.25852e+07 | 126844 | 1.0829 | 0.691367 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12751.9 | 0.398717 | 3547.71ms | 475954 | 640 | 1.2891e+07 | 35595 | 0.302924 | 0.19399 | 1(Win) | true |
| Glaze | 5331.01 | 0.0717558 | 8611.88ms | 475954 | 4890 | 1.8253e+07 | 85144.3 | 0.0396494 | 0.464241 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 1555.06 | 0.594691 | 10031.1ms | 631514 | 640 | 3.39495e+09 | 387289 | 3.22624 | 1.59183 | -(Win) | false |
| Jsonifier (two-stage) STATISTICAL TIE | 1291.66 | 0.677396 | 5951.53ms | 631514 | 320 | 3.19229e+09 | 466266 | 1.03455 | 1.91654 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1280.72 | 0.692726 | 6068.39ms | 631514 | 640 | 6.79139e+09 | 470249 | 0.705839 | 1.93285 | 2(Tie) | true |
| simdjson (ondemand) | 1228.47 | 0.886383 | 6342.39ms | 631514 | 160 | 3.02136e+09 | 490252 | 0.182125 | 2.01518 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2046.97 | 0.224709 | 9322.44ms | 631514 | 160 | 6.9937e+07 | 294220 | 0.0973859 | 1.20935 | 1(Win) | true |
| Jsonifier (two-stage) | 1684.7 | 0.284086 | 5112.85ms | 631514 | 80 | 8.25101e+07 | 357486 | 0.209707 | 1.46944 | 2(Loss) | true |
| Glaze | 1598.85 | 0.175661 | 5373.47ms | 631514 | 160 | 7.00521e+07 | 376681 | 0.0785856 | 1.54835 | 3(Loss) | true |
| simdjson (ondemand) | 1515.73 | 0.0937668 | 5555.69ms | 631514 | 640 | 8.88383e+07 | 397339 | 0.0975008 | 1.63327 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3505.81 | 0.541794 | 9820.52ms | 716365 | 160 | 1.78353e+08 | 194871 | 0.0439587 | 0.705701 | 1(Win) | true |
| Glaze | 2277.25 | 0.179927 | 7722.76ms | 716365 | 320 | 9.32376e+07 | 300002 | 0.0667259 | 1.08657 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9681.98 | 0.11692 | 7174.12ms | 716365 | 2560 | 1.74245e+07 | 70561.9 | 0.300525 | 0.255597 | 1(Win) | true |
| Glaze | 4763.87 | 0.100653 | 7390.09ms | 716365 | 1280 | 2.66695e+07 | 143408 | 0.371603 | 0.519598 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1059.38 | 0.113625 | 241.152ms | 2632 | 320 | 2319.36 | 2369.38 | 0.477074 | 2.30355 | 1(Win) | true |
| Jsonifier (two-stage) | 968.365 | 0.402831 | 262.356ms | 2632 | 2560 | 279113 | 2592.07 | 0.0737885 | 2.52686 | 2(Loss) | true |
| Glaze | 799.545 | 0.129725 | 322.475ms | 2632 | 160 | 2653.69 | 3139.38 | 0.0199124 | 3.06108 | 3(Loss) | true |
| simdjson (ondemand) | 731.266 | 0.242123 | 352.478ms | 2632 | 40 | 2762.82 | 3432.5 | 0.411025 | 3.35644 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1412.14 | 0.217146 | 215.237ms | 2632 | 160 | 2383.65 | 1777.5 | 0.140449 | 1.72557 | 1(Win) | true |
| Glaze | 1300.55 | 0.380207 | 228.69ms | 2632 | 40 | 2153.85 | 1930 | 0 | 1.87171 | 2(Loss) | true |
| Jsonifier (two-stage) | 1274.15 | 0.276856 | 232.906ms | 2632 | 80 | 2379.75 | 1970 | 0 | 1.92122 | 3(Loss) | true |
| simdjson (ondemand) | 1018.28 | 0.165618 | 290.182ms | 2632 | 160 | 2666.67 | 2465 | 0.152362 | 2.40453 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7996.24 | 0.436054 | 35.8086ms | 2632 | 640 | 1199.11 | 313.906 | 0.752257 | 0.280154 | 1(Win) | true |
| Glaze | 3185.81 | 0.52057 | 82.1799ms | 2632 | 2560 | 43065.5 | 787.891 | 0.267009 | 0.745373 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8540.38 | 0.355412 | 33.2773ms | 2632 | 640 | 698.332 | 293.906 | 0.053135 | 0.259442 | 1(Win) | true |
| Glaze | 2248.66 | 0.434801 | 72.9749ms | 2632 | 80 | 1884.49 | 1116.25 | 0.112108 | 1.07551 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1271.88 | 0.143488 | 263.955ms | 3370 | 160 | 2103.38 | 2526.88 | 0.123824 | 1.92251 | 1(Win) | true |
| Jsonifier (two-stage) | 1224.34 | 0.185591 | 268.104ms | 3370 | 80 | 1898.73 | 2625 | 0.0951475 | 1.99407 | 2(Loss) | true |
| Glaze | 1016.98 | 0.219333 | 334.953ms | 3370 | 4890 | 234938 | 3160.22 | 0.169352 | 2.4115 | 3(Loss) | true |
| simdjson (ondemand) | 906.186 | 0.356917 | 359.869ms | 3370 | 2560 | 410203 | 3546.6 | 0.245012 | 2.7074 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1618.61 | 0.296735 | 230.643ms | 3370 | 2560 | 88869.9 | 1985.59 | 0.12015 | 1.50585 | 1(Win) | true |
| Jsonifier (two-stage) | 1569.66 | 0.274403 | 238.421ms | 3370 | 80 | 2525.32 | 2047.5 | 0.243605 | 1.55643 | 2(Loss) | true |
| simdjson (ondemand) | 1285.55 | 0.191785 | 293.138ms | 3370 | 30 | 689.655 | 2500 | 0.133156 | 1.90332 | 3(Loss) | true |
| Glaze | 902.776 | 0.255539 | 230.285ms | 3370 | 30 | 2482.76 | 3560 | 0.470367 | 2.7057 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9060.76 | 0.387842 | 43.004ms | 3643 | 640 | 1415.4 | 383.438 | 0.163265 | 0.252075 | 1(Win) | true |
| Glaze | 3198.57 | 0.125552 | 115.434ms | 3682 | 640 | 1215.86 | 1097.81 | 0.227208 | 0.753703 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9663.24 | 0.553898 | 39.753ms | 3643 | 640 | 2538.12 | 359.531 | 0.568182 | 0.234638 | 1(Win) | true |
| Glaze | 3601.47 | 0.352207 | 102.588ms | 3682 | 160 | 1886.79 | 975 | 0.645161 | 0.665756 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 499.634 | 0.165508 | 929.376ms | 4630 | 40 | 8557.69 | 8837.5 | 0.291463 | 4.93958 | 1(Win) | true |
| Jsonifier (two-stage) | 480.295 | 0.180162 | 955.657ms | 4630 | 30 | 8229.89 | 9193.33 | 0.180963 | 5.13636 | 2(Loss) | true |
| simdjson (ondemand) | 163.414 | 0.170309 | 2774.4ms | 4630 | 1280 | 2.71062e+06 | 27020.5 | 0.0138803 | 15.1342 | 3(Loss) | true |
| Glaze | 156.181 | 0.114385 | 2864.44ms | 4630 | 2560 | 2.6772e+06 | 28271.7 | 0.149826 | 15.8344 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 654.797 | 0.169505 | 893.912ms | 4630 | 30 | 3919.54 | 6743.33 | 0.491884 | 3.77064 | 1(Win) | true |
| Jsonifier (two-stage) | 593.483 | 0.134409 | 926.64ms | 4630 | 40 | 4000 | 7440 | 0.134228 | 4.15354 | 2(Loss) | true |
| simdjson (ondemand) | 172.54 | 0.441152 | 2841.52ms | 4630 | 160 | 2.03929e+06 | 25591.2 | 0.331045 | 14.3294 | 3(Loss) | true |
| Glaze | 169.235 | 0.47803 | 2922.69ms | 4630 | 320 | 4.97782e+06 | 26090.9 | 0.262994 | 14.6132 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 784.98 | 0.152639 | 342.067ms | 4630 | 40 | 2948.72 | 5625 | 0.0296384 | 3.13249 | 1(Win) | true |
| Glaze | 778.578 | 0.109533 | 557.888ms | 4630 | 80 | 3087.03 | 5671.25 | 0.154049 | 3.16703 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1409.86 | 0.117998 | 317.64ms | 4630 | 160 | 2185.14 | 3131.88 | 0.099681 | 1.73822 | 1(Win) | true |
| Glaze | 833.64 | 0.110248 | 548.013ms | 4630 | 30 | 1022.99 | 5296.67 | 0.379027 | 2.94873 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1073.25 | 0.153124 | 1048.28ms | 11579 | 4890 | 1.21378e+06 | 10289 | 0.0425699 | 2.29881 | 1(Win) | true |
| Jsonifier | 1045.04 | 0.122876 | 1094.1ms | 11579 | 30 | 5057.47 | 10566.7 | 0 | 2.36183 | 2(Loss) | true |
| simdjson (ondemand) | 397.216 | 0.364755 | 2917.99ms | 11579 | 320 | 3.29034e+06 | 27800 | 0.329397 | 6.22617 | 3(Loss) | true |
| Glaze | 347.846 | 0.52967 | 3207.5ms | 11579 | 160 | 4.52375e+06 | 31745.6 | 0.116293 | 7.11013 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1346.25 | 0.154257 | 1022.43ms | 11579 | 40 | 6403.85 | 8202.5 | 0.212895 | 1.83223 | 1(Win) | true |
| Jsonifier | 1285.28 | 0.377332 | 1063.98ms | 11579 | 1280 | 1.34525e+06 | 8591.56 | 0.0327463 | 1.91947 | 2(Loss) | true |
| simdjson (ondemand) | 407.288 | 0.325747 | 2914.18ms | 11579 | 160 | 1.24802e+06 | 27112.5 | 0.0184383 | 6.07308 | 3(Loss) | true |
| Glaze | 351.614 | 0.0979205 | 3361.79ms | 11579 | 4890 | 4.62452e+06 | 31405.5 | 0.296352 | 7.03423 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3612.06 | 0.0706484 | 416.002ms | 14795 | 160 | 1218.55 | 3906.25 | 0 | 0.680237 | 1(Win) | true |
| Glaze | 2160.9 | 0.183461 | 659.326ms | 14795 | 2560 | 367356 | 6529.49 | 0.415247 | 1.14073 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3834.13 | 0.201843 | 392.369ms | 14795 | 30 | 1655.17 | 3680 | 0.361011 | 0.641433 | 1(Win) | true |
| Glaze | 2359.96 | 0.0769805 | 600.933ms | 14795 | 80 | 1694.62 | 5978.75 | 0.0627615 | 1.04145 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 654.512 | 0.289679 | 478.979ms | 3223 | 4890 | 904956 | 4696.16 | 0.0296031 | 3.73547 | 1(Win) | true |
| Jsonifier (two-stage) | 576.317 | 0.328266 | 557.622ms | 3223 | 30 | 9195.4 | 5333.33 | 0.187852 | 4.24298 | 2(Loss) | true |
| Glaze | 420.19 | 0.205058 | 750.078ms | 3223 | 40 | 9000 | 7315 | 0.0683995 | 5.84435 | 3(Loss) | true |
| simdjson (ondemand) | 379.234 | 0.142073 | 853.629ms | 3223 | 80 | 10607.6 | 8105 | 0 | 6.50182 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 934.43 | 0.133685 | 403.893ms | 3223 | 160 | 3093.95 | 3289.38 | 0.132827 | 2.62007 | 1(Win) | true |
| Jsonifier (two-stage) | 775.532 | 0.225784 | 501.849ms | 3223 | 30 | 2402.3 | 3963.33 | 0.335289 | 3.16711 | 2(Loss) | true |
| Glaze | 527.729 | 0.104084 | 684.922ms | 3223 | 160 | 5880.11 | 5824.38 | 0.161221 | 4.66864 | 3(Loss) | true |
| simdjson (ondemand) | 436.914 | 0.162111 | 798.81ms | 3223 | 80 | 10405.1 | 7035 | 0.75188 | 5.63824 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4729.2 | 0.459626 | 69.4856ms | 3223 | 4890 | 43637.8 | 649.939 | 0.159439 | 0.498586 | 1(Win) | true |
| Glaze | 2096.29 | 0.401358 | 141.673ms | 3223 | 80 | 2770.57 | 1466.25 | 0.25641 | 1.1558 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5531.95 | 0.709127 | 75.6997ms | 3223 | 160 | 2483.88 | 555.625 | 0.336323 | 0.423518 | 1(Win) | true |
| Glaze | 2599.32 | 0.361519 | 122.754ms | 3223 | 80 | 1462.03 | 1182.5 | 0.211864 | 0.92559 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1016.77 | 0.272428 | 570.908ms | 5839 | 30 | 6678.16 | 5476.67 | 0.18226 | 2.40972 | 1(Win) | true |
| Jsonifier | 1003.56 | 0.146895 | 586.933ms | 5839 | 80 | 5314.87 | 5548.75 | 0.0675371 | 2.44003 | 2(Loss) | true |
| Glaze | 698.464 | 0.179576 | 833.496ms | 5839 | 40 | 8198.72 | 7972.5 | 0.385256 | 3.5224 | 3(Loss) | true |
| simdjson (ondemand) | 685.882 | 0.279061 | 836.712ms | 5839 | 2560 | 1.31406e+06 | 8118.75 | 0.343749 | 3.59441 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1358.17 | 0.106279 | 497.208ms | 5839 | 80 | 1518.99 | 4100 | 0 | 1.80796 | 1(Win) | true |
| Jsonifier | 1305.12 | 0.233926 | 516.869ms | 5839 | 30 | 2988.51 | 4266.67 | 0.156495 | 1.88384 | 2(Loss) | true |
| Glaze | 834.858 | 0.0889753 | 769.215ms | 5839 | 160 | 5635.22 | 6670 | 0.0374953 | 2.95099 | 3(Loss) | true |
| simdjson (ondemand) | 812.624 | 0.188307 | 792.082ms | 5839 | 40 | 6660.26 | 6852.5 | 0.0607681 | 3.03359 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5287.99 | 0.449445 | 129.556ms | 6938 | 80 | 2530.06 | 1251.25 | 0.298805 | 0.457567 | 1(Win) | true |
| Glaze | 3345.45 | 0.322089 | 216.032ms | 6960 | 320 | 13068.1 | 1984.06 | 0.015748 | 0.730129 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6300.29 | 0.401125 | 108.431ms | 6938 | 4890 | 86779.5 | 1050.2 | 0.147687 | 0.38142 | 1(Win) | true |
| Glaze | 3717.23 | 0.163538 | 183.93ms | 6960 | 160 | 1364.39 | 1785.62 | 0.104895 | 0.653852 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1101.63 | 0.11539 | 441.805ms | 4857 | 320 | 7532.82 | 4204.69 | 0.111359 | 2.22841 | 1(Win) | true |
| Jsonifier (two-stage) | 870.522 | 0.237491 | 533.898ms | 4857 | 4890 | 780870 | 5320.94 | 0.29753 | 2.82687 | 2(Loss) | true |
| Glaze | 785.157 | 0.325093 | 597.892ms | 4857 | 2560 | 941625 | 5899.45 | 0.503327 | 3.13542 | 3(Loss) | true |
| simdjson (ondemand) | 603.124 | 0.138444 | 803.596ms | 4857 | 160 | 18088.1 | 7680 | 0.146699 | 4.08341 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1613.94 | 0.190037 | 337.981ms | 4857 | 80 | 2379.75 | 2870 | 0 | 1.51586 | 1(Win) | true |
| Glaze | 1170.49 | 0.312712 | 439.84ms | 4857 | 2560 | 392037 | 3957.3 | 1.66087 | 2.09846 | 2(Loss) | true |
| Jsonifier (two-stage) | 1121.36 | 0.301846 | 475.922ms | 4857 | 2560 | 397978 | 4130.7 | 0.354933 | 2.1905 | 3(Loss) | true |
| simdjson (ondemand) | 870.893 | 0.270938 | 605.364ms | 4857 | 2560 | 531601 | 5318.67 | 0.044047 | 2.82618 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7307.07 | 0.297476 | 68.8231ms | 4857 | 640 | 2275.8 | 633.906 | 0.172244 | 0.321663 | 1(Win) | true |
| Glaze | 2646.15 | 0.123777 | 182.48ms | 4857 | 640 | 3004.47 | 1750.47 | 0.222658 | 0.920758 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8388.45 | 0.506491 | 60.2712ms | 4857 | 320 | 2503.04 | 552.188 | 0.169492 | 0.279649 | 1(Win) | true |
| Glaze | 3121.16 | 0.106282 | 153.967ms | 4857 | 640 | 1592.23 | 1484.06 | 0.232165 | 0.773305 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1184.54 | 0.177261 | 556.024ms | 6701 | 80 | 7316.46 | 5395 | 0.0463177 | 2.076 | 1(Win) | true |
| Jsonifier (two-stage) | 1129.08 | 0.288515 | 575.305ms | 6701 | 30 | 8000 | 5660 | 0.117647 | 2.17449 | 2(Loss) | true |
| Glaze | 1020.31 | 0.162088 | 681.33ms | 6701 | 30 | 3091.95 | 6263.33 | 0.634585 | 2.41091 | 3(Loss) | true |
| simdjson (ondemand) | 845.961 | 0.473676 | 760.009ms | 6701 | 640 | 819450 | 7554.22 | 0.0764716 | 2.91371 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1628.17 | 0.132138 | 464.356ms | 6701 | 80 | 2151.9 | 3925 | 0.0636537 | 1.50748 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1454.99 | 0.700707 | 499.485ms | 6701 | 640 | 606199 | 4392.19 | 0.085306 | 1.68918 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1442.13 | 0.45803 | 496.576ms | 6701 | 2560 | 1.05462e+06 | 4431.33 | 0.198825 | 1.70108 | 2(Tie) | true |
| simdjson (ondemand) | 1158.25 | 0.256326 | 620.01ms | 6701 | 2560 | 512040 | 5517.46 | 0.00212398 | 2.12547 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6816.75 | 0.284046 | 110.206ms | 7376 | 2560 | 21994 | 1031.91 | 0.00378558 | 0.352127 | 1(Win) | true |
| Glaze | 2519 | 0.268577 | 288.766ms | 7376 | 40 | 2250 | 2792.5 | 0.0298329 | 0.972797 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7314.47 | 0.40238 | 100.288ms | 7376 | 4890 | 73224.8 | 961.697 | 0.0996107 | 0.327473 | 1(Win) | true |
| Glaze | 2909.74 | 0.292026 | 258.109ms | 7376 | 40 | 1993.59 | 2417.5 | 0.240715 | 0.841405 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 990.789 | 0.389457 | 167.937ms | 1691 | 2560 | 102869 | 1627.66 | 0.158646 | 2.4487 | 1(Win) | true |
| Glaze | 932.175 | 0.471963 | 181.067ms | 1691 | 40 | 2666.67 | 1730 | 0 | 2.6173 | 2(Loss) | true |
| Jsonifier (two-stage) | 829.133 | 0.409577 | 213.812ms | 1691 | 40 | 2538.46 | 1945 | 0.0856164 | 2.94134 | 3(Loss) | true |
| simdjson (ondemand) | 608.266 | 0.262113 | 270.808ms | 1691 | 4890 | 236150 | 2651.25 | 0.324652 | 4.02079 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1186.46 | 0.350734 | 164.097ms | 1691 | 2560 | 58179.9 | 1359.22 | 0.166408 | 2.03981 | 1(Win) | true |
| Jsonifier (two-stage) | 1080.51 | 0.23158 | 178.639ms | 1691 | 80 | 955.696 | 1492.5 | 0.505051 | 2.24117 | 2(Loss) | true |
| Jsonifier | 767.022 | 0.253476 | 152.025ms | 1691 | 80 | 2272.15 | 2102.5 | 0.118765 | 3.1737 | 3(Loss) | true |
| simdjson (ondemand) | 725.404 | 0.121835 | 252.415ms | 1691 | 320 | 2347.57 | 2223.12 | 0.140371 | 3.35787 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6275.39 | 1.0989 | 25.928ms | 1996 | 30 | 333.333 | 303.333 | 0 | 0.349967 | 1(Win) | true |
| Glaze | 3031.82 | 0.159935 | 67.1506ms | 1996 | 4890 | 4930.75 | 627.853 | 0.470427 | 0.765665 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10306.8 | 0.386602 | 22.3416ms | 1996 | 2560 | 1305.1 | 184.688 | 0.0423191 | 0.199711 | 1(Win) | true |
| Glaze | 3823.8 | 0.246726 | 53.8291ms | 1996 | 640 | 965.473 | 497.812 | 0.251731 | 0.598629 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1120.02 | 0.421887 | 188.081ms | 2158 | 40 | 2403.85 | 1837.5 | 0.13587 | 2.16687 | 1(Win) | true |
| Jsonifier (two-stage) | 1083.17 | 0.437081 | 206.336ms | 2158 | 30 | 2068.97 | 1900 | 0.175747 | 2.25179 | 2(Loss) | true |
| Jsonifier | 1062.67 | 0.46206 | 198.632ms | 2158 | 30 | 2402.3 | 1936.67 | 0 | 2.27992 | 3(Loss) | true |
| simdjson (ondemand) | 799.623 | 0.215751 | 275.974ms | 2158 | 80 | 2466.77 | 2573.75 | 0.145914 | 3.05601 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1441.54 | 0.123943 | 170.403ms | 2158 | 640 | 2003.89 | 1427.66 | 0.186404 | 1.67713 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1372.02 | 0 | 190.509ms | 2158 | 30 | 0 | 1500 | 0 | 1.76064 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1366.93 | 0.342259 | 189.279ms | 2158 | 4890 | 129846 | 1505.58 | 0.222837 | 1.7759 | 2(Tie) | true |
| simdjson (ondemand) | 921.85 | 0.249128 | 261.043ms | 2158 | 80 | 2474.68 | 2232.5 | 0.337079 | 2.64307 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8608.6 | 0.67005 | 36.3268ms | 2866 | 320 | 1448.28 | 317.5 | 0.197239 | 0.258173 | 1(Win) | true |
| Glaze | 3027.98 | 0.333924 | 94.9847ms | 2866 | 4890 | 44427.4 | 902.658 | 0.524936 | 0.785122 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10582.4 | 0.533829 | 29.5954ms | 2866 | 1280 | 2433.32 | 258.281 | 0.242571 | 0.207472 | 1(Win) | true |
| Glaze | 3804.41 | 0.213529 | 76.14ms | 2866 | 640 | 1506.16 | 718.438 | 0.0870701 | 0.61805 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1044.66 | 0.398398 | 439.858ms | 4390 | 1280 | 326306 | 4007.66 | 0.268295 | 2.35239 | 1(Win) | true |
| Jsonifier (two-stage) | 912.617 | 0.112221 | 477.338ms | 4390 | 80 | 2120.25 | 4587.5 | 0.0545256 | 2.69646 | 2(Loss) | true |
| Glaze | 750.24 | 0.258143 | 578.782ms | 4390 | 4890 | 1.01475e+06 | 5580.39 | 0.199139 | 3.28153 | 3(Loss) | true |
| simdjson (ondemand) | 536.275 | 0.298553 | 809.021ms | 4390 | 1280 | 695355 | 7806.88 | 0.137909 | 4.59801 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1209.53 | 0.328756 | 405.279ms | 4390 | 2560 | 331500 | 3461.37 | 0.127361 | 2.02931 | 1(Win) | true |
| Jsonifier (two-stage) | 965.936 | 0.280693 | 494.077ms | 4390 | 4890 | 723775 | 4334.27 | 0.13553 | 2.54518 | 2(Loss) | true |
| Glaze | 900.298 | 0.604401 | 507.9ms | 4390 | 2560 | 2.02231e+06 | 4650.27 | 0.0680867 | 2.73116 | 3(Loss) | true |
| simdjson (ondemand) | 591.972 | 0.427656 | 793.043ms | 4390 | 1280 | 1.17092e+06 | 7072.34 | 0.158818 | 4.16446 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6314.6 | 0.248807 | 70.5132ms | 4390 | 2560 | 6966.33 | 663.008 | 0.123879 | 0.37417 | 1(Win) | true |
| Glaze | 2281.79 | 0.418937 | 194.353ms | 4390 | 2560 | 151258 | 1834.8 | 0.197603 | 1.06538 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6873.89 | 0.263899 | 65.4193ms | 4390 | 320 | 826.705 | 609.062 | 0.255885 | 0.341768 | 1(Win) | true |
| Glaze | 2696.7 | 0.255092 | 161.105ms | 4390 | 160 | 2509.43 | 1552.5 | 0 | 0.902745 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1757.95 | 0.101192 | 532.328ms | 9378 | 80 | 2120.25 | 5087.5 | 0.196175 | 1.39957 | 1(Win) | true |
| Jsonifier (two-stage) | 1654.18 | 0.208619 | 542.732ms | 9378 | 4890 | 622118 | 5406.65 | 0.0188917 | 1.48733 | 2(Loss) | true |
| Glaze | 1263.81 | 0.146624 | 732.794ms | 9378 | 30 | 3229.89 | 7076.67 | 0.0471254 | 1.95143 | 3(Loss) | true |
| simdjson (ondemand) | 1008.32 | 0.162635 | 903.857ms | 9378 | 4890 | 1.01757e+06 | 8869.8 | 0.611362 | 2.44191 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1964.54 | 0.175648 | 524.029ms | 9378 | 40 | 2557.69 | 4552.5 | 0.128299 | 1.25148 | 1(Win) | true |
| Jsonifier (two-stage) | 1871.04 | 0.210404 | 545.332ms | 9378 | 30 | 3034.48 | 4780 | 0.208768 | 1.31562 | 2(Loss) | true |
| Glaze | 1415.03 | 0.245041 | 699.166ms | 9378 | 2560 | 614051 | 6320.39 | 0.0086518 | 1.74118 | 3(Loss) | true |
| simdjson (ondemand) | 1136.36 | 0.207639 | 858.759ms | 9378 | 4890 | 1.30592e+06 | 7870.37 | 0.781528 | 2.17014 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9788.22 | 0.418545 | 131.999ms | 11521 | 80 | 1765.82 | 1122.5 | 0.447427 | 0.24576 | 1(Win) | true |
| Glaze | 3161.52 | 0.443856 | 360.936ms | 11521 | 1280 | 304566 | 3475.31 | 0.342867 | 0.775861 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10987.3 | 0 | 104.454ms | 11521 | 30 | 0 | 1000 | 0 | 0.219431 | 1(Win) | true |
| Glaze | 3891.6 | 0.278183 | 302.37ms | 11521 | 30 | 1850.57 | 2823.33 | 0.236686 | 0.627376 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1325.7 | 0.173198 | 359.69ms | 4669 | 80 | 2707.28 | 3358.75 | 0.111773 | 1.8554 | 1(Win) | true |
| Jsonifier (two-stage) | 950.417 | 0.180049 | 485.345ms | 4669 | 40 | 2846.15 | 4685 | 0.392857 | 2.58677 | 2(Loss) | true |
| Glaze | 780.193 | 0.248814 | 582.643ms | 4669 | 2560 | 516220 | 5707.19 | 0.176275 | 3.15618 | 3(Loss) | true |
| simdjson (ondemand) | 684.68 | 0.17264 | 656.997ms | 4669 | 30 | 3781.61 | 6503.33 | 0.204604 | 3.59419 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1452.76 | 0.249188 | 349.142ms | 4669 | 40 | 2333.33 | 3065 | 0.054407 | 1.68619 | 1(Win) | true |
| Jsonifier (two-stage) | 1023.61 | 0.0911554 | 473.173ms | 4669 | 160 | 2515.72 | 4350 | 0.172117 | 2.40096 | 2(Loss) | true |
| simdjson (ondemand) | 742.118 | 0.103362 | 610.176ms | 4669 | 40 | 1538.46 | 6000 | 0.222717 | 3.31501 | 3(Loss) | true |
| Glaze | 603.143 | 0.13583 | 528.17ms | 4669 | 80 | 8044.3 | 7382.5 | 0.922761 | 4.08314 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10910.2 | 0.374819 | 60.1239ms | 4669 | 320 | 748.824 | 408.125 | 0 | 0.209746 | 1(Win) | true |
| Glaze | 2418.26 | 0.269916 | 188.331ms | 4669 | 4890 | 120784 | 1841.29 | 0.0317932 | 1.00572 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11768.9 | 0.7832 | 41.1264ms | 4669 | 4890 | 42936.5 | 378.344 | 0.0578005 | 0.193017 | 1(Win) | true |
| Glaze | 2830.41 | 0.510067 | 161.249ms | 4669 | 2560 | 164833 | 1573.16 | 0.432654 | 0.856405 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1607.39 | 0.62777 | 486.707ms | 7932 | 640 | 558601 | 4706.09 | 0.530708 | 1.53035 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1601.99 | 0.385995 | 482.98ms | 7932 | 2560 | 850444 | 4721.95 | 0.140436 | 1.53501 | 1(Tie) | true |
| simdjson (ondemand) | 1227.34 | 0.279709 | 636.78ms | 7932 | 1280 | 380416 | 6163.36 | 0.307074 | 2.00795 | 3(Loss) | true |
| Glaze | 1117.36 | 0.175632 | 680.341ms | 7932 | 30 | 4241.38 | 6770 | 0.19656 | 2.20425 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1763.81 | 0.0685291 | 454.225ms | 7932 | 160 | 1382.08 | 4288.75 | 0.0291375 | 1.39186 | 1(Win) | true |
| Jsonifier (two-stage) | 1702.18 | 0.336709 | 471.405ms | 7932 | 2560 | 573196 | 4444.02 | 0.141317 | 1.4443 | 2(Loss) | true |
| simdjson (ondemand) | 1400.19 | 0.0808326 | 611.398ms | 7932 | 40 | 762.821 | 5402.5 | 0.138632 | 1.7625 | 3(Loss) | true |
| Glaze | 1245.53 | 0.13521 | 633.342ms | 7932 | 30 | 2022.99 | 6073.33 | 0.0549149 | 1.98267 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9402.3 | 0.289872 | 98.7356ms | 9249 | 320 | 2366.38 | 938.125 | 0.535834 | 0.254834 | 1(Win) | true |
| Glaze | 2927.17 | 0.307437 | 311.08ms | 9249 | 30 | 2574.71 | 3013.33 | 0 | 0.829841 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10407.7 | 0.511999 | 89.4697ms | 9249 | 160 | 3012.58 | 847.5 | 0.14771 | 0.229734 | 1(Win) | true |
| Glaze | 3428.78 | 0.195284 | 262.436ms | 9249 | 80 | 2018.99 | 2572.5 | 0.0970874 | 0.709666 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 406.297 | 0.193053 | 1116.75ms | 4604 | 30 | 13057.5 | 10806.7 | 0.0308356 | 6.07627 | 1(Win) | true |
| Jsonifier (two-stage) | 353.111 | 0.954508 | 1249.2ms | 4604 | 320 | 4.50772e+06 | 12434.4 | 0.125818 | 6.99352 | 2(Loss) | true |
| Glaze | 138.222 | 0.090964 | 3219.57ms | 4604 | 4890 | 4.08288e+06 | 31765.8 | 0.371808 | 17.8931 | 3(Loss) | true |
| simdjson (ondemand) | 88.1615 | 0.536654 | 4972.05ms | 4604 | 160 | 1.14294e+07 | 49803.1 | 0.221632 | 28.0628 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 498.771 | 0.174774 | 1077.32ms | 4604 | 4890 | 1.15753e+06 | 8803.07 | 0.222597 | 4.94585 | 1(Win) | true |
| Jsonifier (two-stage) | 443.987 | 0.233272 | 1184.62ms | 4604 | 2560 | 1.36237e+06 | 9889.3 | 0.233593 | 5.55868 | 2(Loss) | true |
| Glaze | 156.588 | 0.0961216 | 3117.78ms | 4604 | 30 | 21793.1 | 28040 | 0.107105 | 15.792 | 3(Loss) | true |
| simdjson (ondemand) | 98.1337 | 0.282753 | 4776.26ms | 4604 | 320 | 5.12151e+06 | 44742.2 | 0.115111 | 25.2133 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1912.65 | 0.115472 | 259.141ms | 4918 | 320 | 2565.73 | 2452.19 | 0.44405 | 1.2787 | 1(Win) | true |
| Glaze | 693.91 | 0.112998 | 657.388ms | 4604 | 40 | 2044.87 | 6327.5 | 0.0131718 | 3.54634 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2071.86 | 0.251511 | 245.919ms | 4918 | 80 | 2593.35 | 2263.75 | 0.0551876 | 1.18012 | 1(Win) | true |
| Glaze | 740.424 | 0.123744 | 615.221ms | 4604 | 40 | 2153.85 | 5930 | 0.224341 | 3.33104 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1428.16 | 0.142347 | 1249.99ms | 18245 | 30 | 9022.99 | 12183.3 | 0.246846 | 1.72939 | 1(Win) | true |
| Jsonifier | 1224.04 | 0.127321 | 1465.42ms | 18245 | 40 | 13102.6 | 14215 | 0.105411 | 2.01858 | 2(Loss) | true |
| Glaze | 533.449 | 0.528401 | 3327.66ms | 18245 | 80 | 2.3764e+06 | 32617.5 | 0.454265 | 4.63655 | 3(Loss) | true |
| simdjson (ondemand) | 338.353 | 0.620716 | 5174.85ms | 18245 | 80 | 8.15127e+06 | 51425 | 0.56221 | 7.31272 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1659.22 | 0.442405 | 1250.56ms | 18245 | 640 | 1.37752e+06 | 10486.7 | 0.0909715 | 1.48722 | 1(Win) | true |
| Jsonifier | 1423.88 | 0.0911761 | 1395.43ms | 18245 | 30 | 3724.14 | 12220 | 0.0817661 | 1.73219 | 2(Loss) | true |
| Glaze | 552.295 | 0.131267 | 3306.74ms | 18245 | 2560 | 4.37823e+06 | 31504.5 | 2.02232 | 4.47842 | 3(Loss) | true |
| simdjson (ondemand) | 371.547 | 0.560384 | 4915.63ms | 18245 | 160 | 1.10192e+07 | 46830.6 | 0.151037 | 6.65941 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5762.09 | 0.244109 | 411.005ms | 24893 | 30 | 3034.48 | 4120 | 0 | 0.423949 | 1(Win) | true |
| Glaze | 2675.48 | 0.328625 | 896.596ms | 24579 | 1280 | 1.06105e+06 | 8761.17 | 0.00267508 | 0.922159 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6171.53 | 0.271178 | 389.157ms | 24893 | 30 | 3264.37 | 3846.67 | 0.0865801 | 0.398151 | 1(Win) | true |
| Glaze | 2972.15 | 0.132265 | 803.425ms | 24579 | 30 | 3264.37 | 7886.67 | 0.254237 | 0.82989 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 474.672 | 0.157417 | 950.908ms | 4604 | 80 | 16962 | 9250 | 0.323276 | 5.19612 | 1(Win) | true |
| Jsonifier (two-stage) | 417.846 | 0.215581 | 1071.66ms | 4604 | 2560 | 1.31371e+06 | 10508 | 0.0543038 | 5.90757 | 2(Loss) | true |
| simdjson (ondemand) | 171.678 | 0.186075 | 2617.49ms | 4604 | 1280 | 2.89885e+06 | 25575.2 | 0.253265 | 14.4023 | 3(Loss) | true |
| Glaze | 150.745 | 0.412709 | 3039.97ms | 4604 | 160 | 2.31204e+06 | 29126.9 | 0.369848 | 16.4055 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 605.629 | 0.260203 | 913.543ms | 4604 | 2560 | 911004 | 7249.84 | 0.444149 | 4.0711 | 1(Win) | true |
| Jsonifier (two-stage) | 530.28 | 0.131164 | 1023.86ms | 4604 | 40 | 4717.95 | 8280 | 0.0402739 | 4.65135 | 2(Loss) | true |
| simdjson (ondemand) | 184.571 | 0.195736 | 2576.18ms | 4604 | 1280 | 2.77522e+06 | 23788.8 | 0.476153 | 13.3973 | 3(Loss) | true |
| Glaze | 162.484 | 0.070722 | 2970.97ms | 4604 | 40 | 14609 | 27022.5 | 0.182279 | 15.2201 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1850.17 | 0.211689 | 264.888ms | 4918 | 80 | 2303.8 | 2535 | 0.197628 | 1.31922 | 1(Win) | true |
| Glaze | 651.321 | 0.155432 | 679.03ms | 4604 | 80 | 8783.23 | 6741.25 | 0.387883 | 3.78395 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2015.83 | 0.352941 | 252.179ms | 4918 | 30 | 2022.99 | 2326.67 | 0 | 1.21082 | 1(Win) | true |
| Glaze | 708.466 | 0.168316 | 643.42ms | 4604 | 40 | 4352.56 | 6197.5 | 0.0672766 | 3.47518 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1565.17 | 0.744155 | 1152.42ms | 18245 | 160 | 1.095e+06 | 11116.9 | 0.378104 | 1.57652 | 1(Win) | true |
| Jsonifier | 1421.71 | 0.302036 | 1291.1ms | 18245 | 1280 | 1.749e+06 | 12238.6 | 1.01105 | 1.73709 | 2(Loss) | true |
| simdjson (ondemand) | 660.166 | 0.126927 | 2689.13ms | 18245 | 30 | 33574.7 | 26356.7 | 0.415617 | 3.74408 | 3(Loss) | true |
| Glaze | 520.786 | 0.170549 | 3383.11ms | 18245 | 1280 | 4.15602e+06 | 33410.6 | 0.0594288 | 4.74968 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1995.1 | 0.120144 | 1081.06ms | 18245 | 80 | 8783.23 | 8721.25 | 0.0429799 | 1.23673 | 1(Win) | true |
| Jsonifier | 1689.3 | 0.161253 | 1211.68ms | 18245 | 30 | 8275.86 | 10300 | 0.386847 | 1.46105 | 2(Loss) | true |
| simdjson (ondemand) | 721.072 | 0.161724 | 2609.13ms | 18245 | 2560 | 3.8987e+06 | 24130.4 | 0.270911 | 3.42946 | 3(Loss) | true |
| Glaze | 564.934 | 0.24028 | 3215.94ms | 18245 | 640 | 3.50516e+06 | 30799.7 | 0.635151 | 4.37825 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5974.79 | 0.293934 | 426.339ms | 24893 | 30 | 4091.95 | 3973.33 | 0.0839631 | 0.410268 | 1(Win) | true |
| Glaze | 2592 | 0.101753 | 909.501ms | 24579 | 30 | 2540.23 | 9043.33 | 0.110701 | 0.953161 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6166.19 | 0.153247 | 408.158ms | 24893 | 80 | 2784.81 | 3850 | 0.129702 | 0.399588 | 1(Win) | true |
| Glaze | 3000.05 | 0.118568 | 796.703ms | 24579 | 30 | 2574.71 | 7813.33 | 0.12815 | 0.823049 | 2(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 845.832 | 0.321646 | 591.09ms | 5094 | 2560 | 873666 | 5743.48 | 0.101235 | 2.90022 | 1(Win) | true |
| Jsonifier (two-stage) | 696.42 | 0.359945 | 728.119ms | 5094 | 1280 | 806970 | 6975.7 | 0.197841 | 3.52854 | 2(Loss) | true |
| Glaze | 559.458 | 0.41687 | 894.674ms | 5094 | 1280 | 1.67724e+06 | 8683.44 | 0.156793 | 4.40954 | 3(Loss) | true |
| simdjson (ondemand) | 474.416 | 0.152443 | 1057.69ms | 5094 | 30 | 7310.34 | 10240 | 0.292113 | 5.18927 | 4(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 843.955 | 0.119066 | 696.941ms | 5094 | 80 | 3757.91 | 5756.25 | 0.496975 | 2.91842 | 1(Win) | true |
| Glaze | 735.694 | 0.162174 | 785.953ms | 5094 | 4890 | 560787 | 6603.31 | 0.0580516 | 3.34959 | 2(Loss) | true |
| Jsonifier | 631.458 | 0.151806 | 597.31ms | 5094 | 30 | 4091.95 | 7693.33 | 0.566449 | 3.90153 | 3(Loss) | true |
| simdjson (ondemand) | 557.209 | 0.219516 | 1022.68ms | 5094 | 2560 | 937677 | 8718.48 | 0.146296 | 4.42785 | 4(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7883.19 | 0.244837 | 66.5325ms | 5094 | 640 | 1456.96 | 616.25 | 0.0507357 | 0.298786 | 1(Win) | true |
| Glaze | 2643.82 | 0.311834 | 189.923ms | 5094 | 80 | 2626.58 | 1837.5 | 0.13624 | 0.920451 | 2(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10207.3 | 0.502867 | 51.4757ms | 5094 | 320 | 1832.97 | 475.938 | 0.327225 | 0.227716 | 1(Win) | true |
| Glaze | 2955.45 | 0.23934 | 174.291ms | 5094 | 160 | 2476.42 | 1643.75 | 0.30326 | 0.822293 | 2(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1225.05 | 0.165453 | 651.013ms | 8051 | 40 | 4301.28 | 6267.5 | 0.0665247 | 2.00352 | 1(Win) | true |
| Jsonifier (two-stage) | 1107.04 | 0.0738241 | 727.416ms | 8051 | 160 | 4194.58 | 6935.62 | 0.0810373 | 2.21974 | 2(Loss) | true |
| Glaze | 834.98 | 0.366266 | 946.7ms | 8051 | 640 | 725973 | 9195.47 | 0.301667 | 2.95611 | 3(Loss) | true |
| simdjson (ondemand) | 704.727 | 0.214757 | 1106.13ms | 8051 | 2560 | 1.4015e+06 | 10895 | 0.30244 | 3.49733 | 4(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1434.48 | 0.221741 | 645.748ms | 8051 | 40 | 5634.62 | 5352.5 | 0.547902 | 1.71902 | 1(Win) | true |
| Jsonifier (two-stage) | 1281.54 | 0.0993406 | 727.561ms | 8051 | 80 | 2833.86 | 5991.25 | 0.436228 | 1.92198 | 2(Loss) | true |
| Glaze | 1077.59 | 0.438768 | 846.042ms | 8051 | 640 | 625516 | 7125.16 | 0.31899 | 2.28928 | 3(Loss) | true |
| simdjson (ondemand) | 839.703 | 0.559203 | 1062.39ms | 8051 | 320 | 836638 | 9143.75 | 0.598226 | 2.93856 | 4(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9917.14 | 0.379243 | 94.6335ms | 9255 | 80 | 911.392 | 890 | 0.280112 | 0.242507 | 1(Win) | true |
| Glaze | 2982.71 | 0.222714 | 298.766ms | 9255 | 4890 | 212390 | 2959.14 | 0.042276 | 0.82174 | 2(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11993.2 | 0.365039 | 92.7354ms | 9255 | 320 | 2309.46 | 735.938 | 0.0424809 | 0.198156 | 1(Win) | true |
| Glaze | 3584.27 | 0.22119 | 251.12ms | 9255 | 80 | 2373.42 | 2462.5 | 0.10142 | 0.681324 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 5402.28 | 0.661816 | 56.0776ms | 2889 | 80 | 911.392 | 510 | 0.492611 | 0.434441 | 1(Win) | true |
| Jsonifier | 5276.2 | 0.44551 | 57.5996ms | 2889 | 320 | 1731.88 | 522.188 | 0.179211 | 0.442713 | 2(Loss) | true |
| simdjson (ondemand) | 2986.63 | 0.509287 | 97.2293ms | 2889 | 80 | 1765.82 | 922.5 | 0 | 0.802657 | 3(Loss) | true |
| Glaze | 2707.78 | 0.296151 | 107.177ms | 2889 | 160 | 1452.83 | 1017.5 | 0.367197 | 0.889495 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5825.26 | 0.216822 | 52.8634ms | 2889 | 2560 | 2692.24 | 472.969 | 0.248385 | 0.397659 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5762.44 | 0.685692 | 53.4387ms | 2889 | 160 | 1719.73 | 478.125 | 0.390625 | 0.402947 | 1(Tie) | true |
| simdjson (ondemand) | 3145.11 | 0.136291 | 93.4507ms | 2889 | 1280 | 1824.61 | 876.016 | 0.346605 | 0.760982 | 3(Loss) | true |
| Glaze | 2811.39 | 0.232948 | 104.284ms | 2889 | 320 | 1667.71 | 980 | 0.317864 | 0.853752 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 6134.12 | 0.192172 | 63.4671ms | 3808 | 640 | 828.418 | 592.031 | 0.610728 | 0.384384 | 1(Win) | true |
| Jsonifier | 6018.95 | 0.104879 | 65.5424ms | 3808 | 1280 | 512.553 | 603.359 | 0.399794 | 0.390282 | 2(Loss) | true |
| simdjson (ondemand) | 3758.44 | 0.200243 | 101.349ms | 3808 | 640 | 2395.93 | 966.25 | 0.322373 | 0.640238 | 3(Loss) | true |
| Glaze | 3003.64 | 0.132939 | 125.577ms | 3808 | 320 | 826.705 | 1209.06 | 0.285122 | 0.804253 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6590.64 | 0.560544 | 60.0441ms | 3808 | 4890 | 46651.6 | 551.022 | 0.471489 | 0.353325 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6564.57 | 0.633805 | 60.1657ms | 3808 | 4890 | 60117.5 | 553.211 | 0.398357 | 0.357226 | 1(Tie) | true |
| simdjson (ondemand) | 3982.55 | 0.281341 | 96.5605ms | 3808 | 160 | 1053.07 | 911.875 | 0.0685871 | 0.599769 | 3(Loss) | true |
| Glaze | 1828.37 | 0.23258 | 130.999ms | 3808 | 80 | 1707.28 | 1986.25 | 0.563204 | 1.33619 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1400.95 | 0.402113 | 206.285ms | 2889 | 2560 | 160098 | 1966.64 | 0.294832 | 1.73804 | 1(Win) | true |
| Glaze | 1112.07 | 0.252936 | 261.567ms | 2889 | 160 | 6283.02 | 2477.5 | 0.10101 | 2.19406 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1080.66 | 0.710942 | 273.667ms | 2889 | 640 | 210266 | 2549.53 | 0.615178 | 2.25998 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1079.27 | 0.140728 | 264.981ms | 2889 | 320 | 4130 | 2552.81 | 0.0367377 | 2.26698 | 3(Tie) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1960.97 | 0.280271 | 173.644ms | 2889 | 80 | 1240.51 | 1405 | 0 | 1.24183 | 1(Win) | true |
| Glaze | 1431.25 | 0.360195 | 224.604ms | 2889 | 40 | 1923.08 | 1925 | 0.260417 | 1.70048 | 2(Loss) | true |
| Jsonifier (two-stage) | 1392.05 | 0.498876 | 218.402ms | 2889 | 1280 | 124791 | 1979.22 | 0.0473896 | 1.75219 | 3(Loss) | true |
| simdjson (ondemand) | 1331 | 0.263481 | 237.248ms | 2889 | 80 | 2379.75 | 2070 | 0.240964 | 1.83042 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6780.77 | 0.657331 | 45.7267ms | 2963 | 4890 | 36692.9 | 416.728 | 0.296848 | 0.339062 | 1(Win) | true |
| Glaze | 3743.47 | 0.264075 | 80.2488ms | 2963 | 640 | 2543.01 | 754.844 | 0.43659 | 0.6333 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8974.96 | 0.162034 | 35.52ms | 2963 | 4890 | 1272.68 | 314.847 | 0.627868 | 0.249675 | 1(Win) | true |
| Glaze | 4309.99 | 0.213229 | 69.361ms | 2963 | 1280 | 2501.56 | 655.625 | 0.166548 | 0.548115 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) STATISTICAL TIE | 1449.44 | 0.246441 | 255.127ms | 3808 | 4890 | 186437 | 2505.52 | 0.327457 | 1.68658 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1441.82 | 0.180143 | 257.434ms | 3808 | 160 | 3294.03 | 2518.75 | 0.0991572 | 1.69084 | 1(Tie) | true |
| Jsonifier (two-stage) | 1365.98 | 0.347617 | 269.314ms | 3808 | 1280 | 109324 | 2658.59 | 0.454599 | 1.79062 | 3(Loss) | true |
| Glaze | 1271.18 | 0.570798 | 286.729ms | 3808 | 320 | 85093.7 | 2856.88 | 0.0655881 | 1.92482 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) STATISTICAL TIE | 1806.76 | 0.238997 | 221.106ms | 3808 | 40 | 923.077 | 2010 | 0.330579 | 1.35597 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1795.6 | 0.330614 | 225.781ms | 3808 | 40 | 1788.46 | 2022.5 | 0.0411862 | 1.36094 | 1(Tie) | true |
| Jsonifier (two-stage) | 1737.08 | 0.132747 | 225.688ms | 3808 | 160 | 1232.31 | 2090.62 | 0.149254 | 1.40518 | 3(Loss) | true |
| Glaze | 1549.27 | 0.149428 | 261.695ms | 3808 | 640 | 7852.01 | 2344.06 | 0.385126 | 1.5776 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6654.44 | 0.673517 | 66.3442ms | 4300 | 80 | 1378.16 | 616.25 | 0.612245 | 0.354238 | 1(Win) | true |
| Glaze | 3381.95 | 0.327429 | 124.517ms | 4300 | 4890 | 77081 | 1212.56 | 0.117528 | 0.71446 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7071.3 | 0.193148 | 61.7242ms | 4300 | 1280 | 1605.94 | 579.922 | 0.256618 | 0.330069 | 1(Win) | true |
| Glaze | 4266.8 | 0.200674 | 100.451ms | 4300 | 640 | 2380.65 | 961.094 | 0.342577 | 0.56071 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 21583.3 | 0.706825 | 2105.34ms | 466906 | 160 | 3.40226e+06 | 20630.6 | 0.220664 | 0.114506 | 1(Win) | true |
| simdjson (ondemand) | 19141.9 | 0.750591 | 2373.03ms | 466906 | 640 | 1.95108e+07 | 23261.9 | 0.676242 | 0.129134 | 2(Loss) | true |
| Glaze | 1685.76 | 0.415268 | 7059.79ms | 466906 | 30 | 3.60949e+07 | 264140 | 0.11244 | 1.46851 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 21902.4 | 0.180787 | 2085.33ms | 466906 | 2560 | 3.45822e+06 | 20330 | 0.145663 | 0.112862 | 1(Win) | true |
| simdjson (ondemand) | 17636.1 | 0.236622 | 2544.78ms | 466906 | 1280 | 4.56853e+06 | 25248 | 0.151541 | 0.140207 | 2(Loss) | true |
| Glaze | 1657.32 | 0.19087 | 7177.65ms | 466906 | 160 | 4.20767e+07 | 268672 | 0.0739201 | 1.49369 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 2918.26 | 0.233946 | 6005.92ms | 699405 | 160 | 4.57468e+07 | 228562 | 0.0246043 | 0.84826 | 1(Win) | true |
| Jsonifier | 2242.42 | 0.683716 | 7335.38ms | 699405 | 80 | 3.30876e+08 | 297449 | 0.163741 | 1.1037 | 2(Loss) | true |
| simdjson (ondemand) | 1290.26 | 0.448234 | 7043.64ms | 767297 | 80 | 5.16979e+08 | 567135 | 1.15128 | 1.91822 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4282.71 | 0.380115 | 8242.61ms | 699405 | 80 | 2.80377e+07 | 155744 | 0.187356 | 0.57801 | 1(Win) | true |
| Glaze | 2883.42 | 0.341295 | 6109.33ms | 699405 | 160 | 9.97287e+07 | 231324 | 0.0691193 | 0.858518 | 2(Loss) | true |
| simdjson (ondemand) | 1344.12 | 0.237266 | 7228.89ms | 767297 | 160 | 2.6696e+08 | 544411 | 0.0505388 | 1.8414 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2857.81 | 0.16076 | 5534.93ms | 631514 | 640 | 7.34574e+07 | 210741 | 0.196047 | 0.866162 | 1(Win) | true |
| Glaze | 2402.62 | 0.339294 | 6735.51ms | 631514 | 40 | 2.8934e+07 | 250668 | 0.465573 | 1.03035 | 2(Loss) | true |
