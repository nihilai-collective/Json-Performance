# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1020-azure using the GCC 16.2.0 compiler).  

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

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2630.26 | 0.242193 | 36.4806ms | 905 | 30 | 18.9471 | 328.133 | 0.193384 | 0.86081 | 1(Win) | true |
| Glaze | 2194.06 | 0.0641312 | 43.8863ms | 905 | 320 | 20.3652 | 393.369 | 0.345172 | 1.05103 | 2(Loss) | true |
| simdjson (reflection) | 1200.26 | 0.0873015 | 76.7192ms | 905 | 40 | 15.7635 | 719.075 | 0.0405449 | 1.98431 | 3(Loss) | true |
| simdjson (ondemand) | 477.996 | 0.0396235 | 193.116ms | 905 | 80 | 40.9492 | 1805.61 | 0.115478 | 5.10579 | 4(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2387.48 | 0.242302 | 41.3811ms | 905 | 30 | 23.0172 | 361.5 | 0.268121 | 0.960331 | 1(Win) | true |
| Glaze | 2361.72 | 0.10998 | 40.9876ms | 905 | 160 | 25.8459 | 365.444 | 0.0770205 | 0.9727 | 2(Loss) | true |
| simdjson (reflection) | 1284.98 | 0.122259 | 73.0603ms | 905 | 30 | 20.2299 | 671.667 | 0.149105 | 1.85098 | 3(Loss) | true |
| simdjson (ondemand) | 477.371 | 0.0563811 | 184.765ms | 905 | 40 | 41.5635 | 1807.97 | 0.0216586 | 5.10793 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2420.76 | 0.0893522 | 38.2345ms | 905 | 320 | 32.4755 | 356.531 | 0.0368266 | 0.945711 | 1(Win) | true |
| simdjson (reflection) | 260.216 | 0.0741749 | 342.935ms | 905 | 80 | 484.209 | 3316.76 | 0.252766 | 9.44239 | 2(Loss) | true |
| Glaze | 199.348 | 0.403171 | 438.709ms | 905 | 320 | 97499.1 | 4329.48 | 0.439295 | 12.3437 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3824.26 | 0.124424 | 30.2338ms | 905 | 320 | 25.2324 | 225.684 | 0.480928 | 0.571095 | 1(Win) | true |
| simdjson (reflection) | 2355.13 | 0.13121 | 44.3412ms | 905 | 320 | 73.9863 | 366.466 | 0.057101 | 0.971053 | 2(Loss) | true |
| Glaze | 1065.74 | 0.0960042 | 90.8124ms | 905 | 160 | 96.7156 | 809.837 | 0.0138936 | 2.24477 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1253.75 | 0.517469 | 148.978ms | 1811 | 40 | 2032.56 | 1377.55 | 0.0350988 | 1.93846 | 1(Win) | true |
| Glaze | 1078.31 | 0.0638743 | 173.583ms | 1811 | 40 | 41.866 | 1601.67 | 0.130422 | 2.25929 | 2(Loss) | true |
| simdjson (ondemand) | 382.828 | 0.106127 | 464.197ms | 1811 | 160 | 3667.79 | 4511.44 | 0.0443514 | 6.42853 | 3(Loss) | true |
| simdjson (reflection) | 358.593 | 0.280136 | 494.704ms | 1811 | 30 | 5461.26 | 4816.33 | 0.579853 | 6.86858 | 4(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1311.67 | 0.0721506 | 134.386ms | 1811 | 40 | 36.1019 | 1316.72 | 0.0183502 | 1.84872 | 1(Win) | true |
| Glaze | 1115.66 | 0.0663924 | 169.678ms | 1811 | 40 | 42.2538 | 1548.05 | 0.154195 | 2.18355 | 2(Loss) | true |
| simdjson (ondemand) | 392.644 | 0.221291 | 456.432ms | 1811 | 40 | 3789.87 | 4398.65 | 0.888782 | 6.26807 | 3(Loss) | true |
| simdjson (reflection) | 364.545 | 0.275168 | 483.827ms | 1811 | 40 | 6798.16 | 4737.7 | 0.220436 | 6.75334 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 372.901 | 0.0731085 | 517.611ms | 1997 | 160 | 2230.61 | 5107.22 | 0.00501766 | 6.60354 | 1(Win) | true |
| simdjson (reflection) | 327.037 | 0.0514415 | 604.595ms | 1997 | 30 | 269.223 | 5823.47 | 0.00629597 | 7.53822 | 2(Loss) | true |
| Glaze | 290.279 | 0.0458866 | 613.995ms | 1798 | 40 | 293.887 | 5907.1 | 0.00225722 | 8.49255 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 929.279 | 0.318092 | 213.231ms | 1997 | 2560 | 108795 | 2049.42 | 0.380722 | 2.62891 | 1(Win) | true |
| simdjson (reflection) | 747.62 | 0.0476378 | 269.706ms | 1997 | 30 | 44.1793 | 2547.4 | 0.0758368 | 3.2765 | 2(Loss) | true |
| Glaze | 582.555 | 0.0908846 | 326.823ms | 1798 | 40 | 286.251 | 2943.43 | 0.0779178 | 4.21153 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1726.18 | 0.127242 | 74.227ms | 1313 | 30 | 25.5586 | 725.4 | 0.00459495 | 1.38274 | 1(Win) | true |
| simdjson (reflection) | 1033.89 | 0.0868894 | 157.47ms | 1313 | 30 | 33.223 | 1211.13 | 0.255305 | 2.34699 | 2(Loss) | true |
| Glaze | 945.523 | 0.0374595 | 136.603ms | 1313 | 160 | 39.3757 | 1324.32 | 0.0419851 | 2.56577 | 3(Loss) | true |
| simdjson (ondemand) | 351.534 | 0.0747443 | 367.563ms | 1313 | 30 | 212.654 | 3562.03 | 0.0738732 | 6.99327 | 4(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1989.79 | 0.0673354 | 68.3453ms | 1313 | 80 | 14.3646 | 629.3 | 0.139237 | 1.19002 | 1(Win) | true |
| simdjson (reflection) | 1082.15 | 0.0403609 | 116.647ms | 1313 | 160 | 34.8978 | 1157.12 | 0.0318781 | 2.23554 | 2(Loss) | true |
| Glaze | 1019.19 | 0.120218 | 131.056ms | 1313 | 80 | 174.522 | 1228.6 | 0.0427498 | 2.37737 | 3(Loss) | true |
| simdjson (ondemand) | 340.148 | 0.0361397 | 363.418ms | 1313 | 30 | 53.0989 | 3681.27 | 0.0434444 | 7.22564 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1677 | 0.089089 | 78.7019ms | 1313 | 320 | 141.599 | 746.675 | 0.00920664 | 1.42349 | 1(Win) | true |
| simdjson (reflection) | 375.542 | 0.168478 | 343.148ms | 1313 | 2560 | 80786.8 | 3334.31 | 0.34279 | 6.54128 | 2(Loss) | true |
| Glaze | 316.463 | 0.0832257 | 419.439ms | 1313 | 40 | 433.769 | 3956.78 | 0.163066 | 7.77409 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3091.36 | 0.0979979 | 51.2442ms | 1313 | 160 | 25.2107 | 405.056 | 0.0786309 | 0.7493 | 1(Win) | true |
| simdjson (reflection) | 2425.4 | 0.157845 | 60.0406ms | 1313 | 40 | 26.5635 | 516.275 | 0.0951429 | 0.967251 | 2(Loss) | true |
| Glaze | 1307.84 | 0.0957634 | 103.471ms | 1313 | 30 | 25.2195 | 957.433 | 0.177874 | 1.8363 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1364.36 | 0.133344 | 305.567ms | 4215 | 40 | 617.372 | 2946.25 | 0.0594328 | 1.79821 | 1(Win) | true |
| Glaze | 990.534 | 0.340328 | 397.592ms | 4215 | 40 | 7629.77 | 4058.15 | 0.048849 | 2.48247 | 2(Loss) | true |
| simdjson (reflection) | 983.254 | 0.0612825 | 403.483ms | 4215 | 30 | 188.303 | 4088.2 | 0.378118 | 2.50108 | 3(Loss) | true |
| simdjson (ondemand) | 752.077 | 0.1112 | 546.005ms | 4215 | 40 | 1413 | 5344.85 | 0.0420789 | 3.27633 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1821.32 | 0.107955 | 261.613ms | 4215 | 40 | 227.074 | 2207.05 | 0.000755162 | 1.34256 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1291.92 | 0.107457 | 357.426ms | 4215 | 30 | 335.357 | 3111.43 | 0.436257 | 1.89966 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1291.69 | 0.0812355 | 359.879ms | 4215 | 40 | 255.641 | 3112 | 0.288965 | 1.90015 | 2(Tie) | true |
| simdjson (ondemand) | 804.951 | 0.14132 | 557.448ms | 4215 | 30 | 1494.12 | 4993.77 | 0.45058 | 3.0581 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1736.66 | 0.119887 | 236.664ms | 4215 | 80 | 616.031 | 2314.64 | 0.0253755 | 1.40923 | 1(Win) | true |
| simdjson (reflection) | 1569.96 | 0.0647318 | 273.022ms | 4215 | 320 | 879.033 | 2560.41 | 0.127259 | 1.56121 | 2(Loss) | true |
| Glaze | 951.338 | 0.0583328 | 415.964ms | 4215 | 40 | 243.003 | 4225.35 | 0.491117 | 2.58639 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5571.88 | 0.140776 | 81.6691ms | 4215 | 30 | 30.9437 | 721.433 | 0.00462065 | 0.427861 | 1(Win) | true |
| simdjson (reflection) | 4038.87 | 0.0607119 | 109.011ms | 4215 | 80 | 29.2087 | 995.263 | 0.0263819 | 0.595703 | 2(Loss) | true |
| Glaze | 2817.24 | 0.0665382 | 161.855ms | 4215 | 30 | 27.0402 | 1426.83 | 0.28188 | 0.862317 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1733.48 | 0.152129 | 73.9545ms | 1213 | 30 | 30.9195 | 667.333 | 0.0949953 | 1.37175 | 1(Win) | true |
| simdjson (reflection) | 994.675 | 0.0705428 | 118.231ms | 1213 | 40 | 26.9231 | 1163 | 0.268694 | 2.43108 | 2(Loss) | true |
| Glaze | 950.481 | 0.077436 | 127.226ms | 1213 | 80 | 71.0576 | 1217.08 | 0.0205368 | 2.54044 | 3(Loss) | true |
| simdjson (ondemand) | 306.748 | 0.0587062 | 385.137ms | 1213 | 160 | 784.233 | 3771.19 | 0.374304 | 8.01425 | 4(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1816.97 | 0.162975 | 66.4208ms | 1213 | 30 | 32.2989 | 636.667 | 0.0366627 | 1.30525 | 1(Win) | true |
| simdjson (reflection) | 1164.39 | 0.0684647 | 102.44ms | 1213 | 80 | 37.0125 | 993.487 | 0.0969749 | 2.07125 | 2(Loss) | true |
| Glaze | 994.718 | 0.180264 | 123.206ms | 1213 | 40 | 175.792 | 1162.95 | 0.159332 | 2.41719 | 3(Loss) | true |
| simdjson (ondemand) | 332.607 | 0.0255306 | 358.703ms | 1213 | 40 | 31.5385 | 3478 | 0.183391 | 7.38992 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1659.05 | 0.0878943 | 72.1211ms | 1213 | 320 | 120.191 | 697.269 | 0.0250916 | 1.43308 | 1(Win) | true |
| simdjson (reflection) | 345.12 | 0.222339 | 341.81ms | 1213 | 4890 | 271595 | 3351.9 | 0.246836 | 7.11855 | 2(Loss) | true |
| Glaze | 286.51 | 0.0593694 | 411.575ms | 1213 | 40 | 229.84 | 4037.57 | 0.417437 | 8.58388 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3322.25 | 0.230165 | 42.5581ms | 1213 | 30 | 19.269 | 348.2 | 0.200631 | 0.690025 | 1(Win) | true |
| simdjson (reflection) | 2443.55 | 0.0743615 | 58.6539ms | 1213 | 160 | 19.8288 | 473.413 | 0.095145 | 0.956533 | 2(Loss) | true |
| Glaze | 1341.73 | 0.0862342 | 97.5712ms | 1213 | 80 | 44.2222 | 862.175 | 0.101385 | 1.7857 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1605.75 | 0.0974741 | 5602.42ms | 94653 | 1280 | 3.84328e+06 | 56215.6 | 0.119503 | 1.54108 | 1(Win) | true |
| Glaze | 1533.26 | 0.314538 | 6068.41ms | 94653 | 40 | 1.37164e+06 | 58873.2 | 0.449576 | 1.61402 | 2(Loss) | true |
| Jsonifier (two-stage) | 1410.19 | 0.182637 | 6599.45ms | 94653 | 160 | 2.18681e+06 | 64011.4 | 0.0570569 | 1.7549 | 3(Loss) | true |
| simdjson (reflection) | 1370.02 | 0.10582 | 6699.77ms | 94653 | 1280 | 6.22251e+06 | 65888.4 | 0.361913 | 1.80639 | 4(Loss) | true |
| simdjson (ondemand) | 1300.78 | 0.0877306 | 6990.38ms | 94653 | 2560 | 9.48867e+06 | 69395.5 | 0.0547621 | 1.90256 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2191.91 | 0.146281 | 5398.55ms | 94653 | 1280 | 4.64528e+06 | 41182.5 | 0.281191 | 1.12877 | 1(Win) | true |
| Glaze | 1942.45 | 0.0494018 | 5824.01ms | 94653 | 4890 | 2.57729e+06 | 46471.2 | 0.440258 | 1.27383 | 2(Loss) | true |
| Jsonifier (two-stage) | 1843.47 | 0.209055 | 6146.63ms | 94653 | 320 | 3.35326e+06 | 48966.3 | 0.0255404 | 1.34224 | 3(Loss) | true |
| simdjson (ondemand) | 1675.15 | 0.0816054 | 6623.14ms | 94653 | 2560 | 4.95037e+06 | 53886.5 | 0.0220402 | 1.4772 | 4(Loss) | true |
| simdjson (reflection) | 1634.94 | 0.399066 | 6682.78ms | 94653 | 160 | 7.76741e+06 | 55212 | 0.077999 | 1.51352 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20429.3 | 0.17161 | 444.266ms | 94653 | 4890 | 281162 | 4418.56 | 0.0944124 | 0.120372 | 1(Win) | true |
| simdjson (reflection) | 14095.4 | 0.0297468 | 686.826ms | 94653 | 80 | 290.323 | 6404.07 | 0.426804 | 0.174876 | 2(Loss) | true |
| Glaze | 5785.98 | 0.113389 | 1574.02ms | 94653 | 4890 | 1.53027e+06 | 15601.2 | 0.377358 | 0.427096 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20256.1 | 0.208699 | 446.958ms | 94653 | 4890 | 422971 | 4456.35 | 0.0809253 | 0.121445 | 1(Win) | true |
| simdjson (reflection) | 13812.5 | 0.118285 | 687.574ms | 94653 | 4890 | 292212 | 6535.27 | 0.234606 | 0.178478 | 2(Loss) | true |
| Glaze | 6425.94 | 0.218911 | 1412.66ms | 94653 | 1280 | 1.21044e+06 | 14047.5 | 0.370288 | 0.384484 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) | 1760.25 | 0.0779079 | 6803.32ms | 124597 | 2560 | 7.08062e+06 | 67504.7 | 0.144063 | 1.40595 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1739.17 | 0.412514 | 7412.69ms | 124597 | 30 | 2.38302e+06 | 68322.6 | 0.651489 | 1.42301 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1724.86 | 0.340952 | 6723.48ms | 124597 | 80 | 4.41353e+06 | 68889.8 | 0.0891935 | 1.43481 | 2(Tie) | true |
| Jsonifier (two-stage) | 1671.57 | 0.115216 | 7218.15ms | 124597 | 1280 | 8.58622e+06 | 71085.7 | 0.00729477 | 1.48053 | 4(Loss) | true |
| Glaze | 1566.62 | 0.102627 | 7522.49ms | 124597 | 1280 | 7.7558e+06 | 75848.2 | 0.150191 | 1.57975 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2353.38 | 0.170068 | 6377.57ms | 124597 | 640 | 4.71909e+06 | 50491.2 | 0.406162 | 1.05145 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2209.48 | 0.382755 | 6699.37ms | 124597 | 80 | 3.38975e+06 | 53779.7 | 0.044344 | 1.11995 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2189.78 | 0.280708 | 6474.98ms | 124597 | 160 | 3.71232e+06 | 54263.5 | 0.371015 | 1.13003 | 2(Tie) | true |
| simdjson (ondemand) | 2163.74 | 0.10309 | 6695.83ms | 124597 | 1280 | 4.10252e+06 | 54916.4 | 0.413415 | 1.14365 | 4(Loss) | true |
| Glaze | 2040.72 | 0.107179 | 7031.07ms | 124597 | 1280 | 4.98514e+06 | 58226.9 | 0.0610365 | 1.21262 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27750.4 | 0.0849739 | 477.966ms | 136037 | 30 | 473.444 | 4675.07 | 0.20004 | 0.0887001 | 1(Win) | true |
| Glaze | 5921.13 | 0.46603 | 2208.29ms | 136076 | 80 | 834588 | 21916.8 | 0.00975375 | 0.41762 | 2(Loss) | true |
| simdjson (reflection) | 616.127 | 0.261718 | 5461.33ms | 136037 | 30 | 9.11092e+06 | 210565 | 0.0613804 | 4.01739 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27790.5 | 0.0672001 | 492.554ms | 136037 | 40 | 393.661 | 4668.32 | 0.0276764 | 0.088543 | 1(Win) | true |
| Glaze | 6541.16 | 0.239802 | 2008.75ms | 136076 | 1280 | 2.89713e+06 | 19839.3 | 0.750325 | 0.377992 | 2(Loss) | true |
| simdjson (reflection) | 617.351 | 0.164638 | 5561.14ms | 136037 | 80 | 9.57632e+06 | 210148 | 0.304041 | 4.00959 | 3(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 824.047 | 0.126496 | 8092.44ms | 2251027 | 30 | 3.25787e+08 | 2.60513e+06 | 0.583292 | 3.00432 | 1(Win) | true |
| Jsonifier (two-stage) | 747.747 | 0.142905 | 8754.6ms | 2251027 | 30 | 5.0497e+08 | 2.87095e+06 | 0.815129 | 3.31093 | 2(Loss) | true |
| Glaze | 734.029 | 0.157858 | 9048.19ms | 2251027 | 30 | 6.39429e+08 | 2.92461e+06 | 0.507671 | 3.37285 | 3(Loss) | true |
| simdjson (reflection) | 703.341 | 0.162461 | 9595.88ms | 2251027 | 30 | 7.37651e+08 | 3.05221e+06 | 0.711571 | 3.51998 | 4(Loss) | true |
| simdjson (ondemand) | 688.72 | 0.207388 | 9679.24ms | 2251027 | 40 | 1.67149e+09 | 3.11701e+06 | 0.526603 | 3.5947 | 5(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 981.657 | 0.138356 | 7973.55ms | 2251027 | 160 | 1.46474e+09 | 2.18686e+06 | 0.0871926 | 2.52197 | 1(Win) | true |
| Glaze STATISTICAL TIE | 867.167 | 0.114837 | 9056.95ms | 2251027 | 30 | 2.42462e+08 | 2.47559e+06 | 0.357724 | 2.85475 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 847.91 | 1.66082 | 8740.68ms | 2251027 | 40 | 7.0724e+10 | 2.53181e+06 | 0.763454 | 2.9198 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 809.977 | 0.119691 | 9431.31ms | 2251027 | 40 | 4.02532e+08 | 2.65038e+06 | 0.122307 | 3.05655 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 807.045 | 0.167295 | 9505.58ms | 2251027 | 160 | 3.16848e+09 | 2.66001e+06 | 1.51411 | 3.06766 | 4(Tie) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1419.33 | 0.0779295 | 9020.33ms | 2090326 | 30 | 3.59406e+07 | 1.40453e+06 | 0.122442 | 1.7443 | 1(Win) | true |
| Glaze | 1302.4 | 0.068127 | 9740.92ms | 2090234 | 80 | 8.69827e+07 | 1.53057e+06 | 0.410981 | 1.90079 | 2(Loss) | true |
| simdjson (reflection) | 1189.11 | 0.110347 | 5316.18ms | 2090326 | 40 | 1.36888e+08 | 1.67646e+06 | 0.280094 | 2.08201 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1395.23 | 0.142301 | 8996.39ms | 2090326 | 80 | 3.30707e+08 | 1.42879e+06 | 0.335899 | 1.77442 | 1(Win) | true |
| Glaze | 1352.43 | 0.107078 | 9633.89ms | 2090234 | 30 | 7.47287e+07 | 1.47395e+06 | 0.434738 | 1.83057 | 2(Loss) | true |
| simdjson (reflection) | 1184.08 | 0.153524 | 5310.93ms | 2090326 | 40 | 2.67225e+08 | 1.68357e+06 | 0.0574406 | 2.09083 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1685.39 | 0.200641 | 9634.7ms | 5373214 | 40 | 1.48857e+09 | 3.04043e+06 | 0.0203722 | 1.46895 | 1(Win) | true |
| Jsonifier DID NOT CONVERGE | 1635.47 | 0.218245 | 9686.43ms | 5373214 | 30 | 1.40279e+09 | 3.13323e+06 | 3.11652 | 1.51372 | -(Loss) | false |
| simdjson (ondemand) | 1532.47 | 0.219712 | 5166.03ms | 5373214 | 40 | 2.15899e+09 | 3.3438e+06 | 0.667501 | 1.6155 | 3(Loss) | true |
| Glaze | 1506.18 | 0.321164 | 5207.4ms | 5373214 | 40 | 4.77564e+09 | 3.40219e+06 | 1.93607 | 1.64373 | 4(Loss) | true |
| simdjson (reflection) | 1493.58 | 0.121472 | 5201.28ms | 5373214 | 40 | 6.9474e+08 | 3.43088e+06 | 0.0649299 | 1.65759 | 5(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1929.28 | 0.112119 | 9453.57ms | 5373214 | 160 | 1.41891e+09 | 2.65607e+06 | 0.010054 | 1.28324 | 1(Win) | true |
| Jsonifier (two-stage) | 1869.56 | 0.189739 | 9622.88ms | 5373214 | 40 | 1.08184e+09 | 2.74091e+06 | 0.11668 | 1.32423 | 2(Loss) | true |
| simdjson (ondemand) | 1802.78 | 0.104973 | 10364.6ms | 5373214 | 30 | 2.6709e+08 | 2.84245e+06 | 0.352215 | 1.37329 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1711.74 | 0.569707 | 5072.45ms | 5373214 | 80 | 2.32694e+10 | 2.99361e+06 | 0.659476 | 1.44634 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1681.7 | 0.723541 | 5173.03ms | 5373214 | 40 | 1.94429e+10 | 3.0471e+06 | 0.174172 | 1.47218 | 4(Tie) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4303.21 | 0.0813059 | 9502.81ms | 6661989 | 40 | 5.76405e+07 | 1.47643e+06 | 0.22861 | 0.575315 | 1(Win) | true |
| Glaze | 2933.4 | 0.248564 | 6797.43ms | 6661897 | 80 | 2.31857e+09 | 2.16585e+06 | 0.536185 | 0.843923 | 2(Loss) | true |
| simdjson (reflection) | 399.312 | 2.52885 | 10689.7ms | 6661989 | 40 | 6.47576e+12 | 1.59108e+07 | 1.71654 | 6.19991 | 3(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4293.47 | 0.0837182 | 9392.11ms | 6661989 | 320 | 4.91114e+08 | 1.47978e+06 | 0.101596 | 0.576619 | 1(Win) | true |
| Glaze | 3236 | 0.131174 | 6311.25ms | 6661897 | 160 | 1.0612e+09 | 1.96331e+06 | 0.161648 | 0.765059 | 2(Loss) | true |
| simdjson (reflection) | 422.459 | 0.95198 | 10678.6ms | 6661989 | 30 | 6.14915e+11 | 1.5039e+07 | 0.0784381 | 5.86024 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2324.73 | 0.14031 | 5252.54ms | 500299 | 1280 | 1.06145e+08 | 205238 | 0.100599 | 1.06478 | 1(Win) | true |
| Jsonifier (two-stage) | 1998.42 | 0.0756816 | 6214.48ms | 500299 | 640 | 2.08953e+07 | 238750 | 0.014432 | 1.23866 | 2(Loss) | true |
| Glaze | 1565.44 | 0.168405 | 7892.06ms | 500299 | 80 | 2.10762e+07 | 304786 | 0.137997 | 1.58131 | 3(Loss) | true |
| simdjson (ondemand) | 1543.73 | 0.101105 | 8009.72ms | 500299 | 320 | 3.12476e+07 | 309071 | 0.0581798 | 1.60353 | 4(Loss) | true |
| simdjson (reflection) | 1518.41 | 0.115459 | 8097.34ms | 500299 | 160 | 2.10599e+07 | 314226 | 0.104064 | 1.63029 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2858.98 | 0.0626625 | 5307.95ms | 500299 | 1280 | 1.39979e+07 | 166886 | 0.349835 | 0.865782 | 1(Win) | true |
| Jsonifier (two-stage) | 2371.06 | 0.133121 | 5974.02ms | 500299 | 320 | 2.29626e+07 | 201228 | 0.15689 | 1.04399 | 2(Loss) | true |
| simdjson (ondemand) | 1853.63 | 0.201546 | 7514.48ms | 500299 | 40 | 1.07652e+07 | 257399 | 0.326306 | 1.33546 | 3(Loss) | true |
| Glaze | 1816.06 | 0.0903172 | 7725.48ms | 500299 | 320 | 1.80174e+07 | 262724 | 1.06732 | 1.3631 | 4(Loss) | true |
| simdjson (reflection) | 1800.57 | 0.23666 | 7675ms | 500299 | 30 | 1.17981e+07 | 264985 | 0.195252 | 1.37482 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9196.3 | 0.0851423 | 5229.86ms | 500299 | 4890 | 9.54185e+06 | 51882 | 0.0425092 | 0.269064 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 9157.81 | 0.363826 | 5297.08ms | 500299 | 160 | 5.74888e+06 | 52100 | 0.176093 | 0.270187 | 1(Tie) | true |
| Glaze | 3505.18 | 0.0794461 | 7071.73ms | 500299 | 1280 | 1.4969e+07 | 136119 | 0.0941703 | 0.706105 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 9238.77 | 0.283749 | 5193.18ms | 500299 | 320 | 6.87147e+06 | 51643.5 | 0.0152767 | 0.267787 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 9203.85 | 0.13161 | 5227.31ms | 500299 | 1280 | 5.95811e+06 | 51839.4 | 0.177679 | 0.268827 | 1(Tie) | true |
| Glaze | 3805.04 | 0.090121 | 6564.64ms | 500299 | 2560 | 3.26913e+07 | 125392 | 0.439811 | 0.650504 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3914.67 | 0.170606 | 7161.52ms | 1151920 | 160 | 3.66743e+07 | 280626 | 0.159078 | 0.632347 | 1(Win) | true |
| Jsonifier | 3592.1 | 0.0929559 | 7821.45ms | 1151920 | 640 | 5.1723e+07 | 305826 | 0.460198 | 0.689146 | 2(Loss) | true |
| simdjson (reflection) | 3152.9 | 0.26707 | 9090.58ms | 1151920 | 30 | 2.59774e+07 | 348427 | 0.15219 | 0.785139 | 3(Loss) | true |
| simdjson (ondemand) | 3107.43 | 0.0911879 | 8945.99ms | 1151920 | 320 | 3.32557e+07 | 353525 | 0.0241165 | 0.79664 | 4(Loss) | true |
| Glaze | 2483.3 | 0.126451 | 5594.25ms | 1151920 | 640 | 2.00268e+08 | 442378 | 0.0558796 | 0.996894 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 4564.13 | 0.0487765 | 7031.38ms | 1151920 | 1280 | 1.76425e+07 | 240694 | 0.988671 | 0.542364 | 1(Win) | true |
| Jsonifier | 3996.13 | 0.135346 | 7834.04ms | 1151920 | 320 | 4.43004e+07 | 274905 | 0.0736226 | 0.619476 | 2(Loss) | true |
| simdjson (ondemand) | 3657.55 | 0.130702 | 8488.67ms | 1151920 | 80 | 1.23287e+07 | 300353 | 0.188248 | 0.676824 | 3(Loss) | true |
| simdjson (reflection) | 3601.96 | 0.0872429 | 8663.11ms | 1151920 | 640 | 4.53113e+07 | 304988 | 0.255577 | 0.687256 | 4(Loss) | true |
| Glaze | 2796.59 | 0.169556 | 5546.6ms | 1151920 | 160 | 7.09801e+07 | 392821 | 0.318421 | 0.885206 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 24205.3 | 0.297981 | 5578.04ms | 1439562 | 160 | 4.57023e+06 | 56717.8 | 0.348089 | 0.102225 | 1(Win) | true |
| Glaze | 5074.7 | 0.276755 | 6965.5ms | 1439584 | 80 | 4.48472e+07 | 270537 | 0.328549 | 0.487812 | 2(Loss) | true |
| simdjson (reflection) | 576.252 | 0.161462 | 7462.6ms | 1439562 | 40 | 5.91882e+08 | 2.38242e+06 | 1.22191 | 4.29627 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25578.9 | 0.682237 | 5627.22ms | 1439562 | 40 | 5.36322e+06 | 53672 | 0.0903832 | 0.0967272 | 1(Win) | true |
| Glaze | 5192.28 | 0.107702 | 6788.12ms | 1439584 | 640 | 5.19023e+07 | 264411 | 0.558514 | 0.476742 | 2(Loss) | true |
| simdjson (reflection) | 580.351 | 0.19073 | 7353.27ms | 1439562 | 40 | 8.14284e+08 | 2.36559e+06 | 0.225101 | 4.26593 | 3(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2279.02 | 0.40234 | 2318.17ms | 56369 | 160 | 1.44108e+06 | 23588 | 0.0552147 | 1.085 | 1(Win) | true |
| Jsonifier (two-stage) | 1860.79 | 0.412324 | 2830.23ms | 56369 | 80 | 1.13515e+06 | 28889.7 | 0.324707 | 1.32909 | 2(Loss) | true |
| simdjson (reflection) | 1688.23 | 0.386139 | 3212.01ms | 56369 | 160 | 2.41893e+06 | 31842.5 | 0.279463 | 1.46526 | 3(Loss) | true |
| Glaze | 1620.7 | 0.0763318 | 3419.98ms | 56369 | 2560 | 1.64106e+06 | 33169.3 | 0.435622 | 1.52638 | 4(Loss) | true |
| simdjson (ondemand) | 1496.92 | 0.23001 | 3789.31ms | 56369 | 160 | 1.09168e+06 | 35912.1 | 0.167941 | 1.65272 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3043.64 | 0.340537 | 2112.34ms | 56369 | 160 | 578819 | 17662.3 | 0.245753 | 0.812201 | 1(Win) | true |
| Jsonifier (two-stage) | 2394.9 | 0.0521115 | 2574.75ms | 56369 | 30 | 4104.82 | 22446.7 | 0.101677 | 1.03251 | 2(Loss) | true |
| Glaze | 2050.79 | 0.181141 | 3066.86ms | 56369 | 320 | 721477 | 26213.2 | 0.49879 | 1.20603 | 3(Loss) | true |
| simdjson (reflection) | 1951.32 | 0.136077 | 3106.71ms | 56369 | 640 | 899447 | 27549.4 | 0.172573 | 1.26755 | 4(Loss) | true |
| simdjson (ondemand) | 1792.28 | 0.327026 | 3466.66ms | 56369 | 80 | 769700 | 29994 | 0.0260954 | 1.38015 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15940.6 | 0.190825 | 338.15ms | 56369 | 4890 | 202513 | 3372.38 | 0.097629 | 0.154072 | 1(Win) | true |
| simdjson (reflection) | 13802 | 0.0403015 | 395.733ms | 56369 | 80 | 197.119 | 3894.91 | 0.0709762 | 0.178138 | 2(Loss) | true |
| Glaze | 5257.68 | 0.323629 | 1031.88ms | 56369 | 320 | 350378 | 10224.6 | 0.13878 | 0.469697 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16890.6 | 0.110853 | 330.257ms | 56369 | 160 | 1991.62 | 3182.71 | 0.137469 | 0.145365 | 1(Win) | true |
| simdjson (reflection) | 13680.5 | 0.0759913 | 398.887ms | 56369 | 40 | 356.667 | 3929.5 | 0.0551689 | 0.179757 | 2(Loss) | true |
| Glaze | 5933.32 | 0.311758 | 935.704ms | 56369 | 320 | 255312 | 9060.3 | 0.0684427 | 0.416058 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2776.93 | 0.0934158 | 2919.21ms | 83958 | 4890 | 3.54768e+06 | 28833.5 | 0.834667 | 0.89074 | 1(Win) | true |
| Jsonifier (two-stage) | 2663.98 | 0.146415 | 3026.08ms | 83958 | 1280 | 2.47882e+06 | 30056 | 0.12081 | 0.928501 | 2(Loss) | true |
| simdjson (reflection) | 2394.83 | 0.0605101 | 3357.83ms | 83958 | 4890 | 2.00142e+06 | 33433.9 | 0.140196 | 1.03299 | 3(Loss) | true |
| simdjson (ondemand) | 2132.9 | 0.334335 | 3837.64ms | 83958 | 40 | 630100 | 37539.8 | 0.00714847 | 1.15995 | 4(Loss) | true |
| Glaze | 1930.99 | 0.14758 | 4193.72ms | 83958 | 320 | 1.19832e+06 | 41465.1 | 0.117047 | 1.28129 | 5(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3451.82 | 0.271393 | 2700.63ms | 83958 | 320 | 1.26816e+06 | 23196 | 1.55105 | 0.716452 | 1(Win) | true |
| Jsonifier (two-stage) | 3399.27 | 0.0538507 | 2708.23ms | 83958 | 4890 | 786765 | 23554.7 | 0.112869 | 0.727492 | 2(Loss) | true |
| simdjson (reflection) | 2631.12 | 0.0885855 | 3357.86ms | 83958 | 4890 | 3.55367e+06 | 30431.4 | 0.16164 | 0.940119 | 3(Loss) | true |
| simdjson (ondemand) | 2480.62 | 0.184677 | 3607.6ms | 83958 | 320 | 1.13705e+06 | 32277.7 | 0.0321036 | 0.997237 | 4(Loss) | true |
| Glaze | 2312.66 | 0.128132 | 3872ms | 83958 | 640 | 1.2595e+06 | 34621.9 | 0.72074 | 1.06971 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 24864.7 | 0.218319 | 364.224ms | 94370 | 2560 | 159854 | 3619.51 | 0.511367 | 0.0988121 | 1(Win) | true |
| Glaze | 5086.02 | 0.137492 | 1781.98ms | 94370 | 2560 | 1.51534e+06 | 17695.2 | 0.260106 | 0.48604 | 2(Loss) | true |
| simdjson (reflection) | 528.65 | 0.156642 | 8986.45ms | 94370 | 320 | 2.27561e+07 | 170242 | 0.0631248 | 4.68189 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25492.8 | 0.206532 | 362.965ms | 94370 | 4890 | 259964 | 3530.34 | 0.0596638 | 0.0963688 | 1(Win) | true |
| Glaze | 5631.42 | 0.178693 | 1602.11ms | 94370 | 640 | 521948 | 15981.5 | 0.0753724 | 0.43889 | 2(Loss) | true |
| simdjson (reflection) | 519.393 | 0.109291 | 8943.1ms | 94370 | 640 | 2.29522e+07 | 173276 | 0.376215 | 4.76573 | 3(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1889.33 | 0.148305 | 2712.1ms | 53331 | 1280 | 2.04017e+06 | 26919.8 | 0.00737777 | 1.30895 | 1(Win) | true |
| simdjson (reflection) | 1665.61 | 0.302663 | 3058.1ms | 53331 | 160 | 1.36662e+06 | 30535.5 | 0.0473813 | 1.48503 | 2(Loss) | true |
| Jsonifier (two-stage) | 1463.4 | 0.128722 | 3571.85ms | 53331 | 2560 | 5.12361e+06 | 34754.9 | 0.000756419 | 1.69035 | 3(Loss) | true |
| Glaze | 1401.53 | 0.168821 | 3727.64ms | 53331 | 1280 | 4.80413e+06 | 36289.2 | 0.515441 | 1.76511 | 4(Loss) | true |
| simdjson (ondemand) | 1242.15 | 0.140476 | 4209ms | 53331 | 4890 | 1.6178e+07 | 40945.4 | 0.0607259 | 1.99175 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2497.87 | 0.218516 | 2537.46ms | 53331 | 4890 | 9.68044e+06 | 20361.5 | 0.492795 | 0.989814 | 1(Win) | true |
| simdjson (reflection) | 1930.9 | 0.0894576 | 3192.8ms | 53331 | 4890 | 2.71509e+06 | 26340.3 | 0.162381 | 1.28071 | 2(Loss) | true |
| Jsonifier (two-stage) | 1836.78 | 0.0751401 | 3407.81ms | 53331 | 4890 | 2.11689e+06 | 27690 | 0.0736385 | 1.34649 | 3(Loss) | true |
| Glaze | 1726.7 | 0.0925812 | 3470.73ms | 53331 | 4890 | 3.63649e+06 | 29455.3 | 0.0182971 | 1.43248 | 4(Loss) | true |
| simdjson (ondemand) | 1372.43 | 0.468724 | 4165.55ms | 53331 | 160 | 4.82765e+06 | 37058.8 | 0.255493 | 1.80262 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12197.2 | 0.371643 | 459.214ms | 58581 | 1280 | 370898 | 4580.32 | 0.0206769 | 0.201731 | 1(Win) | true |
| simdjson (reflection) | 10725.3 | 0.0610525 | 520.956ms | 58581 | 30 | 303.403 | 5208.9 | 0.204359 | 0.229664 | 2(Loss) | true |
| Glaze | 6389.77 | 0.345904 | 876.65ms | 58581 | 640 | 585375 | 8743.23 | 0.597454 | 0.386255 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13234.8 | 0.128179 | 431.131ms | 58581 | 4890 | 143158 | 4221.22 | 0.19886 | 0.185859 | 1(Win) | true |
| simdjson (reflection) | 11249.8 | 0.0554895 | 517.955ms | 58581 | 40 | 303.741 | 4966.05 | 0.222685 | 0.218972 | 2(Loss) | true |
| Glaze | 7197.75 | 0.141451 | 777.304ms | 58581 | 2560 | 308581 | 7761.76 | 0.335772 | 0.342721 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2003.08 | 0.244656 | 3131.56ms | 65103 | 1280 | 7.36084e+06 | 30995.8 | 0.140314 | 1.23465 | 1(Win) | true |
| simdjson (reflection) | 1974.58 | 0.163873 | 3135.95ms | 65103 | 2560 | 6.79686e+06 | 31443.1 | 0.405154 | 1.25268 | 2(Loss) | true |
| Jsonifier (two-stage) | 1693.49 | 0.127878 | 3718.04ms | 65103 | 2560 | 5.62685e+06 | 36662.1 | 0.172572 | 1.4604 | 3(Loss) | true |
| Glaze | 1551.19 | 0.211928 | 4079.13ms | 65103 | 640 | 4.60498e+06 | 40025.4 | 0.343784 | 1.59494 | 4(Loss) | true |
| simdjson (ondemand) | 1485.47 | 0.17335 | 4252.18ms | 65103 | 1280 | 6.71945e+06 | 41796.3 | 0.187847 | 1.66555 | 5(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2602.76 | 0.206136 | 2956.02ms | 65103 | 1280 | 3.09493e+06 | 23854.3 | 0.0247536 | 0.950085 | 1(Win) | true |
| simdjson (reflection) | 2291.48 | 0.107911 | 3259.82ms | 65103 | 2560 | 2.18846e+06 | 27094.7 | 0.209069 | 1.07925 | 2(Loss) | true |
| Jsonifier (two-stage) | 2148.77 | 0.442344 | 3434.35ms | 65103 | 80 | 1.30687e+06 | 28894.2 | 0.00519107 | 1.15101 | 3(Loss) | true |
| Glaze | 2125.2 | 0.223359 | 3342.97ms | 65103 | 320 | 1.36257e+06 | 29214.7 | 0.0603355 | 1.16336 | 4(Loss) | true |
| simdjson (ondemand) | 1636.48 | 0.472569 | 4262.54ms | 65103 | 80 | 2.57158e+06 | 37939.3 | 0.306855 | 1.51179 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16978.1 | 0.0989959 | 456.945ms | 78778 | 80 | 1535.18 | 4425.04 | 0.155324 | 0.1449 | 1(Win) | true |
| Glaze | 5207.24 | 0.425071 | 1469.63ms | 78778 | 160 | 601780 | 14427.7 | 0.00164611 | 0.474526 | 2(Loss) | true |
| simdjson (reflection) | 659.043 | 0.243253 | 5891.84ms | 78778 | 160 | 1.23032e+07 | 113996 | 0.0239534 | 3.75511 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16957.2 | 0.329871 | 458.77ms | 78778 | 640 | 136700 | 4430.48 | 0.206916 | 0.145094 | 1(Win) | true |
| Glaze | 5862.65 | 0.0497459 | 1289.98ms | 78778 | 30 | 1219.15 | 12814.8 | 0.20792 | 0.421352 | 2(Loss) | true |
| simdjson (reflection) | 656.31 | 0.217375 | 5849.69ms | 78778 | 160 | 9.90674e+06 | 114471 | 0.308785 | 3.77096 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1840.89 | 0.114099 | 628.397ms | 11812 | 40 | 1949.92 | 6119.23 | 0.12092 | 1.3389 | 1(Win) | true |
| Jsonifier (two-stage) | 1690.18 | 0.112436 | 702.782ms | 11812 | 40 | 2246.23 | 6664.85 | 0.183463 | 1.45858 | 2(Loss) | true |
| Glaze | 1630.58 | 0.118517 | 690.906ms | 11812 | 4890 | 327814 | 6908.44 | 0.00126274 | 1.51238 | 3(Loss) | true |
| simdjson (reflection) | 1453.99 | 0.120454 | 784.724ms | 11812 | 40 | 3483.59 | 7747.5 | 0.0111877 | 1.69713 | 4(Loss) | true |
| simdjson (ondemand) | 1186.64 | 0.149607 | 1003.35ms | 11812 | 30 | 6051.14 | 9493.03 | 0.21793 | 2.08016 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2006.76 | 0.0702221 | 623.62ms | 11812 | 40 | 621.533 | 5613.43 | 0.0173661 | 1.22785 | 1(Win) | true |
| Glaze | 1873.94 | 0.199479 | 652.002ms | 11812 | 2560 | 368103 | 6011.28 | 0.00403522 | 1.31548 | 2(Loss) | true |
| Jsonifier (two-stage) | 1794.35 | 0.269009 | 664.599ms | 11812 | 640 | 182536 | 6277.94 | 0.0754698 | 1.37352 | 3(Loss) | true |
| simdjson (reflection) | 1593.22 | 0.0747024 | 801.791ms | 11812 | 40 | 1115.89 | 7070.45 | 0.282304 | 1.54828 | 4(Loss) | true |
| simdjson (ondemand) | 1248.86 | 0.121145 | 957.231ms | 11812 | 30 | 3582.2 | 9020.07 | 0.168598 | 1.97633 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13750.3 | 0.0810875 | 86.7779ms | 11812 | 640 | 282.43 | 819.241 | 0.0759664 | 0.174096 | 1(Win) | true |
| simdjson (reflection) | 11178.2 | 0.301679 | 105.43ms | 11812 | 2560 | 23661.3 | 1007.75 | 0.120559 | 0.215609 | 2(Loss) | true |
| Glaze | 3857.92 | 0.123989 | 300.4ms | 11812 | 80 | 1048.56 | 2919.91 | 0.283774 | 0.635982 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14283.2 | 0.0888245 | 83.0328ms | 11812 | 80 | 39.2601 | 788.675 | 0.0253654 | 0.167174 | 1(Win) | true |
| simdjson (reflection) | 11397.3 | 0.0692487 | 101.532ms | 11812 | 640 | 299.808 | 988.372 | 0.107616 | 0.211334 | 2(Loss) | true |
| Glaze | 4283.93 | 0.334397 | 267.979ms | 11812 | 160 | 12371.1 | 2629.55 | 0.0161598 | 0.571892 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3067.28 | 0.0819278 | 802.145ms | 25388 | 40 | 1672.91 | 7893.6 | 0.424074 | 0.804176 | 1(Win) | true |
| Jsonifier | 2981.26 | 0.121814 | 838.687ms | 25388 | 40 | 3914.8 | 8121.35 | 0.0285175 | 0.827805 | 2(Loss) | true |
| simdjson (reflection) | 2816.97 | 0.108823 | 865.54ms | 25388 | 4890 | 427800 | 8595.02 | 0.166354 | 0.876074 | 3(Loss) | true |
| Glaze | 2491.52 | 0.0735167 | 1005.09ms | 25388 | 30 | 1531.17 | 9717.73 | 0.224147 | 0.990851 | 4(Loss) | true |
| simdjson (ondemand) | 2337.05 | 0.111311 | 1086.59ms | 25388 | 2560 | 340433 | 10360 | 0.530524 | 1.05658 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3280.68 | 0.283085 | 787.104ms | 25388 | 1280 | 558693 | 7380.15 | 0.237793 | 0.751762 | 1(Win) | true |
| Jsonifier | 3188.77 | 0.0687275 | 816.951ms | 25388 | 30 | 816.947 | 7592.87 | 0.130654 | 0.77357 | 2(Loss) | true |
| simdjson (reflection) | 2924.95 | 0.115865 | 899.002ms | 25388 | 2560 | 235485 | 8277.7 | 0.171468 | 0.843658 | 3(Loss) | true |
| Glaze | 2607.59 | 0.729748 | 1031.63ms | 25388 | 80 | 367296 | 9285.17 | 0.0745257 | 0.946718 | 4(Loss) | true |
| simdjson (ondemand) | 2428.71 | 0.786964 | 1032.9ms | 25388 | 160 | 984775 | 9969.04 | 0.00457688 | 1.01316 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27836 | 0.156481 | 112.231ms | 31235 | 40 | 112.163 | 1070.12 | 0.103463 | 0.0866304 | 1(Win) | true |
| Glaze | 5456.16 | 0.0729746 | 560.676ms | 31235 | 80 | 1269.82 | 5459.52 | 0.0375632 | 0.45147 | 2(Loss) | true |
| simdjson (reflection) | 552.293 | 0.29634 | 5367.58ms | 31235 | 80 | 2.04369e+06 | 53935.2 | 0.0481132 | 4.48042 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 31016.4 | 0.0946617 | 101.109ms | 31235 | 320 | 264.485 | 960.397 | 0.0576266 | 0.077554 | 1(Win) | true |
| Glaze | 5998.9 | 0.109547 | 501.629ms | 31235 | 4890 | 144694 | 4965.58 | 0.0402982 | 0.410459 | 2(Loss) | true |
| simdjson (reflection) | 548.377 | 0.116174 | 5406.16ms | 31235 | 2560 | 1.01948e+07 | 54320.3 | 1.15485 | 4.51247 | 3(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2467.27 | 0.218034 | 4274.35ms | 108313 | 160 | 1.3332e+06 | 41866.3 | 0.99522 | 1.00279 | 1(Win) | true |
| Jsonifier (two-stage) | 2057.39 | 0.143439 | 5045.43ms | 108313 | 1280 | 6.63857e+06 | 50207 | 0.0283127 | 1.20267 | 2(Loss) | true |
| Glaze | 1599.94 | 0.384604 | 6268.44ms | 108313 | 160 | 9.86511e+06 | 64562 | 0.0945385 | 1.54676 | 3(Loss) | true |
| simdjson (reflection) | 1586.45 | 0.159384 | 6602.26ms | 108313 | 640 | 6.89251e+06 | 65110.9 | 0.348285 | 1.5599 | 4(Loss) | true |
| simdjson (ondemand) | 1205.79 | 0.105005 | 8569.38ms | 108313 | 640 | 5.17866e+06 | 85666.4 | 0.223457 | 2.05261 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2702.6 | 0.0737211 | 4003.53ms | 108313 | 2560 | 2.03246e+06 | 38220.7 | 0.610902 | 0.915416 | 1(Win) | true |
| Jsonifier (two-stage) | 2215.83 | 0.20068 | 4722.57ms | 108313 | 640 | 5.60113e+06 | 46616.9 | 0.330473 | 1.11663 | 2(Loss) | true |
| Glaze | 1768.12 | 0.125023 | 6058.33ms | 108313 | 1280 | 6.82857e+06 | 58421.1 | 0.129163 | 1.3996 | 3(Loss) | true |
| simdjson (reflection) | 1594.75 | 0.10845 | 6688.46ms | 108313 | 1280 | 6.31606e+06 | 64772.3 | 0.300897 | 1.55179 | 4(Loss) | true |
| simdjson (ondemand) | 1354.09 | 0.317163 | 8152.55ms | 108313 | 30 | 1.75612e+06 | 76284.1 | 0.0494012 | 1.82777 | 5(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17096 | 0.278551 | 606.65ms | 108313 | 1280 | 362568 | 6042.07 | 0.301741 | 0.144166 | 1(Win) | true |
| simdjson (reflection) | 14236.4 | 0.0395217 | 742.827ms | 108313 | 40 | 328.922 | 7255.73 | 0.189519 | 0.173299 | 2(Loss) | true |
| Glaze | 2661.55 | 0.350575 | 4126.18ms | 108313 | 40 | 740481 | 38810.2 | 0.0246652 | 0.929568 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18283 | 0.0362194 | 591.434ms | 108313 | 40 | 167.497 | 5649.8 | 0.0365661 | 0.134778 | 1(Win) | true |
| simdjson (reflection) | 14551.9 | 0.157791 | 730.983ms | 108313 | 30 | 3763.63 | 7098.4 | 0.0893017 | 0.169487 | 2(Loss) | true |
| Glaze | 2669.3 | 0.325476 | 3936.92ms | 108313 | 160 | 2.5382e+06 | 38697.6 | 1.03931 | 0.926876 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3178.1 | 0.241413 | 5580.06ms | 183677 | 2560 | 4.53248e+07 | 55117.3 | 0.595498 | 0.778594 | 1(Win) | true |
| Jsonifier (two-stage) | 3064.8 | 0.122346 | 5694.38ms | 183677 | 1280 | 6.25885e+06 | 57154.7 | 0.102521 | 0.807367 | 2(Loss) | true |
| simdjson (reflection) | 2489.38 | 0.124585 | 7008.73ms | 183677 | 640 | 4.91854e+06 | 70366.2 | 0.0444951 | 0.994153 | 3(Loss) | true |
| Glaze | 2278.75 | 0.528059 | 8170.48ms | 183677 | 40 | 6.59085e+06 | 76870.3 | 0.388492 | 1.08607 | 4(Loss) | true |
| simdjson (ondemand) | 1942.35 | 0.305367 | 9039.29ms | 183677 | 30 | 2.27519e+06 | 90183.4 | 0.36367 | 1.27423 | 5(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3414.22 | 0.068411 | 5295.07ms | 183677 | 4890 | 6.02405e+06 | 51305.5 | 0.085929 | 0.724747 | 1(Win) | true |
| Jsonifier (two-stage) | 3321.86 | 0.0630769 | 5420.86ms | 183677 | 4890 | 5.40999e+06 | 52731.9 | 0.0699945 | 0.744901 | 2(Loss) | true |
| simdjson (reflection) | 2590.57 | 0.104025 | 7101.48ms | 183677 | 1280 | 6.3329e+06 | 67617.7 | 0.249608 | 0.955297 | 3(Loss) | true |
| Glaze | 2307.5 | 0.55068 | 7768.86ms | 183677 | 30 | 5.24258e+06 | 75912.4 | 0.197458 | 1.07257 | 4(Loss) | true |
| simdjson (ondemand) | 2055.8 | 0.0896387 | 8755.42ms | 183677 | 4890 | 2.85265e+07 | 85206.9 | 0.0666381 | 1.20391 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 33123.4 | 0.0488436 | 655.277ms | 213963 | 30 | 271.609 | 6160.33 | 0.0535398 | 0.0744283 | 1(Win) | true |
| Glaze | 3748.64 | 0.153391 | 5456.79ms | 213963 | 320 | 2.2309e+06 | 54433.4 | 0.0615626 | 0.66012 | 2(Loss) | true |
| simdjson (reflection) | 493.521 | 0.297446 | 5247.76ms | 213963 | 160 | 2.41993e+08 | 413460 | 0.554829 | 5.01596 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 33327.5 | 0.0542528 | 652.367ms | 213963 | 30 | 331.007 | 6122.6 | 0.000544434 | 0.073974 | 1(Win) | true |
| Glaze | 4030.11 | 0.0725714 | 5118.07ms | 213963 | 2560 | 3.45632e+06 | 50631.7 | 0.47927 | 0.613997 | 2(Loss) | true |
| simdjson (reflection) | 497.653 | 0.145071 | 5270.24ms | 213963 | 160 | 5.66117e+07 | 410027 | 0.0689484 | 4.97443 | 3(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 789.371 | 0.518998 | 6901.95ms | 1834197 | 160 | 2.11632e+10 | 2.21597e+06 | 0.507299 | 3.13621 | 1(Win) | true |
| Jsonifier (two-stage) | 738.991 | 0.475947 | 7428.62ms | 1834197 | 160 | 2.03072e+10 | 2.36705e+06 | 0.194372 | 3.34999 | 2(Loss) | true |
| simdjson (reflection) | 647.481 | 0.140167 | 8463.52ms | 1834197 | 160 | 2.29428e+09 | 2.70159e+06 | 0.302742 | 3.82365 | 3(Loss) | true |
| Glaze | 639.587 | 0.323879 | 8700.46ms | 1834197 | 40 | 3.13848e+09 | 2.73493e+06 | 0.80174 | 3.87083 | 4(Loss) | true |
| simdjson (ondemand) | 538.608 | 0.602573 | 10214.5ms | 1834197 | 30 | 1.14891e+10 | 3.24768e+06 | 0.317273 | 4.59654 | 5(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 888.422 | 0.0944819 | 6983.73ms | 1834197 | 160 | 5.53695e+08 | 1.96892e+06 | 1.46353 | 2.78664 | 1(Win) | true |
| Jsonifier (two-stage) | 827.261 | 0.55598 | 7493.23ms | 1834197 | 30 | 4.14616e+09 | 2.11448e+06 | 0.55153 | 2.99256 | 2(Loss) | true |
| simdjson (reflection) | 720.432 | 0.12382 | 8244.21ms | 1834197 | 40 | 3.61531e+08 | 2.42802e+06 | 0.236619 | 3.43645 | 3(Loss) | true |
| Glaze | 689.688 | 0.398766 | 8891.26ms | 1834197 | 30 | 3.06863e+09 | 2.53626e+06 | 0.483592 | 3.58963 | 4(Loss) | true |
| simdjson (ondemand) | 584.805 | 0.0966917 | 10110.6ms | 1834197 | 40 | 3.34587e+08 | 2.99113e+06 | 0.270621 | 4.23341 | 5(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1705.24 | 0.0822059 | 6891.94ms | 1922245 | 80 | 6.24804e+07 | 1.07504e+06 | 0.205935 | 1.45189 | 1(Win) | true |
| simdjson (reflection) | 999.64 | 0.107827 | 5638.52ms | 1922245 | 40 | 1.56404e+08 | 1.83386e+06 | 1.05167 | 2.47662 | 2(Loss) | true |
| Glaze | 887.546 | 0.337447 | 6094.64ms | 1833577 | 160 | 7.07209e+09 | 1.97019e+06 | 0.434824 | 2.78951 | 3(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1687.61 | 0.137471 | 6996.93ms | 1922245 | 40 | 8.91973e+07 | 1.08626e+06 | 0.0456241 | 1.46697 | 1(Win) | true |
| simdjson (reflection) | 1018.87 | 0.0840363 | 5625.31ms | 1922245 | 80 | 1.82897e+08 | 1.79925e+06 | 0.0227869 | 2.4299 | 2(Loss) | true |
| Glaze | 895.708 | 0.157519 | 6352.3ms | 1833577 | 30 | 2.83695e+08 | 1.95224e+06 | 0.0652261 | 2.76408 | 3(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2504.7 | 0.255203 | 8691.01ms | 7351818 | 40 | 2.04132e+09 | 2.79924e+06 | 0.187951 | 0.988433 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2488.84 | 0.601083 | 8811.87ms | 7351818 | 40 | 1.14689e+10 | 2.81707e+06 | 0.540048 | 0.994647 | 1(Tie) | true |
| simdjson (reflection) | 2260.73 | 0.182822 | 9587.68ms | 7351818 | 40 | 1.28591e+09 | 3.10131e+06 | 0.976359 | 1.09506 | 3(Loss) | true |
| simdjson (ondemand) | 1891.13 | 0.0903634 | 5529.35ms | 7351818 | 80 | 8.97885e+08 | 3.70743e+06 | 0.0846849 | 1.30911 | 4(Loss) | true |
| Glaze | 1843.63 | 0.149153 | 5683.69ms | 7351818 | 80 | 2.57391e+09 | 3.80295e+06 | 1.03741 | 1.34279 | 5(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2758.7 | 0.203837 | 8806.41ms | 7351818 | 30 | 8.0513e+08 | 2.5415e+06 | 0.280502 | 0.897425 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2742.23 | 0.441628 | 8806.87ms | 7351818 | 30 | 3.82488e+09 | 2.55677e+06 | 0.258831 | 0.902777 | 1(Tie) | true |
| simdjson (reflection) | 2565.93 | 0.17324 | 9414.05ms | 7351818 | 30 | 6.72226e+08 | 2.73243e+06 | 0.921858 | 0.964853 | 3(Loss) | true |
| simdjson (ondemand) | 2053.25 | 0.185567 | 5507.9ms | 7351818 | 30 | 1.20456e+09 | 3.4147e+06 | 0.252982 | 1.20577 | 4(Loss) | true |
| Glaze | 2022.39 | 0.108297 | 5686.23ms | 7351818 | 80 | 1.12768e+09 | 3.46681e+06 | 0.117222 | 1.22415 | 5(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8402.28 | 0.101497 | 7171.99ms | 10018896 | 80 | 1.06571e+08 | 1.13716e+06 | 0.759648 | 0.294623 | 1(Win) | true |
| Glaze | 3120.81 | 0.169828 | 9032.44ms | 9930228 | 30 | 7.96749e+08 | 3.03453e+06 | 1.62633 | 0.793248 | 2(Loss) | true |
| simdjson (reflection) | 222.739 | 0.399253 | 13005.5ms | 10018896 | 30 | 8.79961e+11 | 4.28966e+07 | 2.30315 | 11.1152 | 3(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8354.85 | 0.111173 | 7248.44ms | 10018896 | 80 | 1.29316e+08 | 1.14362e+06 | 1.27039 | 0.296307 | 1(Win) | true |
| Glaze | 3743.58 | 0.161551 | 8065.71ms | 9930228 | 160 | 2.67228e+09 | 2.52972e+06 | 0.735101 | 0.661333 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 207.753 | 2.64779 | 13103.4ms | 10018896 | 30 | 4.44873e+13 | 4.5991e+07 | 6.32719 | 11.9171 | -(Loss) | false |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 828.086 | 0.185179 | 6549.69ms | 1834197 | 30 | 4.59035e+08 | 2.11237e+06 | 0.236587 | 2.98972 | 1(Win) | true |
| Jsonifier (two-stage) | 739.309 | 0.139328 | 7384.57ms | 1834197 | 80 | 8.69378e+08 | 2.36603e+06 | 0.924156 | 3.3486 | 2(Loss) | true |
| simdjson (reflection) | 650.905 | 0.085361 | 8400.94ms | 1834197 | 80 | 4.20985e+08 | 2.68738e+06 | 0.0821997 | 3.8034 | 3(Loss) | true |
| Glaze | 618.751 | 0.174161 | 8679.78ms | 1834197 | 80 | 1.93934e+09 | 2.82703e+06 | 0.395437 | 4.00119 | 4(Loss) | true |
| simdjson (ondemand) | 540.462 | 0.181967 | 10317.4ms | 1834197 | 30 | 1.04056e+09 | 3.23654e+06 | 2.05207 | 4.58053 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 930.899 | 0.20484 | 6624.09ms | 1834197 | 30 | 4.44465e+08 | 1.87907e+06 | 0.0875623 | 2.65953 | 1(Win) | true |
| Jsonifier (two-stage) | 818.163 | 0.380049 | 7509.89ms | 1834197 | 30 | 1.98068e+09 | 2.13799e+06 | 0.96487 | 3.02597 | 2(Loss) | true |
| simdjson (reflection) | 714.438 | 0.609486 | 8245.67ms | 1834197 | 40 | 8.90739e+09 | 2.4484e+06 | 0.266958 | 3.46531 | 3(Loss) | true |
| Glaze | 680.229 | 0.105893 | 8835.5ms | 1834197 | 80 | 5.93208e+08 | 2.57152e+06 | 0.558395 | 3.63961 | 4(Loss) | true |
| simdjson (ondemand) | 608.097 | 0.150096 | 9811.28ms | 1834197 | 30 | 5.59246e+08 | 2.87656e+06 | 0.211874 | 4.07123 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1654.73 | 0.0860593 | 7066.32ms | 1922245 | 160 | 1.45438e+08 | 1.10785e+06 | 0.716104 | 1.49615 | 1(Win) | true |
| simdjson (reflection) | 1010.1 | 0.162093 | 5614.08ms | 1922245 | 160 | 1.38465e+09 | 1.81487e+06 | 0.0757342 | 2.45087 | 2(Loss) | true |
| Glaze | 865.224 | 0.134976 | 6409.29ms | 1833577 | 80 | 5.95308e+08 | 2.02102e+06 | 0.0565238 | 2.86132 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1657.18 | 0.101089 | 7026.96ms | 1922245 | 30 | 3.75149e+07 | 1.10621e+06 | 0.0419896 | 1.49392 | 1(Win) | true |
| simdjson (reflection) | 1018.76 | 0.0847852 | 5627.27ms | 1922245 | 160 | 3.72424e+08 | 1.79945e+06 | 0.586381 | 2.43014 | 2(Loss) | true |
| Glaze | 875.173 | 0.417 | 6128.52ms | 1833577 | 160 | 1.11072e+10 | 1.99805e+06 | 1.77968 | 2.82884 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2539 | 0.325432 | 8595.92ms | 7351818 | 80 | 6.46065e+09 | 2.76142e+06 | 0.488725 | 0.975037 | 1(Win) | true |
| Jsonifier (two-stage) | 2452.11 | 0.190152 | 9086.37ms | 7351818 | 40 | 1.18242e+09 | 2.85927e+06 | 0.101915 | 1.00954 | 2(Loss) | true |
| simdjson (reflection) | 2248.46 | 0.182715 | 9801.4ms | 7351818 | 160 | 5.19382e+09 | 3.11823e+06 | 0.0551363 | 1.10104 | 3(Loss) | true |
| Glaze | 1920.95 | 0.110265 | 5724.79ms | 7351818 | 30 | 4.85911e+08 | 3.64988e+06 | 0.652406 | 1.28873 | 4(Loss) | true |
| simdjson (ondemand) | 1789.44 | 2.20191 | 5901.51ms | 7351818 | 30 | 2.23293e+11 | 3.91813e+06 | 0.938513 | 1.38345 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 2799.62 | 0.117969 | 8724.86ms | 7351818 | 160 | 1.39651e+09 | 2.50435e+06 | 2.94963 | 0.884261 | -(Win) | false |
| Jsonifier (two-stage) | 2709.15 | 0.197804 | 9179.34ms | 7351818 | 40 | 1.04822e+09 | 2.58798e+06 | 0.131822 | 0.913794 | 2(Loss) | true |
| simdjson (reflection) | 2474.06 | 0.205964 | 9499.09ms | 7351818 | 80 | 2.72549e+09 | 2.8339e+06 | 0.415594 | 1.00067 | 3(Loss) | true |
| simdjson (ondemand) | 2099.22 | 0.116991 | 5530.68ms | 7351818 | 80 | 1.22143e+09 | 3.33993e+06 | 1.00778 | 1.17932 | 4(Loss) | true |
| Glaze | 2034.01 | 0.126157 | 5712.84ms | 7351818 | 30 | 5.67314e+08 | 3.447e+06 | 0.583218 | 1.21712 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7944.65 | 0.241985 | 7803.41ms | 10018896 | 30 | 2.54091e+08 | 1.20267e+06 | 0.707424 | 0.311571 | 1(Win) | true |
| Glaze | 2768.82 | 0.259079 | 5283.5ms | 9930228 | 80 | 6.28179e+09 | 3.4203e+06 | 0.173438 | 0.894055 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 331.986 | 4.00716 | 8007.79ms | 10018896 | 30 | 3.99021e+13 | 2.87806e+07 | 9.40511 | 7.45744 | -(Loss) | false |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8038.63 | 0.102804 | 7642.09ms | 10018896 | 320 | 4.77804e+08 | 1.18861e+06 | 0.224078 | 0.307938 | 1(Win) | true |
| Glaze | 3651.02 | 0.106133 | 8214.3ms | 9930228 | 40 | 3.03145e+08 | 2.59385e+06 | 0.927213 | 0.678082 | 2(Loss) | true |
| simdjson (reflection) | 288.543 | 3.19747 | 9897.23ms | 10018896 | 30 | 3.3632e+13 | 3.31138e+07 | 0.104494 | 8.58024 | 3(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1322.4 | 0.105539 | 8787.41ms | 461466 | 640 | 7.89514e+07 | 332795 | 0.182211 | 1.87197 | 1(Win) | true |
| Jsonifier (two-stage) | 1144.41 | 0.21026 | 5028.28ms | 461466 | 640 | 4.18416e+08 | 384554 | 0.349834 | 2.16315 | 2(Loss) | true |
| simdjson (reflection) | 1032.61 | 0.199881 | 5469.44ms | 461466 | 160 | 1.16111e+08 | 426192 | 0.206835 | 2.3974 | 3(Loss) | true |
| simdjson (ondemand) | 1010.56 | 0.134422 | 5598.27ms | 461466 | 160 | 5.48298e+07 | 435489 | 0.169819 | 2.44966 | 4(Loss) | true |
| Glaze | 985.363 | 0.11114 | 5831.98ms | 461466 | 320 | 7.88458e+07 | 446626 | 0.750732 | 2.51235 | 5(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1749.11 | 0.150108 | 8203.31ms | 461466 | 1280 | 1.82586e+08 | 251608 | 2.10788 | 1.41528 | 1(Win) | true |
| Jsonifier (two-stage) | 1489.72 | 0.207999 | 9431.07ms | 461466 | 320 | 1.20822e+08 | 295418 | 0.00832015 | 1.66173 | 2(Loss) | true |
| simdjson (reflection) | 1448.07 | 0.135619 | 9868.73ms | 461466 | 80 | 1.35903e+07 | 303914 | 0.375346 | 1.7095 | 3(Loss) | true |
| simdjson (ondemand) | 1313.83 | 0.410588 | 5017.63ms | 461466 | 30 | 5.67458e+07 | 334966 | 1.23841 | 1.88411 | 4(Loss) | true |
| Glaze | 1172.71 | 0.311299 | 5616.61ms | 461466 | 30 | 4.09429e+07 | 375276 | 0.7791 | 2.11102 | 5(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13360.2 | 0.294786 | 3412.92ms | 461466 | 320 | 3.01728e+06 | 32940.2 | 0.120471 | 0.18513 | 1(Win) | true |
| simdjson (reflection) | 9196.65 | 0.224701 | 4807.46ms | 461466 | 640 | 7.39965e+06 | 47853.1 | 0.128712 | 0.269036 | 2(Loss) | true |
| Glaze | 3254.89 | 0.642131 | 7003.81ms | 461466 | 30 | 2.26139e+07 | 135208 | 0.104126 | 0.760407 | 3(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13139.3 | 0.324254 | 3403.75ms | 461466 | 160 | 1.88722e+06 | 33494 | 0.102693 | 0.188242 | 1(Win) | true |
| simdjson (reflection) | 9168.16 | 0.185085 | 4770.89ms | 461466 | 2560 | 2.02067e+07 | 48001.8 | 0.111185 | 0.269856 | 2(Loss) | true |
| Glaze | 3435.11 | 0.192041 | 6377.11ms | 461466 | 320 | 1.93703e+07 | 128115 | 0.367469 | 0.720541 | 3(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1791.81 | 0.128434 | 5002.19ms | 728486 | 320 | 7.93534e+07 | 387729 | 0.155989 | 1.3816 | 1(Win) | true |
| Jsonifier (two-stage) | 1685.34 | 0.130374 | 5431.9ms | 728486 | 320 | 9.2427e+07 | 412224 | 0.18842 | 1.46888 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1567.89 | 0.217943 | 5759.13ms | 728486 | 40 | 3.73043e+07 | 443105 | 0.119139 | 1.57892 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1557.9 | 0.354539 | 5730.29ms | 728486 | 40 | 9.99884e+07 | 445945 | 0.484418 | 1.58905 | 3(Tie) | true |
| Glaze | 1266.91 | 0.317499 | 6942.36ms | 728486 | 30 | 9.09413e+07 | 548374 | 0.0477851 | 1.95408 | 5(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2337.58 | 0.0590917 | 9418.9ms | 728486 | 1280 | 3.94796e+07 | 297204 | 0.0499681 | 1.05901 | 1(Win) | true |
| simdjson (reflection) | 2159.39 | 0.256064 | 9942.82ms | 728486 | 30 | 2.03611e+07 | 321730 | 0.353495 | 1.14639 | 2(Loss) | true |
| Jsonifier (two-stage) | 2125.38 | 0.688774 | 5071.33ms | 728486 | 30 | 1.52071e+08 | 326878 | 0.540435 | 1.16475 | 3(Loss) | true |
| simdjson (ondemand) | 1930.49 | 0.432487 | 5219.8ms | 728486 | 40 | 9.68975e+07 | 359876 | 0.255003 | 1.28234 | 4(Loss) | true |
| Glaze | 1514.05 | 0.125424 | 6806.36ms | 728486 | 160 | 5.29959e+07 | 458861 | 0.7644 | 1.63509 | 5(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 21533 | 0.257526 | 3709.02ms | 837491 | 640 | 5.83946e+06 | 37091.5 | 0.144028 | 0.114877 | 1(Win) | true |
| Glaze | 3589.02 | 0.205284 | 5666.22ms | 837491 | 160 | 3.33918e+07 | 222538 | 0.061052 | 0.689712 | 2(Loss) | true |
| simdjson (reflection) | 526.508 | 0.310582 | 9638.61ms | 837491 | 320 | 7.1032e+09 | 1.51697e+06 | 1.29236 | 4.70183 | 3(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 21768.6 | 0.241786 | 3756.84ms | 837491 | 1280 | 1.00732e+07 | 36690.1 | 0.0731993 | 0.113627 | 1(Win) | true |
| Glaze | 4117.32 | 0.278533 | 5070.6ms | 837491 | 30 | 8.75799e+06 | 193984 | 0.227857 | 0.601216 | 2(Loss) | true |
| simdjson (reflection) | 523.881 | 0.234957 | 9768.46ms | 837491 | 30 | 3.84941e+08 | 1.52457e+06 | 2.25312 | 4.72558 | 3(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9257.14 | 0.187266 | 4876.89ms | 466906 | 640 | 5.19285e+06 | 48100.9 | 0.0489227 | 0.267263 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 9243.92 | 0.0656122 | 4847.16ms | 466906 | 4890 | 4.88455e+06 | 48169.6 | 0.155146 | 0.267631 | 1(Tie) | true |
| simdjson (reflection) | 7919.07 | 0.0990584 | 5756.18ms | 466906 | 1280 | 3.97103e+06 | 56228.4 | 0.187867 | 0.312415 | 3(Loss) | true |
| simdjson (ondemand) | 7602.23 | 0.772338 | 5806.39ms | 466906 | 30 | 6.13923e+06 | 58571.8 | 0.0210523 | 0.325492 | 4(Loss) | true |
| Glaze | 3028.45 | 0.320738 | 7600.47ms | 466906 | 40 | 8.89563e+06 | 147031 | 0.132139 | 0.817359 | 5(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 9695.99 | 0.465343 | 4724.09ms | 466906 | 30 | 1.37007e+06 | 45923.7 | 0.339025 | 0.255176 | 1(Win) | true |
| Jsonifier | 9444.62 | 0.0778033 | 4795.48ms | 466906 | 4890 | 6.57953e+06 | 47146 | 0.510254 | 0.261964 | 2(Loss) | true |
| simdjson (ondemand) | 7924.43 | 0.234584 | 5696.18ms | 466906 | 640 | 1.11199e+07 | 56190.3 | 0.133731 | 0.312241 | 3(Loss) | true |
| simdjson (reflection) | 7664.8 | 0.150441 | 5868.11ms | 466906 | 640 | 4.88844e+06 | 58093.6 | 0.0590937 | 0.322764 | 4(Loss) | true |
| Glaze | 3078.56 | 0.339418 | 7565.25ms | 466906 | 30 | 7.2303e+06 | 144638 | 0.0526095 | 0.80405 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10303.2 | 0.0898727 | 6017.34ms | 631514 | 2560 | 7.06513e+06 | 58453.8 | 0.587661 | 0.240139 | 1(Win) | true |
| Jsonifier (two-stage) | 9974.11 | 0.786659 | 6220.99ms | 631514 | 30 | 6.76881e+06 | 60382.2 | 0.565768 | 0.248056 | 2(Loss) | true |
| simdjson (reflection) | 9061.33 | 0.513241 | 6794.89ms | 631514 | 40 | 4.65462e+06 | 66464.7 | 0.0354324 | 0.273052 | 3(Loss) | true |
| simdjson (ondemand) | 8548.87 | 0.0843492 | 6904.86ms | 631514 | 2560 | 9.03963e+06 | 70448.9 | 0.0714868 | 0.289455 | 4(Loss) | true |
| Glaze | 3721.2 | 0.125331 | 8382.11ms | 631514 | 320 | 1.31664e+07 | 161845 | 0.0765824 | 0.665171 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9998.56 | 0.0589878 | 6082.17ms | 631514 | 4890 | 6.17341e+06 | 60234.6 | 0.067916 | 0.247484 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 9977.64 | 0.119002 | 6146.95ms | 631514 | 1280 | 6.6043e+06 | 60360.9 | 0.178898 | 0.248 | 1(Tie) | true |
| simdjson (reflection) | 8749.26 | 0.697179 | 6938.86ms | 631514 | 30 | 6.90929e+06 | 68835.4 | 0.0722459 | 0.282808 | 3(Loss) | true |
| simdjson (ondemand) | 8594.27 | 0.346557 | 7012.81ms | 631514 | 160 | 9.43666e+06 | 70076.8 | 0.0199741 | 0.287954 | 4(Loss) | true |
| Glaze | 3799.28 | 0.0684045 | 8191.69ms | 631514 | 1280 | 1.50502e+07 | 158519 | 0.129089 | 0.651539 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1866.14 | 0.106046 | 6101.64ms | 466906 | 640 | 4.09769e+07 | 238608 | 0.237657 | 1.32648 | 1(Win) | true |
| simdjson (reflection) | 1658.13 | 0.174358 | 6877.85ms | 466906 | 160 | 3.50774e+07 | 268542 | 1.34054 | 1.4929 | 2(Loss) | true |
| Glaze | 1536.58 | 0.173698 | 7327.62ms | 466906 | 160 | 4.05378e+07 | 289784 | 0.253133 | 1.61103 | 3(Loss) | true |
| Jsonifier (two-stage) | 1498.92 | 0.0841642 | 7546.67ms | 466906 | 1280 | 8.0014e+07 | 297064 | 0.0668038 | 1.65148 | 4(Loss) | true |
| simdjson (ondemand) | 1029.98 | 0.130608 | 5668.26ms | 466906 | 320 | 1.0202e+08 | 432314 | 0.180681 | 2.40351 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2292.28 | 0.176083 | 5673.96ms | 466906 | 160 | 1.87189e+07 | 194250 | 0.488869 | 1.07984 | 1(Win) | true |
| Glaze | 1937.47 | 0.0710783 | 6584.91ms | 466906 | 1280 | 3.41564e+07 | 229823 | 0.529182 | 1.27765 | 2(Loss) | true |
| simdjson (reflection) | 1910.93 | 0.193035 | 6563.43ms | 466906 | 160 | 3.23713e+07 | 233015 | 0.293919 | 1.29535 | 3(Loss) | true |
| Jsonifier (two-stage) | 1754.75 | 0.380143 | 7323.9ms | 466906 | 80 | 7.4441e+07 | 253755 | 0.205632 | 1.41072 | 4(Loss) | true |
| simdjson (ondemand) | 1113.92 | 0.126517 | 5436.61ms | 466906 | 320 | 8.18463e+07 | 399738 | 0.137625 | 2.2224 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13237.2 | 0.108145 | 3444.31ms | 475954 | 4890 | 6.72442e+06 | 34290 | 0.150663 | 0.186862 | 1(Win) | true |
| simdjson (reflection) | 9908.99 | 0.416267 | 4443.9ms | 475954 | 640 | 2.32699e+07 | 45807.4 | 0.228975 | 0.249687 | 2(Loss) | true |
| Glaze | 5668.92 | 0.425577 | 7874.77ms | 475954 | 40 | 4.64456e+06 | 80069.1 | 0.233614 | 0.436452 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13271.8 | 0.135994 | 3432.3ms | 475954 | 2560 | 5.53792e+06 | 34200.7 | 0.22008 | 0.186372 | 1(Win) | true |
| simdjson (reflection) | 10204.4 | 0.0702351 | 4429.7ms | 475954 | 4890 | 4.77281e+06 | 44481.4 | 0.273061 | 0.242429 | 2(Loss) | true |
| Glaze | 6596.43 | 0.107882 | 6898.39ms | 475954 | 1280 | 7.05377e+06 | 68810.7 | 0.197315 | 0.375159 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2093.29 | 0.427416 | 7346.6ms | 631514 | 30 | 4.53661e+07 | 287709 | 1.03625 | 1.18257 | 1(Win) | true |
| simdjson (reflection) | 2067.77 | 0.110476 | 7459.25ms | 631514 | 640 | 6.62632e+07 | 291259 | 0.118533 | 1.19715 | 2(Loss) | true |
| Jsonifier (two-stage) | 1823.14 | 0.143819 | 8329.81ms | 631514 | 320 | 7.22284e+07 | 330341 | 0.480634 | 1.35782 | 3(Loss) | true |
| Glaze | 1724.87 | 0.0893417 | 9041.45ms | 631514 | 640 | 6.22787e+07 | 349161 | 0.273997 | 1.43519 | 4(Loss) | true |
| simdjson (ondemand) | 1293.88 | 0.192506 | 5996.34ms | 631514 | 640 | 5.13857e+08 | 465466 | 0.188176 | 1.91329 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2462.35 | 0.288449 | 6862.96ms | 631514 | 30 | 1.49323e+07 | 244587 | 0.683758 | 1.00531 | 1(Win) | true |
| simdjson (reflection) | 2418.29 | 0.194357 | 7076.34ms | 631514 | 160 | 3.74862e+07 | 249043 | 0.207402 | 1.02359 | 2(Loss) | true |
| Jsonifier (two-stage) | 2206.96 | 0.148411 | 7726.85ms | 631514 | 320 | 5.24877e+07 | 272891 | 0.127004 | 1.12167 | 3(Loss) | true |
| Glaze | 1962.04 | 0.180943 | 8604.97ms | 631514 | 80 | 2.4679e+07 | 306956 | 0.076089 | 1.26169 | 4(Loss) | true |
| simdjson (ondemand) | 1430.93 | 0.175784 | 5754.86ms | 631514 | 30 | 1.64212e+07 | 420885 | 1.49396 | 1.73005 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18053.8 | 0.225987 | 3865.43ms | 716365 | 320 | 2.34017e+06 | 37841.2 | 0.070302 | 0.137034 | 1(Win) | true |
| Glaze | 4106.43 | 0.392419 | 8440.37ms | 716365 | 160 | 6.81961e+07 | 166368 | 0.283474 | 0.602759 | 2(Loss) | true |
| simdjson (reflection) | 560.388 | 0.183718 | 7763.02ms | 716365 | 30 | 1.50492e+08 | 1.21912e+06 | 0.300392 | 4.41783 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17707.8 | 0.107038 | 3895.29ms | 716365 | 4890 | 8.33922e+06 | 38580.8 | 0.61788 | 0.139706 | 1(Win) | true |
| Glaze | 4888.75 | 0.0911134 | 7207.03ms | 716365 | 1280 | 2.07514e+07 | 139745 | 0.247818 | 0.506319 | 2(Loss) | true |
| simdjson (reflection) | 548.203 | 0.390072 | 7751.47ms | 716365 | 80 | 1.89046e+09 | 1.24622e+06 | 0.217675 | 4.51585 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2298.53 | 0.247375 | 115.124ms | 2632 | 30 | 218.93 | 1092.03 | 0.061011 | 1.04973 | 1(Win) | true |
| Jsonifier (two-stage) | 2076.9 | 0.0370891 | 125.098ms | 2632 | 320 | 64.2962 | 1208.57 | 0.0315356 | 1.16558 | 2(Loss) | true |
| Glaze | 1868.54 | 0.0992556 | 134.345ms | 2632 | 30 | 53.3333 | 1343.33 | 0.200589 | 1.29702 | 3(Loss) | true |
| simdjson (reflection) | 1801.28 | 0.220288 | 144.82ms | 2632 | 160 | 1507.69 | 1393.49 | 0.0534015 | 1.34792 | 4(Loss) | true |
| simdjson (ondemand) | 1704.9 | 0.311225 | 151.975ms | 2632 | 30 | 629.857 | 1472.27 | 0.0294417 | 1.42575 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2571.93 | 0.0397751 | 107.445ms | 2632 | 320 | 48.2197 | 975.947 | 0.00672379 | 0.934914 | 1(Win) | true |
| Glaze | 2370.44 | 0.0804747 | 127.085ms | 2632 | 160 | 116.186 | 1058.91 | 0.0678306 | 1.01781 | 2(Loss) | true |
| Jsonifier (two-stage) | 2319.52 | 0.087189 | 117.747ms | 2632 | 80 | 71.2177 | 1082.15 | 0.161454 | 1.04006 | 3(Loss) | true |
| simdjson (ondemand) | 1995.08 | 0.299071 | 138.735ms | 2632 | 30 | 424.74 | 1258.13 | 0.0132489 | 1.21435 | 4(Loss) | true |
| simdjson (reflection) | 1930.88 | 0.114209 | 141.389ms | 2632 | 80 | 176.34 | 1299.96 | 0.0759061 | 1.25492 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11175.6 | 0.0806807 | 25.2026ms | 2632 | 1280 | 42.0317 | 224.602 | 0.164798 | 0.19504 | 1(Win) | true |
| simdjson (reflection) | 9133.71 | 0.0536502 | 31.3505ms | 2632 | 1280 | 27.8247 | 274.814 | 0.294815 | 0.244494 | 2(Loss) | true |
| Glaze | 4061.42 | 0.0788064 | 64.9771ms | 2632 | 320 | 75.9083 | 618.028 | 0.0863898 | 0.582475 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12958.4 | 0.10398 | 22.4307ms | 2632 | 640 | 25.9624 | 193.702 | 0.344861 | 0.164614 | 1(Win) | true |
| simdjson (reflection) | 9709.67 | 0.0963727 | 28.534ms | 2632 | 320 | 19.8619 | 258.512 | 0.00241774 | 0.228148 | 2(Loss) | true |
| Glaze | 4667 | 0.203694 | 55.7565ms | 2632 | 30 | 36.0057 | 537.833 | 0.0620155 | 0.503799 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2621.79 | 0.0915061 | 126.347ms | 3370 | 160 | 201.319 | 1225.84 | 0.0326201 | 0.923568 | 1(Win) | true |
| Jsonifier (two-stage) | 2488.6 | 0.0497451 | 219.592ms | 3370 | 160 | 66.0346 | 1291.44 | 0.0043554 | 0.973999 | 2(Loss) | true |
| simdjson (reflection) | 2225.95 | 0.122249 | 147.706ms | 3370 | 80 | 249.235 | 1443.83 | 0.234302 | 1.09098 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 2110.67 | 0.0404997 | 156.03ms | 3370 | 160 | 60.8474 | 1522.68 | 0.0727043 | 1.15185 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 2107.9 | 0.149842 | 225.677ms | 3370 | 80 | 417.559 | 1524.69 | 0.00901743 | 1.15328 | 4(Tie) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2975.4 | 0.0813035 | 182.881ms | 3370 | 80 | 61.6987 | 1080.15 | 0.169244 | 0.811116 | 1(Win) | true |
| Jsonifier (two-stage) | 2755.3 | 0.0493489 | 238.561ms | 3370 | 160 | 53.0149 | 1166.44 | 0.115603 | 0.877815 | 2(Loss) | true |
| Glaze | 2513.59 | 0.136117 | 143.113ms | 3370 | 30 | 90.869 | 1278.6 | 0.0782718 | 0.964372 | 3(Loss) | true |
| simdjson (ondemand) | 2479.27 | 0.341468 | 143.619ms | 3370 | 30 | 587.803 | 1296.3 | 0.0257208 | 0.977745 | 4(Loss) | true |
| simdjson (reflection) | 2352.19 | 0.0638883 | 150.212ms | 3370 | 320 | 243.841 | 1366.33 | 0.0171565 | 1.0307 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15224.9 | 0.227072 | 25.5265ms | 3643 | 320 | 85.9185 | 228.194 | 0.0136964 | 0.143551 | 1(Win) | true |
| Glaze | 4404.32 | 0.0583489 | 84.91ms | 3682 | 160 | 34.6254 | 797.269 | 0.0399962 | 0.543074 | 2(Loss) | true |
| simdjson (reflection) | 562.099 | 0.0657069 | 633.207ms | 3643 | 80 | 1319.49 | 6180.82 | 0.0363897 | 4.38484 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16648 | 0.26185 | 24.0067ms | 3643 | 80 | 23.8884 | 208.688 | 0.0538793 | 0.129498 | 1(Win) | true |
| Glaze | 4691.29 | 0.156742 | 77.9185ms | 3682 | 30 | 41.2931 | 748.5 | 0.147177 | 0.507478 | 2(Loss) | true |
| simdjson (reflection) | 535.958 | 0.154298 | 655.116ms | 3643 | 2560 | 256106 | 6482.29 | 0.150552 | 4.59923 | 3(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 894.827 | 0.0766 | 499.105ms | 4630 | 80 | 1142.96 | 4934.49 | 0.000253318 | 2.75131 | 1(Win) | true |
| Jsonifier (two-stage) | 788.676 | 0.159008 | 577.65ms | 4630 | 2560 | 202882 | 5598.64 | 0.839465 | 3.1231 | 2(Loss) | true |
| simdjson (reflection) | 676.37 | 0.0729925 | 675.14ms | 4630 | 80 | 1816.52 | 6528.25 | 0.0820187 | 3.64497 | 3(Loss) | true |
| Glaze | 670.56 | 0.180983 | 661.818ms | 4630 | 2560 | 363584 | 6584.81 | 0.0813652 | 3.67641 | 4(Loss) | true |
| simdjson (ondemand) | 650.782 | 0.304305 | 693.042ms | 4630 | 640 | 272828 | 6784.94 | 0.0722127 | 3.78834 | 5(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1061.27 | 0.114369 | 500.101ms | 4630 | 4890 | 110723 | 4160.59 | 0.0706298 | 2.31741 | 1(Win) | true |
| Jsonifier (two-stage) | 881.373 | 0.44555 | 589.332ms | 4630 | 2560 | 1.27549e+06 | 5009.81 | 0.0211895 | 2.79271 | 2(Loss) | true |
| Glaze | 815.386 | 0.400103 | 633.175ms | 4630 | 640 | 300442 | 5415.24 | 0.000288537 | 3.02107 | 3(Loss) | true |
| simdjson (reflection) | 761.864 | 0.181584 | 685.44ms | 4630 | 30 | 3322.64 | 5795.67 | 0.369451 | 3.23415 | 4(Loss) | true |
| simdjson (ondemand) | 752.422 | 0.119275 | 696.939ms | 4630 | 40 | 1959.73 | 5868.4 | 0.223863 | 3.27401 | 5(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1502.14 | 0.345974 | 300.872ms | 4630 | 1280 | 132385 | 2939.48 | 0.135891 | 1.63285 | 1(Win) | true |
| Glaze | 1357.41 | 0.100676 | 330.608ms | 4630 | 30 | 321.748 | 3252.9 | 0.122816 | 1.8093 | 2(Loss) | true |
| simdjson (reflection) | 1290.92 | 0.0479705 | 357.616ms | 4630 | 40 | 107.69 | 3420.45 | 0.165882 | 1.90336 | 3(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1591.65 | 0.0734996 | 296.114ms | 4630 | 40 | 166.302 | 2774.18 | 0.0111157 | 1.54115 | 1(Win) | true |
| Glaze | 1478.97 | 0.0919958 | 310.281ms | 4630 | 40 | 301.743 | 2985.53 | 0.0444005 | 1.6584 | 2(Loss) | true |
| simdjson (reflection) | 1286.76 | 0.0540924 | 350.062ms | 4630 | 30 | 103.362 | 3431.5 | 0.42752 | 1.90909 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1872.62 | 0.0662735 | 616.029ms | 11579 | 30 | 458.189 | 5896.87 | 0.130408 | 1.3159 | 1(Win) | true |
| Jsonifier | 1855.72 | 0.126111 | 607.706ms | 11579 | 4890 | 275380 | 5950.56 | 0.26091 | 1.32791 | 2(Loss) | true |
| simdjson (reflection) | 1622.56 | 0.134729 | 687.387ms | 11579 | 2560 | 215232 | 6805.68 | 0.187638 | 1.51965 | 3(Loss) | true |
| simdjson (ondemand) | 1589.96 | 0.105496 | 733.871ms | 11579 | 4890 | 262511 | 6945.19 | 0.0408182 | 1.55087 | 4(Loss) | true |
| Glaze | 1398.58 | 0.302582 | 808.054ms | 11579 | 320 | 182644 | 7895.59 | 0.575708 | 1.76417 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2191.45 | 0.0527465 | 611.714ms | 11579 | 30 | 211.926 | 5038.93 | 0.164989 | 1.12317 | 1(Win) | true |
| Jsonifier | 2161.67 | 0.0409387 | 598.167ms | 11579 | 30 | 131.206 | 5108.37 | 0.321419 | 1.13903 | 2(Loss) | true |
| simdjson (reflection) | 1818.01 | 0.120903 | 696.835ms | 11579 | 40 | 2157.18 | 6074 | 0.178124 | 1.35579 | 3(Loss) | true |
| simdjson (ondemand) | 1752.23 | 0.1511 | 736.251ms | 11579 | 4890 | 443403 | 6302.03 | 0.190162 | 1.40677 | 4(Loss) | true |
| Glaze | 1563.72 | 0.0750118 | 796.758ms | 11579 | 30 | 841.789 | 7061.73 | 0.237995 | 1.57704 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4652.72 | 0.256811 | 314.918ms | 14795 | 2560 | 155268 | 3032.55 | 0.0268127 | 0.527269 | 1(Win) | true |
| Glaze | 3196.99 | 0.190797 | 449.516ms | 14795 | 40 | 2836.3 | 4413.4 | 0.0897971 | 0.769838 | 2(Loss) | true |
| simdjson (reflection) | 460.936 | 0.244968 | 3044.24ms | 14795 | 320 | 1.79935e+06 | 30610.8 | 0.0627347 | 5.36643 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4794.76 | 0.107244 | 298.382ms | 14795 | 80 | 796.764 | 2942.71 | 0.00552181 | 0.511495 | 1(Win) | true |
| Glaze | 3568.87 | 0.0677617 | 405.151ms | 14795 | 40 | 287.076 | 3953.53 | 0.00737793 | 0.689049 | 2(Loss) | true |
| simdjson (reflection) | 470.253 | 0.079449 | 3018.71ms | 14795 | 4890 | 2.77878e+06 | 30004.3 | 0.256924 | 5.26011 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1841.64 | 0.106837 | 168.66ms | 3223 | 40 | 127.179 | 1669 | 0.186086 | 1.32235 | 1(Win) | true |
| Jsonifier (two-stage) | 1578.47 | 0.0753207 | 200.158ms | 3223 | 80 | 172.095 | 1947.26 | 0.214584 | 1.54614 | 2(Loss) | true |
| Glaze | 1329.74 | 0.107055 | 234.971ms | 3223 | 30 | 183.707 | 2311.5 | 0.0158652 | 1.8403 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1304.63 | 0.309929 | 239.136ms | 3223 | 1280 | 68246.8 | 2355.99 | 0.212343 | 1.87523 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1300.07 | 0.155767 | 243.187ms | 3223 | 40 | 542.5 | 2364.25 | 0.0711488 | 1.88121 | 4(Tie) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2250.35 | 0.103943 | 158.346ms | 3223 | 40 | 80.625 | 1365.88 | 0.0616591 | 1.07692 | 1(Win) | true |
| Jsonifier (two-stage) | 1810.9 | 0.10889 | 190.75ms | 3223 | 40 | 136.635 | 1697.33 | 0.0623919 | 1.34515 | 2(Loss) | true |
| Glaze | 1535.29 | 0.118213 | 223.12ms | 3223 | 30 | 168.033 | 2002.03 | 0.0648918 | 1.59051 | 3(Loss) | true |
| simdjson (ondemand) | 1489.31 | 0.0669718 | 229.505ms | 3223 | 160 | 305.672 | 2063.84 | 0.418443 | 1.64014 | 4(Loss) | true |
| simdjson (reflection) | 1372.1 | 0.20567 | 269.359ms | 3223 | 30 | 636.809 | 2240.13 | 0.138576 | 1.78092 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) | 7239.14 | 0.129645 | 45.3414ms | 3223 | 160 | 48.4817 | 424.594 | 0.104621 | 0.320129 | 1(Win) | true |
| Jsonifier | 6584.49 | 0.0743142 | 49.7777ms | 3223 | 640 | 77.0193 | 466.808 | 0.279602 | 0.354199 | 2(Loss) | true |
| Glaze | 2432.54 | 0.123553 | 130.921ms | 3223 | 320 | 779.926 | 1263.57 | 0.315318 | 0.995619 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) | 8846.95 | 0.0714156 | 39.0317ms | 3223 | 640 | 39.4004 | 347.43 | 0.11814 | 0.25821 | 1(Win) | true |
| Jsonifier | 7364.01 | 0.191634 | 45.0687ms | 3223 | 160 | 102.366 | 417.394 | 0.24348 | 0.314666 | 2(Loss) | true |
| Glaze | 2577.3 | 0.129411 | 121.784ms | 3223 | 160 | 381.109 | 1192.6 | 0.238404 | 0.938074 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2539.8 | 0.112909 | 227.525ms | 5839 | 40 | 245.128 | 2192.5 | 0.0364747 | 0.962806 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 2213.44 | 0.137388 | 255.507ms | 5839 | 30 | 358.392 | 2515.77 | 0.0794355 | 1.10637 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2205.79 | 0.261439 | 256.743ms | 5839 | 30 | 1306.81 | 2524.5 | 0.117653 | 1.11008 | 2(Tie) | true |
| Jsonifier | 2084.8 | 0.0686166 | 273.944ms | 5839 | 40 | 134.359 | 2671 | 0.262631 | 1.17509 | 4(Loss) | true |
| Glaze | 1829.26 | 0.144842 | 307.139ms | 5839 | 4890 | 95065.3 | 3044.12 | 0.535749 | 1.3412 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2891.28 | 0.140792 | 214.382ms | 5839 | 30 | 220.585 | 1925.97 | 0.0554141 | 0.8441 | 1(Win) | true |
| simdjson (ondemand) | 2526.04 | 0.0580064 | 241.75ms | 5839 | 160 | 261.619 | 2204.44 | 0.17632 | 0.96794 | 2(Loss) | true |
| simdjson (reflection) | 2338.31 | 0.360631 | 268.37ms | 5839 | 640 | 47204.2 | 2381.43 | 0.355399 | 1.04656 | 3(Loss) | true |
| Jsonifier | 2320.56 | 0.0633098 | 258.506ms | 5839 | 80 | 184.639 | 2399.64 | 0.0964617 | 1.0548 | 4(Loss) | true |
| Glaze | 2065.95 | 0.0868265 | 298.666ms | 5839 | 30 | 164.309 | 2695.37 | 0.0593964 | 1.18562 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13314.7 | 0.0783096 | 52.5178ms | 6938 | 320 | 48.46 | 496.938 | 0.085597 | 0.175622 | 1(Win) | true |
| Glaze | 3901.74 | 0.0722027 | 174.035ms | 6960 | 160 | 241.395 | 1701.18 | 0.037827 | 0.624328 | 2(Loss) | true |
| simdjson (reflection) | 523.531 | 0.169628 | 1255.21ms | 6938 | 2560 | 1.17657e+06 | 12638.4 | 0.048818 | 4.71822 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15584.6 | 0.0633502 | 45.2933ms | 6938 | 640 | 46.2969 | 424.559 | 0.124239 | 0.148664 | 1(Win) | true |
| Glaze | 3828.28 | 0.286487 | 178.065ms | 6960 | 40 | 986.917 | 1733.83 | 0.323548 | 0.636354 | 2(Loss) | true |
| simdjson (reflection) | 534.179 | 0.101628 | 1257.25ms | 6938 | 4890 | 774867 | 12386.5 | 0.713095 | 4.62471 | 3(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2013.5 | 0.0876577 | 234.53ms | 4857 | 160 | 650.628 | 2300.47 | 0.212277 | 1.21487 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1632.78 | 0.181945 | 291.214ms | 4857 | 4890 | 130276 | 2836.87 | 0.289797 | 1.50044 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1632.15 | 0.230275 | 287.027ms | 4857 | 2560 | 109333 | 2837.97 | 0.228968 | 1.50077 | 2(Tie) | true |
| simdjson (reflection) | 1556.69 | 0.197368 | 305.142ms | 4857 | 30 | 1034.67 | 2975.53 | 0.00112026 | 1.57646 | 4(Loss) | true |
| simdjson (ondemand) | 1303.54 | 0.120517 | 353.693ms | 4857 | 30 | 550.179 | 3553.4 | 0.057255 | 1.88428 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2686.94 | 0.347628 | 194.702ms | 4857 | 2560 | 91937 | 1723.89 | 0.0128042 | 0.906193 | 1(Win) | true |
| Glaze | 2135.58 | 0.135918 | 241.874ms | 4857 | 30 | 260.723 | 2168.97 | 0.26349 | 1.14499 | 2(Loss) | true |
| Jsonifier (two-stage) | 2010.54 | 0.170876 | 255.713ms | 4857 | 4890 | 75785 | 2303.85 | 0.122104 | 1.21613 | 3(Loss) | true |
| simdjson (reflection) | 1773.39 | 0.0901869 | 286.394ms | 4857 | 80 | 443.922 | 2611.95 | 0.0383002 | 1.38096 | 4(Loss) | true |
| simdjson (ondemand) | 1546.44 | 0.0483837 | 322.04ms | 4857 | 80 | 168.019 | 2995.26 | 0.0763123 | 1.58605 | 5(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11986.8 | 0.0769032 | 41.5978ms | 4857 | 1280 | 113.039 | 386.424 | 0.0725279 | 0.191937 | 1(Win) | true |
| simdjson (reflection) | 8590.32 | 0.0512709 | 57.0199ms | 4857 | 640 | 48.9147 | 539.211 | 0.120402 | 0.273675 | 2(Loss) | true |
| Glaze | 3900.36 | 0.0925349 | 122.391ms | 4857 | 320 | 386.445 | 1187.58 | 0.0658283 | 0.619743 | 3(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14495.1 | 0.0831591 | 35.0421ms | 4857 | 1280 | 90.3909 | 319.556 | 0.352758 | 0.156179 | 1(Win) | true |
| simdjson (reflection) | 9324.6 | 0.197892 | 51.1699ms | 4857 | 40 | 38.6538 | 496.75 | 0.137372 | 0.250494 | 2(Loss) | true |
| Glaze | 4371.32 | 0.118097 | 110.29ms | 4857 | 320 | 501.117 | 1059.63 | 0.108941 | 0.55167 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2292.76 | 0.138914 | 284.823ms | 6701 | 80 | 1199.35 | 2787.29 | 0.273263 | 1.06912 | 1(Win) | true |
| Jsonifier (two-stage) | 2101.15 | 0.0896542 | 306.567ms | 6701 | 80 | 594.834 | 3041.46 | 0.176822 | 1.16796 | 2(Loss) | true |
| simdjson (reflection) | 2062.78 | 0.130741 | 314.825ms | 6701 | 30 | 492.171 | 3098.03 | 0.00107594 | 1.18947 | 3(Loss) | true |
| Glaze | 1837.85 | 0.107887 | 350.011ms | 6701 | 40 | 562.933 | 3477.2 | 0.180547 | 1.33647 | 4(Loss) | true |
| simdjson (ondemand) | 1745.01 | 0.128613 | 366.898ms | 6701 | 30 | 665.545 | 3662.2 | 0.194249 | 1.40804 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2833.04 | 0.0890172 | 249.415ms | 6701 | 30 | 120.961 | 2255.73 | 0.235877 | 0.863418 | 1(Win) | true |
| Jsonifier (two-stage) | 2592.07 | 0.143201 | 276.793ms | 6701 | 4890 | 60951.7 | 2465.43 | 0.152642 | 0.944219 | 2(Loss) | true |
| simdjson (reflection) | 2372.49 | 0.0582939 | 298.374ms | 6701 | 160 | 394.49 | 2693.61 | 0.0575767 | 1.03301 | 3(Loss) | true |
| Glaze | 2240.69 | 0.11109 | 302.488ms | 6701 | 40 | 401.536 | 2852.05 | 0.16917 | 1.09406 | 4(Loss) | true |
| simdjson (ondemand) | 1962.48 | 0.0358152 | 344.617ms | 6701 | 160 | 217.634 | 3256.38 | 0.868932 | 1.25036 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15813.4 | 0.0866528 | 47.4766ms | 7376 | 320 | 47.5451 | 444.831 | 0.0463444 | 0.14677 | 1(Win) | true |
| Glaze | 4003.09 | 0.0738201 | 185.623ms | 7376 | 160 | 269.229 | 1757.22 | 0.00320098 | 0.608963 | 2(Loss) | true |
| simdjson (reflection) | 512.439 | 0.0594451 | 1373.27ms | 7376 | 30 | 1997.61 | 13727.1 | 0.384854 | 4.82105 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17809.8 | 0.129591 | 42.1273ms | 7376 | 160 | 41.9173 | 394.969 | 0.00791139 | 0.129376 | 1(Win) | true |
| Glaze | 4391.16 | 0.102145 | 166.35ms | 7376 | 40 | 107.097 | 1601.92 | 0.447964 | 0.55402 | 2(Loss) | true |
| simdjson (reflection) | 525.692 | 0.177988 | 1410.79ms | 7376 | 1280 | 726059 | 13381 | 0.516281 | 4.70004 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2098.66 | 0.166187 | 81.0582ms | 1691 | 160 | 260.925 | 768.425 | 0.0308978 | 1.13696 | 1(Win) | true |
| Glaze | 1943.2 | 0.137369 | 87.7886ms | 1691 | 30 | 38.9897 | 829.9 | 0.0401494 | 1.23105 | 2(Loss) | true |
| simdjson (reflection) | 1744.6 | 0.179701 | 94.7245ms | 1691 | 80 | 220.744 | 924.375 | 0.292945 | 1.37759 | 3(Loss) | true |
| Jsonifier (two-stage) | 1534.63 | 0.104012 | 108.056ms | 1691 | 160 | 191.147 | 1050.85 | 0.0952517 | 1.57009 | 4(Loss) | true |
| simdjson (ondemand) | 1228.7 | 0.252112 | 134.334ms | 1691 | 4890 | 53542.1 | 1312.5 | 0.0235333 | 1.9711 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2638.02 | 0.152097 | 69.0671ms | 1691 | 320 | 276.643 | 611.316 | 0.00868952 | 0.892449 | 1(Win) | true |
| Glaze | 2276.81 | 0.0972843 | 79.4349ms | 1691 | 80 | 37.9848 | 708.3 | 0.0775905 | 1.0451 | 2(Loss) | true |
| Jsonifier (two-stage) | 1985.03 | 0.141411 | 90.206ms | 1691 | 160 | 211.175 | 812.413 | 0.0722632 | 1.20472 | 3(Loss) | true |
| simdjson (reflection) | 1924.82 | 0.407933 | 91.83ms | 1691 | 4890 | 57121 | 837.827 | 0.0505726 | 1.24378 | 4(Loss) | true |
| simdjson (ondemand) | 1442.24 | 0.313291 | 120.121ms | 1691 | 4890 | 60009.3 | 1118.17 | 0.115318 | 1.67434 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11622.9 | 0.479232 | 18.9714ms | 1996 | 40 | 24.6404 | 163.775 | 0.0865757 | 0.176779 | 1(Win) | true |
| simdjson (reflection) | 10335.8 | 0.125064 | 21.1542ms | 1996 | 640 | 33.9527 | 184.169 | 0.516543 | 0.203624 | 2(Loss) | true |
| Glaze | 5475.81 | 0.0770325 | 37.8946ms | 1996 | 1280 | 91.7871 | 347.626 | 0.0285337 | 0.415161 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12877.6 | 0.12674 | 17.2614ms | 1996 | 640 | 22.4626 | 147.817 | 0.104538 | 0.156685 | 1(Win) | true |
| simdjson (reflection) | 12115 | 0.062218 | 18.3891ms | 1996 | 2560 | 24.465 | 157.122 | 0.0611962 | 0.169605 | 2(Loss) | true |
| Glaze | 6429.94 | 0.0576852 | 32.5724ms | 1996 | 1280 | 37.3289 | 296.042 | 0.194378 | 0.348971 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2288.35 | 0.15888 | 92.6105ms | 2158 | 40 | 81.6692 | 899.35 | 0.109458 | 1.04932 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2282.5 | 0.0731642 | 93.7027ms | 2158 | 640 | 278.521 | 901.655 | 0.286927 | 1.05151 | 1(Tie) | true |
| Glaze | 1995.52 | 0.113534 | 103.697ms | 2158 | 40 | 54.8404 | 1031.33 | 0.339024 | 1.20719 | 3(Loss) | true |
| Jsonifier (two-stage) | 1974.58 | 0.0598445 | 108.24ms | 2158 | 320 | 124.495 | 1042.26 | 0.258519 | 1.22112 | 4(Loss) | true |
| simdjson (ondemand) | 1590.29 | 0.179593 | 132.404ms | 2158 | 80 | 432.136 | 1294.12 | 0.16835 | 1.52418 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2865.56 | 0.414013 | 79.6693ms | 2158 | 2560 | 22633.5 | 718.195 | 0.246322 | 0.824173 | 1(Win) | true |
| simdjson (reflection) | 2542.9 | 0.140605 | 88.6693ms | 2158 | 160 | 207.189 | 809.325 | 0.232676 | 0.941198 | 2(Loss) | true |
| Jsonifier (two-stage) | 2515.22 | 0.123006 | 90.5385ms | 2158 | 160 | 162.078 | 818.231 | 0.182892 | 0.949974 | 3(Loss) | true |
| Glaze | 2461.52 | 0.0711082 | 91.6422ms | 2158 | 160 | 56.5531 | 836.081 | 0.081415 | 0.972472 | 4(Loss) | true |
| simdjson (ondemand) | 1798.87 | 0.101976 | 123.557ms | 2158 | 320 | 435.56 | 1144.07 | 0.140322 | 1.34337 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17014.9 | 0.340292 | 19.0951ms | 2866 | 80 | 23.9049 | 160.637 | 0.0856698 | 0.120734 | 1(Win) | true |
| Glaze | 4467.11 | 0.464836 | 63.9802ms | 2866 | 4890 | 39555.6 | 611.857 | 0.422697 | 0.529199 | 2(Loss) | true |
| simdjson (reflection) | 580.476 | 0.129789 | 484.071ms | 2866 | 40 | 1493.89 | 4708.6 | 0.130428 | 4.23948 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18918.4 | 0.402387 | 16.8813ms | 2866 | 80 | 27.0373 | 144.475 | 0.017301 | 0.106669 | 1(Win) | true |
| Glaze | 5173.63 | 0.149751 | 55.2604ms | 2866 | 40 | 25.0359 | 528.3 | 0.15749 | 0.452669 | 2(Loss) | true |
| simdjson (reflection) | 563.006 | 0.375718 | 511.27ms | 2866 | 1280 | 425854 | 4854.71 | 0.050457 | 4.37194 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1804.78 | 0.0880866 | 234.591ms | 4390 | 160 | 668.066 | 2319.74 | 0.0973576 | 1.35543 | 1(Win) | true |
| Jsonifier (two-stage) | 1669.13 | 0.0858759 | 253.478ms | 4390 | 40 | 185.589 | 2508.28 | 0.0209263 | 1.46743 | 2(Loss) | true |
| Glaze | 1636.14 | 0.141961 | 268.591ms | 4390 | 40 | 527.823 | 2558.85 | 0.144152 | 1.49691 | 3(Loss) | true |
| simdjson (reflection) | 1384.46 | 0.0759126 | 298.846ms | 4390 | 40 | 210.794 | 3024.03 | 0.537202 | 1.77186 | 4(Loss) | true |
| simdjson (ondemand) | 1198.59 | 0.187871 | 360.431ms | 4390 | 30 | 1291.9 | 3492.97 | 0.447463 | 2.0492 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2046.68 | 0.118704 | 226.627ms | 4390 | 40 | 235.84 | 2045.58 | 0.00936894 | 1.19439 | 1(Win) | true |
| Jsonifier (two-stage) | 1805.22 | 0.195523 | 251.642ms | 4390 | 4890 | 100549 | 2319.19 | 0.273367 | 1.35507 | 2(Loss) | true |
| Glaze | 1774.72 | 0.253338 | 255.075ms | 4390 | 1280 | 45717.6 | 2359.04 | 0.298651 | 1.37879 | 3(Loss) | true |
| simdjson (reflection) | 1478.62 | 0.0687298 | 297.148ms | 4390 | 40 | 151.485 | 2831.45 | 0.139699 | 1.65683 | 4(Loss) | true |
| simdjson (ondemand) | 1285.27 | 0.114639 | 382.275ms | 4390 | 40 | 557.785 | 3257.4 | 0.299951 | 1.90986 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12389.5 | 0.0775926 | 36.2565ms | 4390 | 320 | 21.9996 | 337.919 | 0.220583 | 0.183547 | 1(Win) | true |
| simdjson (reflection) | 10376.8 | 0.154882 | 42.7741ms | 4390 | 80 | 31.2391 | 403.462 | 0.0340916 | 0.222295 | 2(Loss) | true |
| Glaze | 3626.83 | 0.103148 | 118.599ms | 4390 | 80 | 113.42 | 1154.35 | 0.0129926 | 0.666629 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13320.9 | 0.06151 | 34.3701ms | 4390 | 640 | 23.9185 | 314.291 | 0.127109 | 0.16988 | 1(Win) | true |
| simdjson (reflection) | 11050.9 | 0.123441 | 52.1349ms | 4390 | 80 | 17.4962 | 378.85 | 0.0527635 | 0.208383 | 2(Loss) | true |
| Glaze | 4012.84 | 0.0632861 | 107.587ms | 4390 | 320 | 139.506 | 1043.31 | 0.0667501 | 0.600686 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3076.32 | 0.0421186 | 302.076ms | 9378 | 80 | 119.949 | 2907.22 | 0.39107 | 0.797248 | 1(Win) | true |
| Jsonifier | 3034.79 | 0.0598254 | 301.127ms | 9378 | 80 | 248.671 | 2947.01 | 0.155058 | 0.808328 | 2(Loss) | true |
| simdjson (reflection) | 2782.25 | 0.073659 | 327.343ms | 9378 | 30 | 168.19 | 3214.5 | 0.0538933 | 0.882004 | 3(Loss) | true |
| Glaze | 2548.4 | 0.27439 | 356.623ms | 9378 | 1280 | 118695 | 3509.49 | 0.0775064 | 0.96394 | 4(Loss) | true |
| simdjson (ondemand) | 2344.68 | 0.10813 | 389.732ms | 9378 | 80 | 1360.93 | 3814.4 | 0.231478 | 1.04822 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 3258.01 | 0.134652 | 297.804ms | 9378 | 30 | 409.886 | 2745.1 | 0.0704782 | 0.752243 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3250.7 | 0.0524048 | 297.371ms | 9378 | 80 | 166.303 | 2751.28 | 0.213082 | 0.754096 | 1(Tie) | true |
| simdjson (reflection) | 2910.48 | 0.387892 | 330.705ms | 9378 | 1280 | 181854 | 3072.88 | 0.117194 | 0.842974 | 3(Loss) | true |
| Glaze | 2722.26 | 0.232762 | 345.371ms | 9378 | 2560 | 149702 | 3285.35 | 0.172356 | 0.901866 | 4(Loss) | true |
| simdjson (ondemand) | 2410.45 | 0.145647 | 390.839ms | 9378 | 30 | 876.092 | 3710.33 | 0.062927 | 1.01924 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27046.4 | 0.108835 | 43.4133ms | 11521 | 160 | 31.2766 | 406.238 | 0.0307796 | 0.0852693 | 1(Win) | true |
| Glaze | 5149.29 | 0.174495 | 222.082ms | 11521 | 4890 | 67789.2 | 2133.75 | 0.301694 | 0.474641 | 2(Loss) | true |
| simdjson (reflection) | 548.601 | 0.11999 | 2036.84ms | 11521 | 2560 | 1.47841e+06 | 20027.8 | 0.0491321 | 4.50667 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 28767.5 | 0.207394 | 40.9471ms | 11521 | 30 | 18.823 | 381.933 | 0 | 0.0796603 | 1(Win) | true |
| Glaze | 5963.08 | 0.0886257 | 187.501ms | 11521 | 40 | 106.664 | 1842.55 | 0.121964 | 0.408695 | 2(Loss) | true |
| simdjson (reflection) | 555.214 | 0.0934832 | 2065.01ms | 11521 | 30 | 10267.1 | 19789.3 | 0.240628 | 4.45301 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2462.93 | 0.0454761 | 185.721ms | 4669 | 160 | 108.151 | 1807.89 | 0.0670223 | 0.98988 | 1(Win) | true |
| Jsonifier (two-stage) | 1952.02 | 0.206229 | 230.483ms | 4669 | 2560 | 56652.5 | 2281.07 | 0.0125368 | 1.25304 | 2(Loss) | true |
| Glaze | 1586.91 | 0.105049 | 286.608ms | 4669 | 30 | 260.645 | 2805.9 | 0.013066 | 1.54452 | 3(Loss) | true |
| simdjson (reflection) | 1525.2 | 0.132852 | 296.447ms | 4669 | 30 | 451.289 | 2919.43 | 0.0547751 | 1.60729 | 4(Loss) | true |
| simdjson (ondemand) | 1029.55 | 0.153215 | 433.019ms | 4669 | 30 | 1317.27 | 4324.9 | 0.206898 | 2.38949 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2567.54 | 0.0893166 | 174.335ms | 4669 | 30 | 71.9782 | 1734.23 | 0.09793 | 0.947783 | 1(Win) | true |
| Jsonifier (two-stage) | 2096.88 | 0.206338 | 218.605ms | 4669 | 4890 | 93878.3 | 2123.49 | 0.403222 | 1.16524 | 2(Loss) | true |
| Glaze | 1729.44 | 0.071428 | 263.676ms | 4669 | 80 | 270.559 | 2574.65 | 0.138073 | 1.41616 | 3(Loss) | true |
| simdjson (reflection) | 1589.74 | 0.150886 | 293.008ms | 4669 | 30 | 535.817 | 2800.9 | 0.0237962 | 1.54176 | 4(Loss) | true |
| simdjson (ondemand) | 1123.37 | 0.308601 | 410.414ms | 4669 | 640 | 95758.9 | 3963.72 | 0.167342 | 2.18863 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11526.2 | 0.192007 | 41.5729ms | 4669 | 80 | 44.015 | 386.312 | 0.067904 | 0.199676 | 1(Win) | true |
| simdjson (reflection) | 8435.35 | 0.127294 | 55.9105ms | 4669 | 80 | 36.1201 | 527.862 | 0.29212 | 0.278277 | 2(Loss) | true |
| Glaze | 1968.46 | 0.223676 | 230.576ms | 4669 | 2560 | 65535.3 | 2262.03 | 0.0377466 | 1.24239 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13487.4 | 0.185078 | 38.6849ms | 4669 | 80 | 29.8669 | 330.137 | 0.193475 | 0.168711 | 1(Win) | true |
| simdjson (reflection) | 8899.01 | 0.0523574 | 52.1688ms | 4669 | 640 | 43.9239 | 500.359 | 0.190852 | 0.262124 | 2(Loss) | true |
| Glaze | 2083.89 | 0.215538 | 217.143ms | 4669 | 2560 | 54298.4 | 2136.73 | 0.0583933 | 1.17287 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3034.47 | 0.0658658 | 249.831ms | 7932 | 80 | 215.68 | 2492.88 | 0.224139 | 0.806795 | 1(Win) | true |
| Jsonifier (two-stage) | 2912.04 | 0.0468021 | 262.106ms | 7932 | 160 | 236.495 | 2597.68 | 0.183432 | 0.840864 | 2(Loss) | true |
| simdjson (reflection) | 2418.8 | 0.112947 | 320.182ms | 7932 | 30 | 374.317 | 3127.4 | 0.159622 | 1.01438 | 3(Loss) | true |
| Glaze | 1991.88 | 0.102108 | 379.664ms | 7932 | 30 | 451.114 | 3797.7 | 0.0526912 | 1.23366 | 4(Loss) | true |
| simdjson (ondemand) | 1696.74 | 0.0750582 | 459.96ms | 7932 | 160 | 1791.63 | 4458.27 | 0.022856 | 1.45034 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3263.04 | 0.111041 | 240.366ms | 7932 | 40 | 265.064 | 2318.25 | 0.190881 | 0.749149 | 1(Win) | true |
| Jsonifier (two-stage) | 3127.25 | 0.0613017 | 251.678ms | 7932 | 80 | 175.904 | 2418.91 | 0.0118841 | 0.782864 | 2(Loss) | true |
| simdjson (reflection) | 2476.71 | 0.140127 | 314.972ms | 7932 | 30 | 549.513 | 3054.27 | 0.0862926 | 0.990452 | 3(Loss) | true |
| Glaze | 2205.74 | 0.0351814 | 366.655ms | 7932 | 160 | 232.918 | 3429.48 | 0.0602862 | 1.11329 | 4(Loss) | true |
| simdjson (ondemand) | 1796.27 | 0.143421 | 427.066ms | 7932 | 4890 | 178384 | 4211.25 | 0.834574 | 1.36932 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18438.8 | 0.0662403 | 50.4159ms | 9249 | 640 | 64.2613 | 478.369 | 0.0333275 | 0.126357 | 1(Win) | true |
| Glaze | 3163.21 | 0.120433 | 276.61ms | 9249 | 80 | 902.227 | 2788.47 | 0.419609 | 0.774666 | 2(Loss) | true |
| simdjson (reflection) | 486.78 | 0.0565326 | 1733.56ms | 9249 | 40 | 4197.41 | 18120.2 | 0.280756 | 5.07743 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 22914.4 | 0.240861 | 41.1798ms | 9249 | 30 | 25.7885 | 384.933 | 0.0953454 | 0.100353 | 1(Win) | true |
| Glaze | 3558.32 | 0.230014 | 252.093ms | 9249 | 2560 | 83224.1 | 2478.85 | 0.0272072 | 0.688081 | 2(Loss) | true |
| simdjson (reflection) | 506.487 | 0.327774 | 1752.01ms | 9249 | 4890 | 1.59335e+07 | 17415.1 | 0.157925 | 4.8804 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 764.8 | 0.116249 | 583.232ms | 4604 | 30 | 1336.21 | 5741 | 0.104039 | 3.22138 | 1(Win) | true |
| Jsonifier (two-stage) | 718.706 | 0.135464 | 622.805ms | 4604 | 30 | 2054.65 | 6109.2 | 0.010368 | 3.42845 | 2(Loss) | true |
| simdjson (reflection) | 649.513 | 0.15261 | 696.816ms | 4604 | 2560 | 272460 | 6760.01 | 0.0536298 | 3.79629 | 3(Loss) | true |
| Glaze | 626.927 | 0.0892554 | 724.073ms | 4604 | 40 | 1563.02 | 7003.55 | 0.0915363 | 3.93303 | 4(Loss) | true |
| simdjson (ondemand) | 490.892 | 0.215227 | 904.188ms | 4604 | 1280 | 474353 | 8944.36 | 0.344011 | 5.0275 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 908.299 | 0.14765 | 569.756ms | 4604 | 30 | 1528.28 | 4834 | 0.0137893 | 2.70956 | 1(Win) | true |
| Jsonifier (two-stage) | 834.752 | 0.164365 | 611.423ms | 4604 | 4890 | 365497 | 5259.91 | 0.263737 | 2.9497 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 694.893 | 0.242347 | 716.127ms | 4604 | 40 | 9379.33 | 6318.55 | 0.911661 | 3.54704 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 693.798 | 0.0956257 | 720.278ms | 4604 | 40 | 1464.92 | 6328.52 | 1.17342 | 3.55239 | 3(Tie) | true |
| simdjson (ondemand) | 511.977 | 0.176455 | 951.919ms | 4604 | 40 | 9160 | 8576 | 0.382548 | 4.81895 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2453.76 | 0.0761352 | 196.619ms | 4918 | 40 | 84.7122 | 1911.42 | 0.183008 | 0.99454 | 1(Win) | true |
| simdjson (reflection) | 1417.23 | 0.033999 | 335.991ms | 4918 | 80 | 101.278 | 3309.39 | 0.0487013 | 1.73236 | 2(Loss) | true |
| Glaze | 1036.35 | 0.119726 | 434.246ms | 4604 | 40 | 1029.19 | 4236.7 | 0.329358 | 2.37338 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2516.27 | 0.0470783 | 191.183ms | 4918 | 160 | 123.204 | 1863.94 | 0.0536787 | 0.96956 | 1(Win) | true |
| simdjson (reflection) | 1452.57 | 0.0640025 | 328.241ms | 4918 | 30 | 128.12 | 3228.87 | 0.132316 | 1.68945 | 2(Loss) | true |
| Glaze | 1078.81 | 0.0414108 | 416.289ms | 4604 | 160 | 454.496 | 4069.97 | 0.136638 | 2.27909 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2449.83 | 0.0822739 | 723.256ms | 18245 | 40 | 1365.84 | 7102.45 | 0.26422 | 1.00683 | 1(Win) | true |
| simdjson (reflection) | 2240.95 | 0.1377 | 795.505ms | 18245 | 40 | 4572.46 | 7764.48 | 0.677862 | 1.10088 | 2(Loss) | true |
| Jsonifier | 2136.43 | 0.375155 | 826.341ms | 18245 | 320 | 298733 | 8144.34 | 0.00425927 | 1.15482 | 3(Loss) | true |
| simdjson (ondemand) | 1759.17 | 0.110017 | 1009.54ms | 18245 | 2560 | 303131 | 9890.92 | 0.191573 | 1.40344 | 4(Loss) | true |
| Glaze | 1705.22 | 0.107335 | 1028.05ms | 18245 | 4890 | 586565 | 10203.8 | 0.394454 | 1.44797 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2809.67 | 0.0660087 | 719.164ms | 18245 | 40 | 668.404 | 6192.82 | 0.295301 | 0.877114 | 1(Win) | true |
| Jsonifier | 2607.03 | 0.118114 | 750.186ms | 18245 | 4890 | 303887 | 6674.18 | 0.575163 | 0.94557 | 2(Loss) | true |
| simdjson (reflection) | 2478.61 | 0.183168 | 823.614ms | 18245 | 640 | 105816 | 7019.98 | 0.0228314 | 0.994933 | 3(Loss) | true |
| Glaze | 1890.68 | 0.325471 | 1018.82ms | 18245 | 320 | 287096 | 9202.94 | 0.470418 | 1.30559 | 4(Loss) | true |
| simdjson (ondemand) | 1850.53 | 0.113504 | 1044.63ms | 18245 | 80 | 9111.89 | 9402.59 | 0.359904 | 1.33395 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10634.7 | 0.216039 | 220.656ms | 24893 | 30 | 697.734 | 2232.3 | 0.436426 | 0.22985 | 1(Win) | true |
| Glaze | 3455.39 | 0.238598 | 716.092ms | 24579 | 1280 | 335335 | 6783.72 | 0.332937 | 0.713555 | 2(Loss) | true |
| simdjson (reflection) | 519.991 | 0.344926 | 4527.75ms | 24893 | 160 | 3.96766e+06 | 45654.3 | 0.0489719 | 4.75736 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11354.1 | 0.0847136 | 220.781ms | 24893 | 30 | 94.1195 | 2090.87 | 0.0526375 | 0.215122 | 1(Win) | true |
| Glaze | 3904.7 | 0.200558 | 623.64ms | 24579 | 1280 | 185542 | 6003.12 | 0.0231704 | 0.63117 | 2(Loss) | true |
| simdjson (reflection) | 530.643 | 0.182025 | 4556.87ms | 24893 | 640 | 4.24418e+06 | 44737.8 | 0.39937 | 4.6619 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 845.651 | 0.0975955 | 523.049ms | 4604 | 80 | 2054.18 | 5192.11 | 0.281747 | 2.91158 | 1(Win) | true |
| Jsonifier (two-stage) | 749.841 | 0.155905 | 589.984ms | 4604 | 30 | 2500.19 | 5855.53 | 0.103713 | 3.28611 | 2(Loss) | true |
| Glaze | 640.531 | 0.122825 | 697.285ms | 4604 | 4890 | 346635 | 6854.81 | 0.0656813 | 3.84942 | 3(Loss) | true |
| simdjson (reflection) | 626.277 | 0.196111 | 701.595ms | 4604 | 40 | 7561.43 | 7010.82 | 0.167673 | 3.93713 | 4(Loss) | true |
| simdjson (ondemand) | 500.734 | 0.267876 | 874.025ms | 4604 | 1280 | 706214 | 8768.57 | 0.102298 | 4.92854 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1027.89 | 0.356481 | 511.376ms | 4604 | 640 | 148398 | 4271.57 | 0.110785 | 2.39292 | 1(Win) | true |
| Jsonifier (two-stage) | 887.587 | 0.0748037 | 609.309ms | 4604 | 30 | 410.786 | 4946.8 | 0.0195451 | 2.77316 | 2(Loss) | true |
| Glaze | 736.395 | 0.418351 | 687.88ms | 4604 | 320 | 199104 | 5962.44 | 0.445079 | 3.34644 | 3(Loss) | true |
| simdjson (reflection) | 698.882 | 0.208671 | 714.481ms | 4604 | 80 | 13749.2 | 6282.49 | 0.0328186 | 3.52691 | 4(Loss) | true |
| simdjson (ondemand) | 543.988 | 0.120549 | 901.067ms | 4604 | 2560 | 242358 | 8071.35 | 0.232969 | 4.53465 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2463.07 | 0.033654 | 195.094ms | 4918 | 160 | 65.7082 | 1904.2 | 0.0676594 | 0.990573 | 1(Win) | true |
| simdjson (reflection) | 1429.66 | 0.242434 | 338.883ms | 4918 | 2560 | 161935 | 3280.63 | 0.452187 | 1.71722 | 2(Loss) | true |
| Glaze | 1041.42 | 0.0785094 | 437.993ms | 4604 | 30 | 328.685 | 4216.07 | 0.0640818 | 2.3613 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2503.47 | 0.0763377 | 191.597ms | 4918 | 30 | 61.3609 | 1873.47 | 0.0533485 | 0.973797 | 1(Win) | true |
| simdjson (reflection) | 1450.61 | 0.0543786 | 333.821ms | 4918 | 30 | 92.7368 | 3233.23 | 0.261515 | 1.69243 | 2(Loss) | true |
| Glaze | 1057.36 | 0.0488522 | 420.212ms | 4604 | 80 | 329.215 | 4152.51 | 0.247752 | 2.32526 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2532.2 | 0.0922441 | 700.659ms | 18245 | 30 | 1205.28 | 6871.4 | 0.0976008 | 0.973821 | 1(Win) | true |
| Jsonifier (two-stage) | 2450.5 | 0.301312 | 693.473ms | 18245 | 1280 | 585900 | 7100.51 | 1.07074 | 1.00621 | 2(Loss) | true |
| simdjson (reflection) | 2207.29 | 0.171363 | 797.962ms | 18245 | 4890 | 892305 | 7882.87 | 0.417474 | 1.11768 | 3(Loss) | true |
| simdjson (ondemand) | 1838.12 | 0.159017 | 963.116ms | 18245 | 2560 | 580057 | 9466.1 | 0.00327226 | 1.34303 | 4(Loss) | true |
| Glaze | 1806.95 | 0.185338 | 975.788ms | 18245 | 1280 | 407694 | 9629.39 | 0.0487365 | 1.36622 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2937.35 | 0.0991928 | 686.703ms | 18245 | 30 | 1035.76 | 5923.63 | 0.264339 | 0.838875 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2929.44 | 0.155589 | 683.824ms | 18245 | 2560 | 218635 | 5939.63 | 0.0613841 | 0.841026 | 1(Tie) | true |
| simdjson (reflection) | 2389.09 | 0.402353 | 817.31ms | 18245 | 320 | 274781 | 7283.01 | 0.141023 | 1.03237 | 3(Loss) | true |
| Glaze | 1975.37 | 0.0503049 | 976.008ms | 18245 | 40 | 785.362 | 8808.35 | 0.34751 | 1.2493 | 4(Loss) | true |
| simdjson (ondemand) | 1912.51 | 0.197824 | 1013.15ms | 18245 | 640 | 207309 | 9097.89 | 0.0148065 | 1.29061 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11068.2 | 0.0347837 | 220.541ms | 24893 | 160 | 89.0581 | 2144.87 | 0.0177781 | 0.220822 | 1(Win) | true |
| Glaze | 3503.74 | 0.102616 | 683.267ms | 24579 | 30 | 1413.89 | 6690.1 | 0.00348762 | 0.703654 | 2(Loss) | true |
| simdjson (reflection) | 534.223 | 0.0468551 | 4549.38ms | 24893 | 4890 | 2.11998e+06 | 44438 | 0.0411178 | 4.63139 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11209.5 | 0.0979549 | 215.246ms | 24893 | 30 | 129.109 | 2117.83 | 0.506209 | 0.217942 | 1(Win) | true |
| Glaze | 3844.85 | 0.0530545 | 615.435ms | 24579 | 80 | 836.958 | 6096.56 | 0.244793 | 0.641072 | 2(Loss) | true |
| simdjson (reflection) | 522.915 | 0.0666372 | 4532.03ms | 24893 | 4890 | 4.47543e+06 | 45399 | 0.140099 | 4.73155 | 3(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1840.62 | 0.135021 | 272.451ms | 5094 | 30 | 380.989 | 2639.33 | 0.151783 | 1.33062 | 1(Win) | true |
| Jsonifier (two-stage) | 1568.86 | 0.442062 | 321.194ms | 5094 | 640 | 119921 | 3096.53 | 0.928985 | 1.56364 | 2(Loss) | true |
| simdjson (reflection) | 1304.99 | 0.0984505 | 376.777ms | 5094 | 80 | 1074.56 | 3722.65 | 0.018129 | 1.88319 | 3(Loss) | true |
| Glaze | 1193.37 | 0.11732 | 415.211ms | 5094 | 30 | 684.282 | 4070.83 | 0.008189 | 2.06131 | 4(Loss) | true |
| simdjson (ondemand) | 1186.37 | 0.175529 | 410.259ms | 5094 | 2560 | 132255 | 4094.84 | 0.0201227 | 2.07266 | 5(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2249.19 | 0.0500075 | 266.583ms | 5094 | 160 | 186.662 | 2159.89 | 0.0274822 | 1.08708 | 1(Win) | true |
| Jsonifier (two-stage) | 1887.63 | 0.0516773 | 309.789ms | 5094 | 80 | 141.506 | 2573.61 | 0.213735 | 1.29737 | 2(Loss) | true |
| simdjson (ondemand) | 1505.87 | 0.123103 | 379.285ms | 5094 | 40 | 630.869 | 3226.05 | 0.0563441 | 1.62971 | 3(Loss) | true |
| simdjson (reflection) | 1471.32 | 0.134591 | 383.865ms | 5094 | 4890 | 96570 | 3301.81 | 0.161296 | 1.66872 | 4(Loss) | true |
| Glaze | 1406.26 | 0.0647498 | 399.457ms | 5094 | 80 | 400.273 | 3454.57 | 0.0246111 | 1.74683 | 5(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14180.9 | 0.064042 | 37.2498ms | 5094 | 640 | 30.805 | 342.575 | 0.0382981 | 0.160933 | 1(Win) | true |
| simdjson (reflection) | 10724.1 | 0.24709 | 47.2203ms | 5094 | 30 | 37.5862 | 453 | 0.0808764 | 0.216405 | 2(Loss) | true |
| Glaze | 3580.08 | 0.0747146 | 163.324ms | 5094 | 320 | 328.923 | 1356.96 | 0.18758 | 0.677419 | 3(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16280.2 | 0.290823 | 32.8558ms | 5094 | 30 | 22.5931 | 298.4 | 0.122727 | 0.138457 | 1(Win) | true |
| simdjson (reflection) | 11538.9 | 0.118347 | 45.1842ms | 5094 | 80 | 19.8606 | 421.012 | 0.157607 | 0.19988 | 2(Loss) | true |
| Glaze | 4061.84 | 0.0582605 | 123.964ms | 5094 | 160 | 77.6854 | 1196.01 | 0.016725 | 0.595527 | 3(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2480.43 | 0.0560974 | 313.095ms | 8051 | 40 | 120.613 | 3095.45 | 0.122372 | 0.989327 | 1(Win) | true |
| Jsonifier (two-stage) | 2311.24 | 0.119265 | 339.531ms | 8051 | 30 | 470.93 | 3322.03 | 0.18396 | 1.06236 | 2(Loss) | true |
| simdjson (reflection) | 2005.18 | 0.106539 | 384.617ms | 8051 | 30 | 499.266 | 3829.1 | 0.0174136 | 1.22555 | 3(Loss) | true |
| simdjson (ondemand) | 1805.51 | 0.122939 | 429.706ms | 8051 | 80 | 2186.61 | 4252.55 | 0.250476 | 1.36192 | 4(Loss) | true |
| Glaze | 1586.68 | 0.173627 | 497.936ms | 8051 | 40 | 2823.69 | 4839.05 | 0.0808733 | 1.55164 | 5(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2832.45 | 0.0438694 | 318.392ms | 8051 | 80 | 113.133 | 2710.74 | 0.106634 | 0.865313 | 1(Win) | true |
| Jsonifier (two-stage) | 2666.65 | 0.352242 | 330.835ms | 8051 | 640 | 65830.7 | 2879.28 | 0.507135 | 0.918895 | 2(Loss) | true |
| simdjson (reflection) | 2272.58 | 0.223368 | 412.062ms | 8051 | 2560 | 145795 | 3378.55 | 0.570818 | 1.08065 | 3(Loss) | true |
| simdjson (ondemand) | 2222.64 | 0.0711636 | 402.535ms | 8051 | 80 | 483.467 | 3454.46 | 0.326406 | 1.10522 | 4(Loss) | true |
| Glaze | 1852.66 | 0.0540958 | 470.233ms | 8051 | 40 | 201.046 | 4144.32 | 0.106257 | 1.32744 | 5(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 22205.1 | 0.195181 | 43.071ms | 9255 | 80 | 48.1517 | 397.488 | 0.22278 | 0.103548 | 1(Win) | true |
| Glaze | 4055.56 | 0.200932 | 228.294ms | 9255 | 30 | 573.678 | 2176.33 | 0.00306335 | 0.603058 | 2(Loss) | true |
| simdjson (reflection) | 536.062 | 0.212278 | 1656.66ms | 9255 | 1280 | 1.56367e+06 | 16465 | 0.16749 | 4.61084 | 3(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25934.8 | 0.121156 | 37.2851ms | 9255 | 160 | 27.2019 | 340.325 | 0.542856 | 0.0878316 | 1(Win) | true |
| Glaze | 4634.59 | 0.0365014 | 194.568ms | 9255 | 160 | 77.316 | 1904.43 | 0.0226394 | 0.526226 | 2(Loss) | true |
| simdjson (reflection) | 528.607 | 0.373513 | 1676.5ms | 9255 | 320 | 1.24465e+06 | 16697.2 | 0.983071 | 4.676 | 3(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 6764.62 | 0.0770155 | 44.3463ms | 2889 | 320 | 31.4858 | 407.291 | 0.382928 | 0.34194 | 1(Win) | true |
| Jsonifier | 6626.18 | 0.115973 | 44.1826ms | 2889 | 160 | 37.205 | 415.8 | 0.0421053 | 0.348483 | 2(Loss) | true |
| simdjson (ondemand) | 6477.66 | 0.220706 | 45.9802ms | 2889 | 30 | 26.4368 | 425.333 | 0.0626566 | 0.35874 | 3(Loss) | true |
| simdjson (reflection) | 6150.97 | 0.0566274 | 47.6197ms | 2889 | 640 | 41.1757 | 447.923 | 0.217796 | 0.378274 | 4(Loss) | true |
| Glaze | 3015.75 | 0.0370054 | 95.0027ms | 2889 | 640 | 73.1498 | 913.591 | 0.444244 | 0.796189 | 5(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 7142.82 | 0.177001 | 41.7808ms | 2889 | 80 | 37.2905 | 385.725 | 0.0194401 | 0.321149 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 7115.33 | 0.0885019 | 41.8423ms | 2889 | 320 | 37.5803 | 387.216 | 0.0314648 | 0.322956 | 1(Tie) | true |
| simdjson (ondemand) | 6560.11 | 0.161538 | 45.7936ms | 2889 | 80 | 36.8226 | 419.988 | 0.0862377 | 0.352977 | 3(Loss) | true |
| simdjson (reflection) | 6414.8 | 0.0539917 | 45.873ms | 2889 | 640 | 34.4163 | 429.502 | 0.0673472 | 0.361286 | 4(Loss) | true |
| Glaze | 3106.77 | 0.0708496 | 94.3295ms | 2889 | 160 | 63.1642 | 886.825 | 0.0564127 | 0.772687 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 7560.3 | 0.0993717 | 51.2606ms | 3808 | 160 | 36.4553 | 480.35 | 0.0520183 | 0.308794 | 1(Win) | true |
| Jsonifier (two-stage) | 7386.56 | 0.0528165 | 52.9028ms | 3808 | 640 | 43.1548 | 491.648 | 0.136154 | 0.31686 | 2(Loss) | true |
| simdjson (reflection) | 7248.51 | 0.131398 | 52.8465ms | 3808 | 80 | 34.6707 | 501.012 | 0.2025 | 0.323431 | 3(Loss) | true |
| Jsonifier | 7033.64 | 0.0766451 | 53.8086ms | 3808 | 640 | 100.226 | 516.317 | 0.0638129 | 0.332127 | 4(Loss) | true |
| Glaze | 3599.15 | 0.0764939 | 104.183ms | 3808 | 80 | 47.6581 | 1009.01 | 0.0781076 | 0.670286 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 7579.04 | 0.098992 | 51.3238ms | 3808 | 160 | 35.9986 | 479.163 | 0.192673 | 0.308032 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 7562.07 | 0.127635 | 50.3741ms | 3808 | 80 | 30.0568 | 480.238 | 0.142954 | 0.308686 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 7536.96 | 0.149669 | 51.2448ms | 3808 | 80 | 41.6062 | 481.837 | 0.492726 | 0.309687 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 7527.59 | 0.0624596 | 51.0316ms | 3808 | 320 | 29.0556 | 482.438 | 0.0970685 | 0.309943 | 3(Tie) | true |
| Glaze | 3642.45 | 0.0509589 | 102.567ms | 3808 | 160 | 41.3015 | 997.019 | 0.0757936 | 0.661455 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2343.87 | 0.0665364 | 120.117ms | 2889 | 160 | 97.8736 | 1175.47 | 0.00638081 | 1.03106 | 1(Win) | true |
| simdjson (reflection) | 1950.36 | 0.10463 | 149.876ms | 2889 | 160 | 349.539 | 1412.64 | 0.206155 | 1.24539 | 2(Loss) | true |
| Glaze | 1889.17 | 0.0438841 | 150.75ms | 2889 | 160 | 65.5371 | 1458.4 | 0.187198 | 1.28523 | 3(Loss) | true |
| Jsonifier (two-stage) | 1736.75 | 0.0741086 | 160.998ms | 2889 | 160 | 221.144 | 1586.39 | 0.0803067 | 1.40065 | 4(Loss) | true |
| simdjson (ondemand) | 1123.16 | 0.0546786 | 251.325ms | 2889 | 160 | 287.852 | 2453.06 | 0.0094279 | 2.18007 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2630.81 | 0.0343532 | 116.719ms | 2889 | 640 | 82.8377 | 1047.27 | 0.142876 | 0.914169 | 1(Win) | true |
| Glaze | 2074.28 | 0.054196 | 141.604ms | 2889 | 80 | 41.4557 | 1328.25 | 0.0752304 | 1.16847 | 2(Loss) | true |
| simdjson (reflection) | 2041.52 | 0.131218 | 141.953ms | 2889 | 160 | 501.757 | 1349.56 | 0.16552 | 1.18771 | 3(Loss) | true |
| Jsonifier (two-stage) | 1899.23 | 0.0899292 | 152.555ms | 2889 | 160 | 272.309 | 1450.67 | 0.120779 | 1.27881 | 4(Loss) | true |
| simdjson (ondemand) | 1150.32 | 0.0979282 | 244.813ms | 2889 | 80 | 440.111 | 2395.12 | 0.030279 | 2.12716 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11388.9 | 0.226955 | 27.6338ms | 2963 | 80 | 25.3669 | 248.113 | 0.19687 | 0.19444 | 1(Win) | true |
| simdjson (reflection) | 8707.97 | 0.344541 | 37.4311ms | 2963 | 40 | 50 | 324.5 | 0.102617 | 0.260133 | 2(Loss) | true |
| Glaze | 5090.3 | 0.119783 | 58.6779ms | 2963 | 320 | 141.487 | 555.122 | 0.0715445 | 0.463005 | 3(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13654.2 | 0.297882 | 23.3607ms | 2963 | 80 | 30.4025 | 206.95 | 0.0482975 | 0.157699 | 1(Win) | true |
| simdjson (reflection) | 10249.7 | 0.0949744 | 30.485ms | 2963 | 640 | 43.8766 | 275.689 | 0.184537 | 0.217663 | 2(Loss) | true |
| Glaze | 5386.03 | 0.0704439 | 54.9338ms | 2963 | 640 | 87.4164 | 524.642 | 0.0324731 | 0.43531 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2536.62 | 0.0479156 | 148.064ms | 3808 | 320 | 150.587 | 1431.67 | 0.010258 | 0.957205 | 1(Win) | true |
| simdjson (reflection) | 2374.21 | 0.267222 | 155.33ms | 3808 | 30 | 501.214 | 1529.6 | 0.0850618 | 1.0237 | 2(Loss) | true |
| Jsonifier (two-stage) | 2172.77 | 0.12722 | 172.043ms | 3808 | 80 | 361.714 | 1671.41 | 0.0501324 | 1.12092 | 3(Loss) | true |
| Glaze | 2047.89 | 0.0856422 | 180.517ms | 3808 | 30 | 69.1954 | 1773.33 | 0.0526593 | 1.19029 | 4(Loss) | true |
| simdjson (ondemand) | 1423.19 | 0.14109 | 258.251ms | 3808 | 80 | 1036.94 | 2551.72 | 0.6966 | 1.72183 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2790.63 | 0.100304 | 139.541ms | 3808 | 80 | 136.306 | 1301.35 | 0.0269024 | 0.867788 | 1(Win) | true |
| simdjson (reflection) | 2546.4 | 0.106679 | 148.118ms | 3808 | 160 | 370.355 | 1426.17 | 0.154937 | 0.953588 | 2(Loss) | true |
| Jsonifier (two-stage) | 2361.75 | 0.138514 | 162.88ms | 3808 | 30 | 136.092 | 1537.67 | 0 | 1.02917 | 3(Loss) | true |
| Glaze | 2131.58 | 0.0649235 | 176.95ms | 3808 | 80 | 97.8783 | 1703.71 | 0.227659 | 1.14184 | 4(Loss) | true |
| simdjson (ondemand) | 1462.14 | 0.30129 | 255.636ms | 3808 | 2560 | 143360 | 2483.75 | 0.0592953 | 1.67407 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16353.3 | 0.255084 | 27.5932ms | 4300 | 160 | 65.4653 | 250.762 | 0.0548027 | 0.135148 | 1(Win) | true |
| Glaze | 3718.99 | 0.036678 | 113.034ms | 4300 | 640 | 104.684 | 1102.66 | 0.00637701 | 0.648792 | 2(Loss) | true |
| simdjson (reflection) | 588.451 | 0.0942238 | 707.84ms | 4300 | 30 | 1293.48 | 6968.8 | 0.147541 | 4.18961 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17267.4 | 0.351499 | 26.2004ms | 4300 | 80 | 55.7467 | 237.488 | 0.0684715 | 0.126503 | 1(Win) | true |
| Glaze | 4516.78 | 0.0323232 | 94.937ms | 4300 | 640 | 55.1174 | 907.903 | 0.219461 | 0.531771 | 2(Loss) | true |
| simdjson (reflection) | 580.628 | 0.122706 | 712.949ms | 4300 | 30 | 2253.18 | 7062.7 | 0.0854983 | 4.24746 | 3(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25620.6 | 0.0865051 | 1730.74ms | 466906 | 4890 | 1.10529e+06 | 17379.6 | 0.112085 | 0.0964659 | 1(Win) | true |
| simdjson (ondemand) | 15257.5 | 0.084709 | 2921.48ms | 466906 | 4890 | 2.98853e+06 | 29184 | 0.182024 | 0.162106 | 2(Loss) | true |
| Glaze | 2478.41 | 0.0500283 | 9378.16ms | 466906 | 2560 | 2.06815e+07 | 179662 | 0.167759 | 0.998786 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25889.9 | 0.221978 | 1725.59ms | 466906 | 1280 | 1.86565e+06 | 17198.9 | 0.680304 | 0.0954745 | 1(Win) | true |
| simdjson (ondemand) | 17212.7 | 0.229456 | 2600.2ms | 466906 | 320 | 1.12748e+06 | 25869 | 0.494804 | 0.143679 | 2(Loss) | true |
| Glaze | 2506.38 | 0.0874189 | 9247.83ms | 466906 | 320 | 7.71838e+06 | 177657 | 0.319337 | 0.987598 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5344.2 | 0.428313 | 6569.27ms | 699405 | 40 | 1.14307e+07 | 124809 | 0.576596 | 0.463158 | 1(Win) | true |
| Glaze | 3421.56 | 0.354833 | 5114.82ms | 699405 | 30 | 1.43542e+07 | 194942 | 0.461937 | 0.723487 | 2(Loss) | true |
| simdjson (ondemand) | 2601.81 | 0.171927 | 7257.9ms | 767297 | 80 | 1.8705e+07 | 281247 | 0.24191 | 0.951412 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5342.61 | 0.500641 | 6673.92ms | 699405 | 40 | 1.56266e+07 | 124846 | 0.475377 | 0.463275 | 1(Win) | true |
| Glaze | 3300.52 | 0.109937 | 5245.42ms | 699405 | 160 | 7.89774e+06 | 202091 | 0.682136 | 0.750021 | 2(Loss) | true |
| simdjson (ondemand) | 2592.35 | 0.19989 | 7336.05ms | 767297 | 80 | 2.54689e+07 | 282273 | 0.146319 | 0.954922 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2845.7 | 0.0587355 | 5555.04ms | 631514 | 1280 | 1.97788e+07 | 211638 | 0.0109576 | 0.86989 | 1(Win) | true |
| Glaze | 2310.66 | 0.128086 | 6755.28ms | 631514 | 160 | 1.78328e+07 | 260644 | 0.221748 | 1.07136 | 2(Loss) | true |
