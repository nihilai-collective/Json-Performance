# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-44-generic using the Clang 24.0.0 compiler).  

Latest results: (Nov 30, 2026)
#### Here are the commits we used:
----
| Jsonifier: [b2e57bf](https://github.com/nihilai-collective/Jsonifier/commit/b2e57bf)  
| Glaze: [283c9664](https://github.com/stephenberry/glaze/commit/283c9664)  
| simdjson: [6584ccc9c](https://github.com/simdjson/simdjson/commit/6584ccc9c)  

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

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1921.07 | 0.178136 | 765.587ms | 905 | 1280 | 819.824 | 449.267 | 0.253134 | 2.87732 | 13.8685 | 2.16243 | 0.00111878 | 0.000107044 | 9.49586e-06 | 1(Win) | true |
| Glaze | 1462.34 | 0.237127 | 781.369ms | 905 | 80 | 156.694 | 590.2 | 0.254799 | 3.69903 | 17.5934 | 2.2895 | 0.00117403 | 2.76243e-05 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 480.604 | 0.148609 | 907.433ms | 905 | 80 | 569.775 | 1795.81 | 0.000696059 | 10.7565 | 50.5039 | 9.81436 | 0.0421961 | 0.000179558 | 5.52486e-05 | 3(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2102.41 | 0.160288 | 760.664ms | 905 | 4890 | 2117.27 | 410.517 | 0.0430389 | 2.65444 | 13.2398 | 2.0442 | 0.00111989 | 9.98768e-05 | 1.26541e-05 | 1(Win) | true |
| Glaze | 1553.97 | 0.180267 | 775.146ms | 905 | 80 | 80.1924 | 555.4 | 0.175858 | 3.49465 | 16.9249 | 2.17127 | 0.00124309 | 0.000179558 | 4.14365e-05 | 2(Loss) | true |
| simdjson (ondemand) | 475.461 | 0.0863529 | 905.201ms | 905 | 4890 | 12015.2 | 1815.24 | 0.0711075 | 10.8328 | 49.8851 | 9.69614 | 0.0506509 | 0.000193653 | 4.15777e-05 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2189.08 | 0.165015 | 763.726ms | 905 | 4890 | 2069.8 | 394.264 | 0.107009 | 2.56708 | 9.5326 | 0.950279 | 0.00397948 | 0.000135353 | 5.37798e-05 | 1(Win) | true |
| Glaze | 222.68 | 0.151206 | 1123.58ms | 905 | 320 | 10990.7 | 3875.85 | 0.133778 | 23.0255 | 112.869 | 22.9381 | 0.0748653 | 0.000151934 | 6.90608e-06 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4450.22 | 0.111675 | 747.493ms | 905 | 4890 | 229.38 | 193.94 | 1.29364 | 1.40203 | 6.01989 | 0.27293 | 0.00221831 | 9.49056e-05 | 1.3332e-05 | 1(Win) | true |
| Glaze | 951.38 | 0.367563 | 826.186ms | 905 | 640 | 7115.95 | 907.183 | 0.258851 | 5.5646 | 24.0597 | 3.14917 | 0.0011654 | 6.56077e-05 | 0 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1174.98 | 0.140274 | 876.613ms | 1811 | 30 | 127.541 | 1469.9 | 0.129094 | 4.42133 | 21.4064 | 4.18388 | 0.000552181 | 0.000110436 | 0 | 1(Win) | true |
| Glaze | 827.157 | 0.163569 | 941.268ms | 1811 | 30 | 349.931 | 2088 | 0.151891 | 6.23262 | 30.1342 | 4.70734 | 0.00110436 | 0.000349715 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 417.043 | 0.0701354 | 1144.3ms | 1811 | 4890 | 41253.3 | 4141.31 | 0.0389646 | 12.2274 | 59.3617 | 11.466 | 0.000637662 | 0.000157185 | 4.77654e-05 | 3(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1288.41 | 0.129021 | 857.895ms | 1811 | 2560 | 7657.52 | 1340.49 | 0.489877 | 4.07416 | 20.3158 | 3.92987 | 0.000954022 | 0.000108495 | 1.4883e-05 | 1(Win) | true |
| Glaze | 860.155 | 0.0667715 | 927.043ms | 1811 | 4890 | 8789.71 | 2007.9 | 0.25554 | 5.99581 | 29.0337 | 4.45334 | 0.0011344 | 0.000124325 | 3.38761e-05 | 2(Loss) | true |
| simdjson (ondemand) | 438.243 | 0.0545966 | 1122.59ms | 1811 | 4890 | 22638.4 | 3940.97 | 0.487719 | 11.6667 | 58.2435 | 11.2082 | 0.000624224 | 0.000146684 | 3.9748e-05 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 375.693 | 0.101963 | 1240.44ms | 1997 | 2560 | 68394.1 | 5069.26 | 0.0410317 | 13.5498 | 58.0305 | 10.346 | 0.0173725 | 0.000105236 | 2.71892e-05 | 1(Win) | true |
| Glaze | 301.742 | 0.14874 | 1302.6ms | 1798 | 1280 | 91447.4 | 5682.69 | 0.169759 | 16.9018 | 71.2831 | 12.1485 | 0.0219993 | 0.000485783 | 0.000308068 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 952.622 | 0.136003 | 934.396ms | 1997 | 2560 | 18925.7 | 1999.21 | 0.0189955 | 5.41249 | 17.6179 | 1.04106 | 0.000600706 | 0.000108952 | 1.21276e-05 | 1(Win) | true |
| Glaze | 702.326 | 0.0940611 | 986.637ms | 1798 | 4890 | 25788.8 | 2441.47 | 0.19741 | 7.34495 | 26.4321 | 2.17242 | 0.000888854 | 0.000235435 | 8.81461e-05 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1565.19 | 0.214287 | 809.071ms | 1313 | 2560 | 7523.66 | 800.016 | 0.0402009 | 3.39567 | 16.9756 | 2.92232 | 0.00122513 | 0.000189511 | 5.47411e-05 | 1(Win) | true |
| Glaze | 988.26 | 0.31286 | 858.131ms | 1313 | 40 | 628.562 | 1267.05 | 0.40742 | 5.37281 | 26.9345 | 3.62529 | 0.00171363 | 7.61615e-05 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 362.492 | 0.241458 | 1079.19ms | 1313 | 320 | 22262.2 | 3454.35 | 0.0141146 | 14.1146 | 56.8324 | 11.0685 | 0.00135187 | 0.00125904 | 0.000918698 | 3(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1864.57 | 0.230304 | 794.194ms | 1313 | 2560 | 6123.74 | 671.563 | 0.138162 | 2.89855 | 15.5103 | 2.60701 | 0.00121591 | 0.00010978 | 1.84454e-05 | 1(Win) | true |
| Glaze | 1081.76 | 0.258664 | 838.447ms | 1313 | 640 | 5737.48 | 1157.54 | 0.0596989 | 4.83788 | 25.5308 | 3.30998 | 0.000891327 | 8.33016e-05 | 1.66603e-05 | 2(Loss) | true |
| simdjson (ondemand) | 375.198 | 0.0553309 | 1061.05ms | 1313 | 4890 | 16674.5 | 3337.37 | 0.233841 | 13.6563 | 55.38 | 10.7395 | 0.000978106 | 0.000168054 | 3.37976e-05 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 329.976 | 0.0693712 | 1110.17ms | 1313 | 4890 | 33886.9 | 3794.74 | 0.0674196 | 15.4744 | 73.5057 | 15.4501 | 0.0189429 | 0.000211663 | 7.28907e-05 | 1(Win) | true |
| Glaze | 306.792 | 0.157349 | 1142.3ms | 1313 | 2560 | 105587 | 4081.51 | 0.114528 | 16.6215 | 83.2391 | 16.5392 | 0.0271661 | 0.000418293 | 0.000242467 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2165.53 | 0.414291 | 790.951ms | 1313 | 160 | 918.191 | 578.231 | 0.0854627 | 2.54416 | 11.9337 | 1.31912 | 0.00143279 | 0.000119002 | 3.33206e-05 | 1(Win) | true |
| Glaze | 1043.59 | 0.459793 | 862.578ms | 1313 | 30 | 913.085 | 1199.87 | 0.0860466 | 5.0148 | 21.3481 | 2.74334 | 0.00456969 | 0.00114242 | 0.000507743 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1293.71 | 0.165775 | 1050.07ms | 4215 | 320 | 8489.98 | 3107.13 | 0.109105 | 3.9574 | 17.9174 | 3.20024 | 0.00140718 | 4.4484e-05 | 6.6726e-06 | 1(Win) | true |
| simdjson (ondemand) | 917.512 | 0.110668 | 1173.29ms | 4215 | 2560 | 60180.8 | 4381.13 | 0.0157612 | 5.57671 | 23.8916 | 4.2987 | 0.00324279 | 0.000126501 | 6.74674e-05 | 2(Loss) | true |
| Glaze | 906.664 | 0.0832943 | 1182.47ms | 4215 | 2560 | 34911.9 | 4433.55 | 0.209993 | 5.61433 | 24.9208 | 5.06548 | 0.00317523 | 6.60773e-05 | 2.02031e-05 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1931.04 | 0.116511 | 992.654ms | 4215 | 2560 | 15058.6 | 2081.65 | 0.0740489 | 2.67541 | 12.9006 | 2.01566 | 0.000681717 | 8.84119e-05 | 3.23436e-05 | 1(Win) | true |
| Glaze | 1199.89 | 0.0662501 | 1116.97ms | 4215 | 4890 | 24087.7 | 3350.09 | 0.110504 | 4.26068 | 19.9125 | 3.87189 | 0.00198978 | 6.98159e-05 | 1.77572e-05 | 2(Loss) | true |
| simdjson (ondemand) | 1181.69 | 0.113942 | 1118.69ms | 4215 | 2560 | 38459.2 | 3401.69 | 0.114632 | 4.32718 | 19.3893 | 3.21945 | 0.00308339 | 5.48636e-05 | 1.07503e-05 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1584.85 | 0.0684796 | 986.795ms | 4215 | 4890 | 14752 | 2536.35 | 0.0708645 | 3.24372 | 13.5466 | 2.77438 | 0.00109168 | 0.000126775 | 7.06407e-05 | 1(Win) | true |
| Glaze | 867.189 | 0.168792 | 1204.54ms | 4215 | 30 | 1836.52 | 4635.37 | 0.00287635 | 5.88166 | 29.5547 | 5.80925 | 0.00393832 | 3.16331e-05 | 0 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 5238.06 | 0.308944 | 825.043ms | 4215 | 320 | 1798.72 | 767.409 | 0.162215 | 1.00713 | 4.41186 | 0.567734 | 0.000679864 | 4.74496e-05 | 2.15006e-05 | 1(Win) | true |
| Glaze | 2105.05 | 0.154087 | 945.124ms | 4215 | 1280 | 11081.8 | 1909.57 | 0.0313291 | 2.45485 | 10.3618 | 1.5108 | 0.00141385 | 6.76527e-05 | 2.16859e-05 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1528.2 | 0.148113 | 800.297ms | 1213 | 4890 | 6146.93 | 756.975 | 0.0484883 | 3.49762 | 17.1253 | 2.9258 | 0.00244708 | 0.000239397 | 7.38422e-05 | 1(Win) | true |
| Glaze | 982.757 | 0.121978 | 847.864ms | 1213 | 4890 | 10081 | 1177.1 | 0.334118 | 5.32366 | 26.8368 | 3.83512 | 0.00331379 | 0.000282387 | 9.71075e-05 | 2(Loss) | true |
| simdjson (ondemand) | 345.892 | 0.0606075 | 1066.35ms | 1213 | 4890 | 20091.1 | 3344.42 | 0.0148522 | 14.799 | 59.2787 | 12.0322 | 0.011183 | 0.000296717 | 7.0639e-05 | 3(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1782.78 | 0.194213 | 789.961ms | 1213 | 2560 | 4065.58 | 648.879 | 0.0145061 | 3.02803 | 15.7082 | 2.6249 | 0.00156636 | 0.000351981 | 0.000142016 | 1(Win) | true |
| Glaze | 1123.2 | 0.187142 | 828.261ms | 1213 | 1280 | 4755.06 | 1029.92 | 0.025481 | 4.71861 | 25.3553 | 3.50701 | 0.00272117 | 0.000379354 | 0.00017905 | 2(Loss) | true |
| simdjson (ondemand) | 365.891 | 0.0607393 | 1044.52ms | 1213 | 4890 | 18033 | 3161.62 | 0.0649748 | 13.978 | 57.8895 | 11.7164 | 0.0148633 | 0.000228607 | 4.60249e-05 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 301.731 | 0.156585 | 1123.28ms | 1213 | 30 | 1081.2 | 3833.9 | 0.0582183 | 16.9383 | 77.2259 | 16.0313 | 0.028222 | 5.49602e-05 | 0 | 1(Win) | true |
| Glaze | 268.049 | 0.189677 | 1162.95ms | 1213 | 640 | 42885 | 4315.66 | 0.222869 | 19.0072 | 90.8318 | 18.3718 | 0.0275144 | 0.00039932 | 0.000180338 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2128.88 | 0.203072 | 794.959ms | 1213 | 2560 | 3117.16 | 543.387 | 0.0510138 | 2.56055 | 12.1674 | 1.42787 | 0.00150389 | 9.21012e-05 | 8.0508e-06 | 1(Win) | true |
| Glaze | 964.677 | 0.106171 | 868.728ms | 1213 | 4890 | 7926.41 | 1199.17 | 0.247946 | 5.44139 | 21.9143 | 2.9695 | 0.00366362 | 0.000488235 | 0.00028323 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1777.73 | 0.0481443 | 5837.71ms | 94653 | 2560 | 1.52991e+06 | 50777.2 | 0.0260535 | 2.82843 | 12.0317 | 2.47933 | 0.00930055 | 1.6747e-05 | 8.03923e-06 | 1(Win) | true |
| Glaze | 1473.42 | 0.0801013 | 6863.98ms | 94653 | 1280 | 3.0825e+06 | 61264.2 | 0.0526826 | 3.40984 | 15.8234 | 3.1118 | 0.0135992 | 2.00898e-05 | 1.03751e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1420.23 | 0.12373 | 7173.03ms | 94653 | 160 | 989521 | 63559 | 0.124557 | 3.55961 | 16.2567 | 2.91317 | 0.0127475 | 1.11592e-05 | 3.03741e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1212.86 | 0.0377068 | 8210.48ms | 94653 | 4890 | 3.85121e+06 | 74425.9 | 0.100359 | 4.13933 | 16.9216 | 3.13305 | 0.0111484 | 3.41707e-05 | 1.79128e-05 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2968.06 | 0.0662829 | 5053.6ms | 94653 | 2560 | 1.04032e+06 | 30413.2 | 0.111787 | 1.68468 | 7.93281 | 1.56611 | 0.00542432 | 1.09281e-05 | 4.15993e-06 | 1(Win) | true |
| Glaze | 2168.01 | 0.0508201 | 6202.84ms | 94653 | 4890 | 2.18939e+06 | 41636.3 | 0.0168307 | 2.32267 | 11.9463 | 2.23867 | 0.00867086 | 3.33216e-05 | 2.39558e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2093.9 | 0.0387834 | 6313.82ms | 94653 | 4890 | 1.36697e+06 | 43110.2 | 0.0244128 | 2.39037 | 12.162 | 2.00103 | 0.0080588 | 1.08566e-05 | 4.2022e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1644.96 | 0.110809 | 7510.76ms | 94653 | 640 | 2.36641e+06 | 54875.7 | 0.00666234 | 3.03468 | 12.9964 | 2.24821 | 0.00744066 | 1.14398e-05 | 4.85325e-06 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15188.4 | 0.0934831 | 1329.94ms | 94653 | 30 | 926.047 | 5943.23 | 0.128273 | 0.328989 | 1.29682 | 0.184104 | 9.75493e-05 | 8.09976e-06 | 3.16947e-06 | 1(Win) | true |
| Glaze | 5354.77 | 0.0471725 | 2435.98ms | 94653 | 4890 | 309225 | 16857.5 | 0.427785 | 0.93914 | 4.37708 | 0.666942 | 0.00013436 | 9.37446e-06 | 4.35775e-06 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15723 | 0.0695862 | 1321.51ms | 94653 | 1280 | 20429.5 | 5741.17 | 0.0557339 | 0.321959 | 1.29137 | 0.1829 | 3.89663e-05 | 6.7929e-06 | 2.70726e-06 | 1(Win) | true |
| Glaze | 6004.77 | 0.0558888 | 2238.38ms | 94653 | 4890 | 345171 | 15032.7 | 0.0369214 | 0.830368 | 4.32645 | 0.655341 | 8.0222e-05 | 6.81858e-06 | 3.16515e-06 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2068.75 | 0.0350845 | 6515.09ms | 124597 | 4890 | 1.98583e+06 | 57438.2 | 0.170052 | 2.42411 | 10.6495 | 2.16457 | 0.00748476 | 1.66689e-05 | 8.50841e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1727.9 | 0.0367539 | 7638.24ms | 124597 | 4890 | 3.12388e+06 | 68768.4 | 0.0930303 | 2.89761 | 13.0482 | 2.31614 | 0.0108878 | 2.40908e-05 | 1.3104e-05 | 2(Loss) | true |
| Glaze | 1626.6 | 0.0638969 | 8070.87ms | 124597 | 1280 | 2.78883e+06 | 73051.1 | 0.0212424 | 3.08968 | 13.9376 | 2.77049 | 0.0142142 | 1.3644e-05 | 7.1355e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1560.89 | 0.0566095 | 8366.5ms | 124597 | 4890 | 9.08153e+06 | 76126.4 | 0.093229 | 3.21164 | 13.1636 | 2.39546 | 0.00875665 | 2.65855e-05 | 1.37884e-05 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3272.45 | 0.0596284 | 5682.7ms | 124597 | 2560 | 1.20009e+06 | 36310.7 | 0.0116246 | 1.53041 | 7.53362 | 1.47104 | 0.00430351 | 9.50251e-06 | 4.68385e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2500.14 | 0.0546823 | 6805.65ms | 124597 | 2560 | 1.72911e+06 | 47527.4 | 0.1349 | 2.00933 | 9.93949 | 1.62446 | 0.00750319 | 1.88012e-05 | 1.09227e-05 | 2(Loss) | true |
| Glaze | 2223.78 | 0.0999896 | 7395.01ms | 124597 | 640 | 1.82693e+06 | 53433.8 | 0.0481434 | 2.24655 | 11.0045 | 2.11243 | 0.0101183 | 6.45832e-06 | 2.08171e-06 | 3(Loss) | true |
| simdjson (ondemand) | 2120.46 | 0.107776 | 7640.68ms | 124597 | 640 | 2.33443e+06 | 56037.4 | 0.0874793 | 2.36229 | 10.173 | 1.72222 | 0.0056997 | 9.71883e-06 | 4.84061e-06 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16549.6 | 0.101186 | 1534.6ms | 136037 | 1280 | 80536.2 | 7839.18 | 0.259287 | 0.30558 | 1.29398 | 0.215125 | 0.000251132 | 6.21384e-06 | 2.44074e-06 | 1(Win) | true |
| Glaze | 5313.66 | 0.0791201 | 3200.02ms | 136076 | 2560 | 955847 | 24422.4 | 0.232068 | 0.945302 | 4.09617 | 0.690636 | 0.00151216 | 1.12472e-05 | 5.25614e-06 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16411.5 | 0.0809516 | 1534.12ms | 136037 | 1280 | 52417.5 | 7905.11 | 0.0856405 | 0.308523 | 1.29008 | 0.214251 | 0.000229533 | 3.19307e-06 | 8.26981e-07 | 1(Win) | true |
| Glaze | 5840.46 | 0.0614486 | 2978.27ms | 136076 | 2560 | 477235 | 22219.5 | 0.107379 | 0.858295 | 4.06236 | 0.682685 | 0.00143263 | 5.85897e-06 | 2.48884e-06 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 938.266 | 0.130094 | 7117.92ms | 2251027 | 80 | 7.08786e+08 | 2.28799e+06 | 0.0892043 | 5.30911 | 29.7115 | 5.95898 | 0.0074798 | 0.0645626 | 4.67176e-05 | 1(Win) | true |
| Glaze | 843.192 | 0.0790599 | 7924.67ms | 2251027 | 160 | 6.48249e+08 | 2.54598e+06 | 0.00322214 | 5.89488 | 31.7339 | 5.89824 | 0.0102222 | 0.0634292 | 0.000348591 | 2(Loss) | true |
| Jsonifier (two-stage) | 835.864 | 0.103608 | 7988.1ms | 2251027 | 160 | 1.13291e+09 | 2.5683e+06 | 0.0649345 | 5.95881 | 32.1364 | 6.3581 | 0.0114192 | 0.102388 | 0.000393606 | 3(Loss) | true |
| simdjson (ondemand) | 787.323 | 0.178174 | 8491.12ms | 2251027 | 30 | 7.08052e+08 | 2.72664e+06 | 0.121894 | 6.31642 | 31.2829 | 5.41951 | 0.0146138 | 0.108031 | 0.000234574 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1123.1 | 0.0841235 | 7126.74ms | 2251027 | 160 | 4.13691e+08 | 1.91144e+06 | 0.103901 | 4.43281 | 24.7741 | 4.76263 | 0.00689382 | 0.0417906 | 5.05852e-05 | 1(Win) | true |
| Glaze | 996.157 | 0.0750811 | 7898.98ms | 2251027 | 160 | 4.18877e+08 | 2.15503e+06 | 0.0603694 | 4.99091 | 26.7582 | 4.69619 | 0.00946623 | 0.0398267 | 0.000132376 | 2(Loss) | true |
| Jsonifier (two-stage) | 979.091 | 0.24928 | 7984.74ms | 2251027 | 40 | 1.19495e+09 | 2.19259e+06 | 0.0937803 | 5.07802 | 27.2517 | 5.17671 | 0.0109183 | 0.0786802 | 5.79624e-05 | 3(Loss) | true |
| simdjson (ondemand) | 937.876 | 0.219682 | 8363.8ms | 2251027 | 30 | 7.58543e+08 | 2.28894e+06 | 0.263059 | 5.31614 | 26.3445 | 4.22825 | 0.0109524 | 0.0753407 | 0.000113992 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1450.7 | 0.0757982 | 8724.18ms | 2090326 | 320 | 3.47167e+08 | 1.37415e+06 | 0.378408 | 3.45452 | 10.7257 | 0.7755 | 0.0047702 | 0.0518801 | 0.000124574 | 1(Win) | true |
| Glaze | 950.463 | 0.0956748 | 6519.43ms | 2090234 | 160 | 6.44221e+08 | 2.0973e+06 | 0.256849 | 5.25832 | 9.34218 | 0.534094 | 0.000242736 | 0.0691683 | 0.00255589 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1449.67 | 0.0758777 | 8698.2ms | 2090326 | 320 | 3.48393e+08 | 1.37514e+06 | 0.11186 | 3.4537 | 10.7253 | 0.775467 | 0.00474155 | 0.0517803 | 0.000238019 | 1(Win) | true |
| Glaze | 990.569 | 0.0886338 | 6262.57ms | 2090234 | 80 | 2.54512e+08 | 2.01238e+06 | 0.0803463 | 5.07729 | 9.33809 | 0.533136 | 0.000235237 | 0.0432704 | 0.000537494 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1866.49 | 0.0785642 | 8538.61ms | 5373214 | 160 | 7.44367e+08 | 2.74542e+06 | 0.232526 | 2.6737 | 14.475 | 2.96955 | 0.00325427 | 0.0383283 | 0.000607785 | 1(Win) | true |
| Jsonifier (two-stage) | 1842.59 | 0.16741 | 8634ms | 5373214 | 30 | 6.50268e+08 | 2.78103e+06 | 0.174724 | 2.68551 | 14.2696 | 2.69655 | 0.0046152 | 0.0625372 | 0.000722113 | 2(Loss) | true |
| simdjson (ondemand) | 1761.61 | 0.198693 | 9004.4ms | 5373214 | 30 | 1.00215e+09 | 2.90886e+06 | 0.102205 | 2.81839 | 13.7967 | 2.30367 | 0.00640685 | 0.0644929 | 0.00153284 | 3(Loss) | true |
| Glaze | 1656.02 | 0.125256 | 9602.92ms | 5373214 | 160 | 2.40354e+09 | 3.09435e+06 | 0.14888 | 3.009 | 16.0019 | 2.99628 | 0.00489927 | 0.0406228 | 0.00343534 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2165.19 | 0.134235 | 8545.16ms | 5373214 | 80 | 8.07421e+08 | 2.36668e+06 | 0.111048 | 2.30422 | 12.4317 | 2.47532 | 0.00299295 | 0.0281599 | 0.000449363 | 1(Win) | true |
| Jsonifier (two-stage) | 2139 | 0.174045 | 8612.76ms | 5373214 | 40 | 6.95395e+08 | 2.39566e+06 | 0.312415 | 2.31492 | 12.2244 | 2.20202 | 0.00437197 | 0.0523943 | 0.00101172 | 2(Loss) | true |
| simdjson (ondemand) | 2108.63 | 0.222501 | 8805.05ms | 5373214 | 30 | 8.77107e+08 | 2.43016e+06 | 0.0770639 | 2.37322 | 11.727 | 1.80429 | 0.00481398 | 0.0505548 | 0.000298971 | 3(Loss) | true |
| Glaze | 1916.25 | 0.0770831 | 9553.95ms | 5373214 | 160 | 6.79836e+08 | 2.67413e+06 | 0.202003 | 2.60516 | 13.9463 | 2.50105 | 0.00447152 | 0.0295906 | 0.000628315 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4084.28 | 0.0843694 | 9805.41ms | 6661989 | 320 | 5.51184e+08 | 1.55556e+06 | 0.025399 | 1.22832 | 3.78859 | 0.377347 | 0.00154279 | 0.0285022 | 0.00171395 | 1(Win) | true |
| Glaze | 3250.45 | 0.239638 | 6126.33ms | 6661897 | 40 | 8.7757e+08 | 1.95459e+06 | 0.0538 | 1.54774 | 4.23034 | 0.469323 | 8.02924e-05 | 0.0630119 | 0.0033761 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4079.74 | 0.0729522 | 9839.51ms | 6661989 | 320 | 4.13019e+08 | 1.5573e+06 | 0.034109 | 1.22195 | 3.78854 | 0.377336 | 0.00153845 | 0.0284676 | 0.000269076 | 1(Win) | true |
| Glaze | 3918.16 | 0.0910847 | 5075.56ms | 6661897 | 80 | 1.74506e+08 | 1.62149e+06 | 0.178185 | 1.28732 | 4.22891 | 0.468988 | 7.53108e-05 | 0.0244866 | 0.000369185 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2370.17 | 0.070977 | 5343.69ms | 500299 | 1280 | 2.61303e+07 | 201303 | 0.1025 | 2.10998 | 9.35187 | 1.86369 | 0.0100088 | 0.00702741 | 6.59403e-05 | 1(Win) | true |
| Glaze | 1767.45 | 0.130407 | 7083.36ms | 500299 | 320 | 3.96568e+07 | 269949 | 0.147192 | 2.80799 | 12.526 | 2.36326 | 0.0139048 | 0.00390149 | 5.03886e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1722.23 | 0.0635981 | 7289.88ms | 500299 | 1280 | 3.97349e+07 | 277037 | 0.0739299 | 2.89871 | 13.0154 | 2.33423 | 0.0142787 | 0.0395588 | 9.49011e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1086.51 | 0.163426 | 5671.75ms | 500299 | 640 | 3.29619e+08 | 439133 | 0.236328 | 4.59254 | 19.1917 | 2.85338 | 0.0175763 | 0.0326237 | 0.000332595 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2945.21 | 0.146984 | 5098.54ms | 500299 | 320 | 1.81434e+07 | 161999 | 0.0569713 | 1.68967 | 8.19884 | 1.58368 | 0.00654148 | 0.00361134 | 2.49101e-05 | 1(Win) | true |
| Glaze | 2101.5 | 0.0697405 | 6894.95ms | 500299 | 1280 | 3.2091e+07 | 227039 | 0.0270807 | 2.3642 | 11.3891 | 2.0883 | 0.00947571 | 0.00239994 | 2.64982e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2036.8 | 0.076464 | 7050.82ms | 500299 | 1280 | 4.10665e+07 | 234251 | 0.00889557 | 2.44848 | 11.8657 | 2.05517 | 0.0101488 | 0.0285475 | 4.23528e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1246.02 | 0.325792 | 5360.47ms | 500299 | 30 | 4.66883e+07 | 382916 | 0.0328553 | 3.96994 | 18.0265 | 2.5673 | 0.00939198 | 0.0214397 | 4.99035e-05 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 7164.81 | 0.0627866 | 7430.21ms | 500299 | 2560 | 4.47532e+06 | 66592.5 | 0.145562 | 0.695963 | 2.45188 | 0.241172 | 0.00160206 | 0.00217763 | 1.57773e-05 | 1(Win) | true |
| Glaze | 4972.33 | 0.169041 | 5296.88ms | 500299 | 640 | 1.68386e+07 | 95955.6 | 0.0227419 | 0.99914 | 4.1916 | 0.585192 | 0.00113309 | 0.0217497 | 2.65373e-05 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 7144.13 | 0.0457407 | 7402.86ms | 500299 | 2560 | 2.38895e+06 | 66785.2 | 0.0711542 | 0.695226 | 2.45083 | 0.240934 | 0.00160475 | 0.0019475 | 9.94405e-06 | 1(Win) | true |
| Glaze | 5617.7 | 0.121223 | 9265.97ms | 500299 | 1280 | 1.35683e+07 | 84931.9 | 0.0269737 | 0.883863 | 4.17823 | 0.582038 | 0.0011022 | 0.00270846 | 2.38201e-05 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3846.96 | 0.104705 | 7533.6ms | 1151920 | 320 | 2.86083e+07 | 285565 | 0.0321046 | 1.30528 | 6.21544 | 1.31454 | 0.00441865 | 0.0176118 | 6.74445e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3467.47 | 0.0981529 | 8301.23ms | 1151920 | 1280 | 1.23776e+08 | 316818 | 0.284176 | 1.44081 | 6.47037 | 1.05816 | 0.00641375 | 0.0572691 | 0.000122998 | 2(Loss) | true |
| Glaze | 2560.45 | 0.111669 | 5580.72ms | 1151920 | 160 | 3.67279e+07 | 429048 | 0.252629 | 1.96249 | 8.62196 | 1.67765 | 0.00739327 | 0.0134494 | 6.0155e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2310.2 | 0.125856 | 6153.95ms | 1151920 | 320 | 1.14617e+08 | 475525 | 0.208946 | 2.1557 | 9.01581 | 1.27134 | 0.0075507 | 0.0493266 | 0.000205288 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4455.44 | 0.171103 | 7334.47ms | 1151920 | 160 | 2.84772e+07 | 246565 | 0.0680619 | 1.12428 | 5.71786 | 1.19382 | 0.00310973 | 0.0116445 | 2.51428e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 4001.67 | 0.128194 | 8101.36ms | 1151920 | 640 | 7.92638e+07 | 274525 | 0.0458554 | 1.24272 | 5.97349 | 0.937617 | 0.0047546 | 0.0484071 | 5.54902e-05 | 2(Loss) | true |
| Glaze | 2839.29 | 0.0883656 | 5490.5ms | 1151920 | 320 | 3.74061e+07 | 386913 | 0.0650683 | 1.76408 | 8.12234 | 1.55692 | 0.00550397 | 0.00903361 | 4.86823e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2624.18 | 0.0827687 | 5835.62ms | 1151920 | 640 | 7.68371e+07 | 418629 | 0.102419 | 1.89421 | 8.5162 | 1.1487 | 0.00450704 | 0.0350159 | 2.9029e-05 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11704.1 | 0.154715 | 6426.21ms | 1439562 | 640 | 2.10778e+07 | 117298 | 0.0411168 | 0.429098 | 1.43654 | 0.219934 | 0.000694192 | 0.0176739 | 5.21969e-06 | 1(Win) | true |
| Glaze | 5187.44 | 0.13731 | 6961.84ms | 1439584 | 640 | 8.45186e+07 | 264657 | 0.15509 | 0.964175 | 3.07317 | 0.528542 | 0.000999906 | 0.0629569 | 1.26816e-05 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11703.4 | 0.0922579 | 6436.72ms | 1439562 | 1280 | 1.49917e+07 | 117305 | 0.0399785 | 0.429697 | 1.4363 | 0.219884 | 0.000694481 | 0.0175307 | 5.71843e-06 | 1(Win) | true |
| Glaze | 6885.11 | 0.154446 | 5327.66ms | 1439584 | 320 | 3.03498e+07 | 199400 | 0.171892 | 0.726999 | 3.06771 | 0.527269 | 0.000996028 | 0.0184755 | 1.56208e-05 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2395 | 0.107969 | 2989.03ms | 56369 | 1280 | 751751 | 22445.8 | 0.0203226 | 2.09823 | 8.90347 | 1.86331 | 0.00337201 | 4.60276e-05 | 2.4379e-05 | 1(Win) | true |
| Glaze | 1926.87 | 0.0817816 | 3547.53ms | 56369 | 2560 | 1.33269e+06 | 27899 | 0.0940294 | 2.61772 | 11.677 | 2.346 | 0.00677892 | 5.20704e-05 | 2.12536e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1778.68 | 0.0763962 | 3779.5ms | 56369 | 2560 | 1.36479e+06 | 30223.3 | 0.00788987 | 2.82832 | 13.0203 | 2.31488 | 0.00436025 | 5.77112e-05 | 2.95417e-05 | 3(Loss) | true |
| simdjson (ondemand) | 916.685 | 0.131267 | 6625.24ms | 56369 | 640 | 3.79255e+06 | 58643.5 | 0.0978396 | 5.42837 | 22.4119 | 3.60815 | 0.0128127 | 8.42385e-05 | 3.64507e-05 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3579.69 | 0.0984806 | 2620.2ms | 56369 | 2560 | 559927 | 15017.4 | 0.0668734 | 1.40945 | 6.74612 | 1.36935 | 0.0017296 | 1.75878e-05 | 8.74539e-06 | 1(Win) | true |
| Glaze | 2916.99 | 0.207447 | 2946.23ms | 56369 | 320 | 467708 | 18429.2 | 0.577099 | 1.72199 | 9.24382 | 1.78673 | 0.00258165 | 1.28062e-05 | 3.60349e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2361.95 | 0.0836904 | 3403.18ms | 56369 | 2560 | 928820 | 22759.9 | 0.160412 | 2.12603 | 10.8596 | 1.82004 | 0.00262649 | 2.1413e-05 | 9.05723e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1092.94 | 0.111486 | 6080.7ms | 56369 | 1280 | 3.84895e+06 | 49186.3 | 0.150916 | 4.55795 | 20.0613 | 3.07611 | 0.00962608 | 2.61114e-05 | 9.6324e-06 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12709.6 | 0.0628372 | 1172.97ms | 56369 | 4890 | 34542.8 | 4229.68 | 0.35008 | 0.395268 | 1.47617 | 0.209885 | 0.000221844 | 1.51899e-05 | 6.38504e-06 | 1(Win) | true |
| Glaze | 4865.66 | 0.0736751 | 1851.98ms | 56369 | 4890 | 324001 | 11048.4 | 0.32536 | 1.02956 | 3.48653 | 0.483866 | 0.000120006 | 1.76713e-05 | 7.2521e-06 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13307.4 | 0.104232 | 1150.01ms | 56369 | 1280 | 22693.8 | 4039.68 | 0.200351 | 0.378644 | 1.46664 | 0.207721 | 0.000203583 | 1.10184e-05 | 3.93612e-06 | 1(Win) | true |
| Glaze | 5361.14 | 0.0924367 | 1746.6ms | 56369 | 2560 | 219936 | 10027.3 | 0.0864975 | 0.943938 | 3.41113 | 0.467048 | 0.00011396 | 1.99578e-05 | 9.58389e-06 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2950.74 | 0.115635 | 3464.74ms | 83958 | 1280 | 1.26025e+06 | 27135.1 | 0.0298072 | 1.70202 | 7.55435 | 1.53342 | 0.00342775 | 2.06856e-05 | 1.07755e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2437.13 | 0.0699924 | 4057.99ms | 83958 | 2560 | 1.35365e+06 | 32853.6 | 0.041179 | 2.05803 | 9.30405 | 1.59149 | 0.00409934 | 3.62532e-05 | 2.02389e-05 | 2(Loss) | true |
| Glaze | 2149.03 | 0.0685285 | 4500.58ms | 83958 | 2560 | 1.66886e+06 | 37257.9 | 0.145575 | 2.34649 | 10.6048 | 2.17333 | 0.0068979 | 3.84028e-05 | 1.6126e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1341.32 | 0.0960951 | 6713.61ms | 83958 | 1280 | 4.21186e+06 | 59694 | 0.0930837 | 3.70227 | 15.4652 | 2.44278 | 0.00802175 | 8.25748e-05 | 4.42371e-05 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4134.55 | 0.0712657 | 3051ms | 83958 | 4890 | 931403 | 19365.7 | 0.0511872 | 1.20214 | 6.11246 | 1.20395 | 0.00130491 | 1.32163e-05 | 6.33533e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3204.12 | 0.0936182 | 3610.96ms | 83958 | 2560 | 1.40109e+06 | 24989.3 | 0.315482 | 1.55133 | 7.86066 | 1.2615 | 0.00187939 | 2.98419e-05 | 1.9997e-05 | 2(Loss) | true |
| Glaze | 2814.02 | 0.306715 | 3958.87ms | 83958 | 320 | 2.43719e+06 | 28453.4 | 0.0678982 | 1.77851 | 8.98289 | 1.80091 | 0.00493375 | 2.30398e-05 | 1.31018e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1594.17 | 0.187996 | 6198.04ms | 83958 | 320 | 2.85299e+06 | 50225.9 | 0.00929465 | 3.13218 | 13.8838 | 2.0848 | 0.00636278 | 2.11415e-05 | 9.30525e-06 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14997.9 | 0.0510754 | 1355.34ms | 94370 | 4890 | 45934.7 | 6000.73 | 0.605466 | 0.33624 | 1.32413 | 0.227774 | 0.000234863 | 8.57045e-06 | 3.92009e-06 | 1(Win) | true |
| Glaze | 4290.06 | 0.100091 | 2870.1ms | 94370 | 1280 | 564341 | 20978.3 | 0.147847 | 1.17933 | 4.178 | 0.678182 | 0.00148219 | 9.33824e-06 | 3.31143e-06 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15048.1 | 0.0576102 | 1343.88ms | 94370 | 4890 | 58051.4 | 5980.71 | 0.283613 | 0.334474 | 1.31838 | 0.226481 | 0.000216745 | 8.55745e-06 | 3.63188e-06 | 1(Win) | true |
| Glaze | 4746.14 | 0.0606938 | 2643.48ms | 94370 | 4890 | 647715 | 18962.4 | 0.435769 | 1.04799 | 4.12562 | 0.666091 | 0.00147311 | 1.58884e-05 | 7.68849e-06 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1754.52 | 0.116332 | 3654.91ms | 53331 | 2560 | 2.91129e+06 | 28988.3 | 0.128467 | 2.87399 | 8.53227 | 1.71396 | 0.0126219 | 0.00015643 | 6.0801e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1442.27 | 0.133635 | 4275.85ms | 53331 | 2560 | 5.68516e+06 | 35264 | 0.195373 | 3.4909 | 11.3704 | 1.95887 | 0.0161778 | 0.000328418 | 0.000146381 | 2(Loss) | true |
| Glaze | 1412.4 | 0.0770326 | 4339.87ms | 53331 | 2560 | 1.96985e+06 | 36009.9 | 0.0544627 | 3.54724 | 11.6631 | 2.23875 | 0.0228528 | 0.000177957 | 8.53455e-05 | 3(Loss) | true |
| simdjson (ondemand) | 945.957 | 0.0750874 | 6107.36ms | 53331 | 4890 | 7.97003e+06 | 53766.1 | 0.0148615 | 5.30655 | 15.5411 | 2.75998 | 0.0145331 | 0.000498346 | 0.000259287 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2451.71 | 0.183413 | 3415ms | 53331 | 1280 | 1.85307e+06 | 20744.9 | 0.126471 | 2.05034 | 6.26933 | 1.19962 | 0.00904044 | 9.37541e-05 | 5.48754e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1913.87 | 0.180507 | 4010.09ms | 53331 | 1280 | 2.94533e+06 | 26574.6 | 0.0661871 | 2.61919 | 9.11055 | 1.44523 | 0.0120301 | 7.50765e-05 | 2.1959e-05 | 2(Loss) | true |
| Glaze | 1885.67 | 0.0862798 | 4075.41ms | 53331 | 2560 | 1.38639e+06 | 26972 | 0.111826 | 2.66213 | 9.39666 | 1.72411 | 0.0184397 | 5.02024e-05 | 2.12265e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1118.89 | 0.0844165 | 5849.91ms | 53331 | 2560 | 3.76945e+06 | 45456 | 0.163683 | 4.49362 | 13.5687 | 2.31225 | 0.0110297 | 5.81129e-05 | 2.77527e-05 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15059.5 | 0.27689 | 1117.47ms | 58581 | 2560 | 270115 | 3709.77 | 0.189762 | 0.33575 | 1.12668 | 0.156877 | 3.49943e-05 | 1.78372e-05 | 8.35515e-06 | 1(Win) | true |
| Glaze | 5006.31 | 0.190042 | 1857.4ms | 58581 | 2560 | 1.15137e+06 | 11159.4 | 0.293295 | 0.999077 | 2.62421 | 0.382052 | 5.75325e-05 | 2.89396e-05 | 1.36563e-05 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15351.4 | 0.134813 | 1111.53ms | 58581 | 30 | 722.116 | 3639.23 | 0.0329849 | 0.327443 | 1.11758 | 0.15476 | 8.47829e-05 | 7.51097e-05 | 2.95887e-05 | 1(Win) | true |
| Glaze | 5610.05 | 0.15555 | 1741.88ms | 58581 | 4890 | 1.17336e+06 | 9958.41 | 0.166984 | 0.896263 | 2.55385 | 0.36587 | 3.78411e-05 | 2.51203e-05 | 1.19597e-05 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2048.17 | 0.178178 | 3805.42ms | 65103 | 1280 | 3.73411e+06 | 30313.4 | 0.200719 | 2.46592 | 7.76869 | 1.53625 | 0.00958628 | 0.000130022 | 5.8477e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1684.46 | 0.111647 | 4439.65ms | 65103 | 2560 | 4.33528e+06 | 36858.8 | 0.0271158 | 2.97852 | 9.74571 | 1.6318 | 0.0126934 | 0.000245344 | 8.97616e-05 | 2(Loss) | true |
| Glaze | 1477 | 0.0856023 | 4961.82ms | 65103 | 2560 | 3.31477e+06 | 42036 | 0.282778 | 3.42272 | 10.907 | 2.098 | 0.0235409 | 0.00011894 | 5.28429e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1158.25 | 0.0571802 | 6134.62ms | 65103 | 4890 | 4.59409e+06 | 53604.3 | 0.0505699 | 4.34174 | 12.9428 | 2.26354 | 0.0112421 | 0.000145445 | 7.02552e-05 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2832.01 | 0.453455 | 3206.11ms | 65103 | 320 | 3.16251e+06 | 21923.3 | 0.0319112 | 1.78445 | 5.9215 | 1.11675 | 0.00646288 | 5.12649e-05 | 2.98085e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2196.31 | 0.0970855 | 4182.32ms | 65103 | 4890 | 3.68328e+06 | 28268.9 | 0.140094 | 2.28672 | 7.90064 | 1.21296 | 0.00944826 | 8.49747e-05 | 3.27152e-05 | 2(Loss) | true |
| Glaze | 1910.21 | 0.068728 | 4666.43ms | 65103 | 4890 | 2.44014e+06 | 32502.7 | 0.128383 | 2.63307 | 9.04782 | 1.67645 | 0.018437 | 3.69055e-05 | 1.59634e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1344.59 | 0.120335 | 5954.75ms | 65103 | 2560 | 7.90398e+06 | 46175.5 | 0.0358354 | 3.72629 | 11.3612 | 1.90678 | 0.00901661 | 5.4799e-05 | 1.79823e-05 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14969.7 | 0.255779 | 1253.01ms | 78778 | 2560 | 421845 | 5018.71 | 0.856608 | 0.334164 | 1.13343 | 0.1792 | 2.98009e-05 | 1.79797e-05 | 9.86752e-06 | 1(Win) | true |
| Glaze | 4254.77 | 0.243406 | 2510.14ms | 78778 | 2560 | 4.72889e+06 | 17657.5 | 0.465967 | 1.17976 | 3.01898 | 0.488462 | 0.00036667 | 0.000123746 | 4.95955e-05 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15413.6 | 0.260784 | 1243.43ms | 78778 | 2560 | 413626 | 4874.19 | 0.283775 | 0.328709 | 1.12605 | 0.17755 | 2.64539e-05 | 1.62046e-05 | 8.19153e-06 | 1(Win) | true |
| Glaze | 4988.78 | 0.136982 | 2261.7ms | 78778 | 4890 | 2.08093e+06 | 15059.5 | 0.256285 | 0.991462 | 2.95713 | 0.474155 | 0.000357932 | 1.96171e-05 | 8.77151e-06 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2549.8 | 0.105926 | 1179.93ms | 11812 | 2560 | 56063.9 | 4417.91 | 0.277322 | 1.9633 | 9.2508 | 1.74678 | 0.00414862 | 3.6741e-05 | 1.42863e-05 | 1(Win) | true |
| Glaze | 1752.54 | 0.1088 | 1379.64ms | 11812 | 2560 | 125201 | 6427.68 | 0.350458 | 2.85516 | 13.7909 | 2.67702 | 0.00236515 | 5.04982e-05 | 1.71634e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1719.82 | 0.0692171 | 1401.8ms | 11812 | 4890 | 100512 | 6550 | 0.148812 | 2.92411 | 14.4318 | 2.37509 | 0.00552658 | 5.83961e-05 | 2.77005e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1052.99 | 0.158634 | 1812.09ms | 11812 | 1280 | 368638 | 10697.9 | 0.156459 | 4.75011 | 20.3363 | 3.36572 | 0.00807838 | 4.74888e-05 | 1.89161e-05 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3031.96 | 0.102429 | 1160.13ms | 11812 | 2560 | 37075.1 | 3715.35 | 0.0739624 | 1.6693 | 8.25864 | 1.51719 | 0.00288226 | 2.18594e-05 | 5.19202e-06 | 1(Win) | true |
| Glaze | 2026.52 | 0.0709624 | 1343.51ms | 11812 | 4890 | 76087 | 5558.69 | 0.302668 | 2.47943 | 12.5687 | 2.40493 | 0.000890987 | 3.17517e-05 | 9.64324e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1916.58 | 0.086356 | 1383.55ms | 11812 | 4890 | 125976 | 5877.56 | 0.233306 | 2.65109 | 13.4208 | 2.1413 | 0.00447084 | 6.52693e-05 | 3.65647e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1132.88 | 0.0735256 | 1793.38ms | 11812 | 4890 | 261374 | 9943.49 | 0.136744 | 4.46841 | 19.4584 | 3.16966 | 0.00699822 | 7.6817e-05 | 3.92308e-05 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12292.6 | 0.143509 | 825.234ms | 11812 | 4890 | 8457.16 | 916.389 | 0.0643564 | 0.429583 | 2.09694 | 0.278869 | 0.000115182 | 3.26866e-05 | 1.11495e-05 | 1(Win) | true |
| Glaze | 3883.57 | 0.166157 | 1032ms | 11812 | 1280 | 29732.6 | 2900.63 | 0.0656483 | 1.32073 | 5.63495 | 0.82213 | 0.000397702 | 2.29507e-05 | 8.33369e-06 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12886.8 | 0.146265 | 817.769ms | 11812 | 4890 | 7993.77 | 874.138 | 0.222673 | 0.41178 | 2.05139 | 0.268456 | 8.65641e-05 | 2.86354e-05 | 1.19978e-05 | 1(Win) | true |
| Glaze | 4318.29 | 0.16497 | 998.42ms | 11812 | 2560 | 47410.1 | 2608.62 | 0.0430998 | 1.18961 | 5.37437 | 0.765324 | 0.000494002 | 3.43599e-05 | 1.43194e-05 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3629.47 | 0.136832 | 1407.91ms | 25388 | 1280 | 106650 | 6670.92 | 0.0278806 | 1.40088 | 6.28273 | 1.22207 | 0.00310041 | 2.95723e-05 | 1.514e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3159.31 | 0.198682 | 1511.57ms | 25388 | 160 | 37094.5 | 7663.67 | 0.0853138 | 1.60851 | 7.76552 | 1.2396 | 0.00339678 | 1.47708e-05 | 9.10863e-06 | 2(Loss) | true |
| Glaze | 2384.84 | 0.0584397 | 1752.61ms | 25388 | 4890 | 172134 | 10152.4 | 0.0522597 | 2.12009 | 9.67012 | 1.90119 | 0.00525388 | 3.06732e-05 | 1.28074e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2174.87 | 0.0694062 | 1856.12ms | 25388 | 4890 | 291943 | 11132.6 | 0.0390018 | 2.32379 | 10.0929 | 1.59578 | 0.00370206 | 3.01497e-05 | 1.33309e-05 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3957.48 | 0.0841998 | 1398.43ms | 25388 | 4890 | 129763 | 6118.01 | 0.139071 | 1.28131 | 5.84721 | 1.12096 | 0.00279855 | 1.75678e-05 | 6.6695e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3408.96 | 0.0650131 | 1505.17ms | 25388 | 4890 | 104261 | 7102.42 | 0.0687258 | 1.48433 | 7.32441 | 1.13735 | 0.00291657 | 1.68912e-05 | 6.03315e-06 | 2(Loss) | true |
| Glaze | 2587.26 | 0.0722303 | 1722.65ms | 25388 | 2560 | 116965 | 9358.12 | 0.23571 | 1.9594 | 9.11545 | 1.7782 | 0.00477977 | 1.56324e-05 | 4.53893e-06 | 3(Loss) | true |
| simdjson (ondemand) | 2307.13 | 0.203885 | 1852.05ms | 25388 | 320 | 146498 | 10494.4 | 0.0812277 | 2.19945 | 9.69564 | 1.50713 | 0.00331973 | 1.34168e-05 | 3.69269e-06 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15913.8 | 0.0794662 | 926.735ms | 31235 | 4890 | 10819.6 | 1871.84 | 0.0790766 | 0.321872 | 1.42987 | 0.239059 | 9.44355e-05 | 1.07765e-05 | 4.33419e-06 | 1(Win) | true |
| Glaze | 5170.69 | 0.13722 | 1317.52ms | 31235 | 1280 | 79988.7 | 5760.93 | 0.0847885 | 0.979544 | 3.70088 | 0.65337 | 0.00230958 | 2.35363e-05 | 1.18057e-05 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16688.8 | 0.0849308 | 915.655ms | 31235 | 4890 | 11237.6 | 1784.91 | 0.0506183 | 0.308715 | 1.41169 | 0.234865 | 9.48611e-05 | 1.48358e-05 | 5.51267e-06 | 1(Win) | true |
| Glaze | 5574.31 | 0.152792 | 1268.56ms | 31235 | 1280 | 85331.9 | 5343.81 | 0.350706 | 0.902551 | 3.58447 | 0.627565 | 0.00228345 | 9.52957e-06 | 2.47619e-06 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2395.66 | 0.206615 | 5061.54ms | 108313 | 320 | 2.53972e+06 | 43117.7 | 0.0251918 | 2.10666 | 8.53574 | 1.73038 | 0.002878 | 2.77841e-05 | 1.83784e-05 | 1(Win) | true |
| Glaze | 2276.95 | 0.167284 | 5288.1ms | 108313 | 1280 | 7.3718e+06 | 45365.7 | 0.123832 | 2.21351 | 10.5408 | 1.88343 | 0.00300105 | 3.04528e-05 | 1.65824e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1953.94 | 0.153037 | 6077.36ms | 108313 | 320 | 2.09452e+06 | 52865.2 | 0.139653 | 2.58782 | 12.0716 | 2.10546 | 0.00299684 | 2.38025e-05 | 1.32429e-05 | 3(Loss) | true |
| simdjson (ondemand) | 706.338 | 0.0595896 | 7865.88ms | 108313 | 2560 | 1.94409e+07 | 146241 | 0.309505 | 7.06716 | 30.9414 | 4.41567 | 0.00416598 | 7.05637e-05 | 3.21154e-05 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2771.28 | 0.0803267 | 4656.97ms | 108313 | 2560 | 2.29488e+06 | 37273.4 | 0.0340295 | 1.81411 | 7.74706 | 1.54661 | 0.00249038 | 1.12774e-05 | 6.39784e-06 | 1(Win) | true |
| Glaze | 2575.5 | 0.125971 | 4969.21ms | 108313 | 2560 | 6.53466e+06 | 40106.9 | 0.00729646 | 1.95469 | 9.82323 | 1.71743 | 0.00261005 | 9.56069e-06 | 4.811e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2183.73 | 0.100563 | 5665.98ms | 108313 | 1280 | 2.89636e+06 | 47302.2 | 0.0710713 | 2.28832 | 11.2829 | 1.9218 | 0.00260072 | 1.04154e-05 | 5.35197e-06 | 3(Loss) | true |
| simdjson (ondemand) | 738.41 | 0.0896895 | 7598.16ms | 108313 | 1280 | 2.01493e+07 | 139889 | 0.51049 | 6.75218 | 30.2684 | 4.26259 | 0.00332044 | 2.23672e-05 | 1.03794e-05 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 17041.2 | 0.0701889 | 1352.52ms | 108313 | 2560 | 46338 | 6061.5 | 0.12129 | 0.298537 | 1.40901 | 0.193273 | 0.000166315 | 5.16443e-06 | 2.41632e-06 | 1(Win) | true |
| Glaze | 4617.23 | 0.0844743 | 2988.53ms | 108313 | 4890 | 1.74645e+06 | 22371.7 | 0.0016928 | 1.09145 | 3.26324 | 0.411419 | 0.000272077 | 2.76843e-05 | 1.38204e-05 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 17300.7 | 0.0711734 | 1346.44ms | 108313 | 4890 | 88303.5 | 5970.59 | 0.0262919 | 0.293535 | 1.40369 | 0.192055 | 0.000188498 | 9.88387e-06 | 5.7283e-06 | 1(Win) | true |
| Glaze | 4736.36 | 0.0849834 | 2925.58ms | 108313 | 4890 | 1.67976e+06 | 21809 | 0.0333053 | 1.06809 | 3.21806 | 0.400866 | 0.000272283 | 1.23213e-05 | 6.37024e-06 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3556.98 | 0.0489914 | 5677.54ms | 183677 | 4890 | 2.8464e+06 | 49246.3 | 0.151442 | 1.41588 | 6.51196 | 1.319 | 0.00169722 | 2.34496e-05 | 1.35207e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2928.22 | 0.193549 | 6739.88ms | 183677 | 320 | 4.28976e+06 | 59820.7 | 0.0458245 | 1.72218 | 7.87446 | 1.30706 | 0.00185951 | 3.00119e-05 | 1.5057e-05 | 2(Loss) | true |
| Glaze | 2568.9 | 0.150013 | 7598.49ms | 183677 | 640 | 6.69658e+06 | 68187.9 | 0.0212282 | 1.96304 | 9.22448 | 1.72616 | 0.00316345 | 2.33256e-05 | 1.08547e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1167.11 | 0.058666 | 8065.17ms | 183677 | 2560 | 1.98474e+07 | 150088 | 0.0472057 | 4.27278 | 18.7635 | 2.62697 | 0.00234557 | 7.95448e-05 | 4.21851e-05 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4071.17 | 0.058188 | 5252.19ms | 183677 | 2560 | 1.60464e+06 | 43026.4 | 0.228921 | 1.2388 | 6.04556 | 1.21043 | 0.0014745 | 6.1504e-06 | 2.89656e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3270.45 | 0.0510889 | 6289.67ms | 183677 | 4890 | 3.66149e+06 | 53560.9 | 0.0993416 | 1.54074 | 7.40694 | 1.19825 | 0.0015503 | 1.67928e-05 | 1.10679e-05 | 2(Loss) | true |
| Glaze | 2762.41 | 0.0972059 | 7270.62ms | 183677 | 2560 | 9.72655e+06 | 63411.3 | 0.0535821 | 1.8201 | 8.79886 | 1.62813 | 0.00298013 | 1.81003e-05 | 1.2488e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1219.65 | 0.0858445 | 7887.88ms | 183677 | 1280 | 1.94569e+07 | 143621 | 0.195402 | 4.09553 | 18.3733 | 2.53785 | 0.00200401 | 2.5061e-05 | 1.45466e-05 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 19113 | 0.0558998 | 1812.89ms | 213963 | 4890 | 174161 | 10676.1 | 0.0707547 | 0.264453 | 1.21658 | 0.20705 | 0.000200681 | 4.05532e-06 | 1.94308e-06 | 1(Win) | true |
| Glaze | 4878.06 | 0.0473275 | 4945.95ms | 213963 | 4890 | 1.91654e+06 | 41830.3 | 0.302437 | 1.02964 | 3.63902 | 0.59779 | 0.000662711 | 9.25279e-06 | 4.75303e-06 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18910.9 | 0.0582639 | 1823.41ms | 213963 | 4890 | 193268 | 10790.1 | 0.06578 | 0.268077 | 1.21412 | 0.206494 | 0.000199875 | 3.45319e-06 | 1.383e-06 | 1(Win) | true |
| Glaze | 5564.19 | 0.083863 | 4440.39ms | 213963 | 2560 | 2.42133e+06 | 36672.2 | 0.175934 | 0.903277 | 3.61276 | 0.591747 | 0.000661574 | 9.68516e-06 | 5.65409e-06 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 814.966 | 0.151678 | 6681.97ms | 1834197 | 80 | 8.47904e+08 | 2.14638e+06 | 0.00420516 | 6.17057 | 25.3566 | 5.31781 | 0.0260732 | 0.081578 | 0.000208306 | 1(Win) | true |
| Jsonifier (two-stage) | 726.17 | 0.10523 | 7528.25ms | 1834197 | 80 | 5.14022e+08 | 2.40884e+06 | 0.327894 | 6.91608 | 30.9681 | 6.16508 | 0.0360267 | 0.144576 | 0.000339576 | 2(Loss) | true |
| Glaze | 692.994 | 0.194419 | 7858.11ms | 1834197 | 40 | 9.63322e+08 | 2.52416e+06 | 0.227279 | 7.21091 | 32.0075 | 6.4986 | 0.0353199 | 0.081955 | 0.000711279 | 3(Loss) | true |
| simdjson (ondemand) | 585.267 | 0.0742654 | 9299.07ms | 1834197 | 160 | 7.88274e+08 | 2.98877e+06 | 0.233285 | 8.56881 | 36.8572 | 6.23462 | 0.0413296 | 0.147268 | 0.000922689 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 893.76 | 0.0887917 | 6756.34ms | 1834197 | 160 | 4.83187e+08 | 1.95715e+06 | 0.0367506 | 5.64155 | 22.3471 | 4.61091 | 0.0254445 | 0.0552233 | 0.000882 | 1(Win) | true |
| Jsonifier (two-stage) | 795.888 | 0.0717898 | 7515.94ms | 1834197 | 160 | 3.98322e+08 | 2.19783e+06 | 0.155593 | 6.3308 | 27.9624 | 5.45964 | 0.035268 | 0.118611 | 0.00099533 | 2(Loss) | true |
| Glaze | 765.129 | 0.174292 | 7820.53ms | 1834197 | 30 | 4.76318e+08 | 2.28618e+06 | 0.117144 | 6.54575 | 28.9938 | 5.79291 | 0.0337341 | 0.0586992 | 0.00014306 | 3(Loss) | true |
| simdjson (ondemand) | 644.751 | 0.0614597 | 9145.95ms | 1834197 | 160 | 4.44845e+08 | 2.71303e+06 | 0.0262238 | 7.81276 | 33.8336 | 5.52835 | 0.0364625 | 0.118245 | 0.00284337 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1686.2 | 0.136112 | 6867.5ms | 1922245 | 40 | 8.75895e+07 | 1.08717e+06 | 0.0274871 | 2.95225 | 11.6806 | 1.31544 | 0.00419685 | 0.0567959 | 5.96048e-05 | 1(Win) | true |
| Glaze | 647.589 | 0.204321 | 8449.98ms | 1833577 | 80 | 2.4351e+09 | 2.70023e+06 | 0.403046 | 7.86325 | 16.012 | 0.996536 | 0.00117728 | 0.0490526 | 0.00140042 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1697.19 | 0.120878 | 6847.95ms | 1922245 | 80 | 1.36379e+08 | 1.08014e+06 | 0.143449 | 2.95181 | 11.6805 | 1.3154 | 0.00420912 | 0.0566593 | 5.25752e-05 | 1(Win) | true |
| Glaze | 645.639 | 0.144231 | 8447.1ms | 1833577 | 160 | 2.4415e+09 | 2.70838e+06 | 0.262984 | 7.86231 | 16.0113 | 0.996381 | 0.00115226 | 0.0489566 | 0.000624384 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2584.51 | 0.129784 | 8434.44ms | 7351818 | 80 | 9.91665e+08 | 2.71279e+06 | 0.157491 | 1.93429 | 8.61791 | 1.57514 | 0.00982893 | 0.0606588 | 0.000648273 | 1(Win) | true |
| Jsonifier | 2334.37 | 0.0795854 | 9333.27ms | 7351818 | 160 | 9.14192e+08 | 3.00349e+06 | 0.0273184 | 2.15656 | 8.94668 | 1.93546 | 0.00627468 | 0.0333633 | 0.00182598 | 2(Loss) | true |
| simdjson (ondemand) | 2131.86 | 0.345011 | 10254.2ms | 7351818 | 30 | 3.86242e+09 | 3.28879e+06 | 0.191233 | 2.35848 | 10.0979 | 1.59521 | 0.00992416 | 0.060708 | 0.00246251 | 3(Loss) | true |
| Glaze | 2093.19 | 0.131684 | 5039.36ms | 7351818 | 80 | 1.55643e+09 | 3.34954e+06 | 0.115408 | 2.3764 | 11.0338 | 2.24421 | 0.00916601 | 0.0330263 | 0.000624131 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2811.85 | 0.122 | 8451.04ms | 7351818 | 80 | 7.40319e+08 | 2.49347e+06 | 0.0787019 | 1.77786 | 7.86772 | 1.39901 | 0.00959113 | 0.0541208 | 0.000327062 | 1(Win) | true |
| Jsonifier | 2508.57 | 0.0733514 | 9339.99ms | 7351818 | 160 | 6.72472e+08 | 2.79492e+06 | 0.0293639 | 2.00129 | 8.1968 | 1.75955 | 0.00612709 | 0.0268038 | 0.00130452 | 2(Loss) | true |
| simdjson (ondemand) | 2326.83 | 0.0880251 | 10109.3ms | 7351818 | 160 | 1.12562e+09 | 3.01321e+06 | 0.0662545 | 2.16343 | 9.34243 | 1.4187 | 0.00878457 | 0.0535477 | 0.00199717 | 3(Loss) | true |
| Glaze | 2258.29 | 0.115519 | 5017.46ms | 7351818 | 80 | 1.02903e+09 | 3.10466e+06 | 0.0195213 | 2.21352 | 10.2822 | 2.0682 | 0.00874652 | 0.0272257 | 0.000490042 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6343.33 | 0.0857029 | 9546.81ms | 10018896 | 160 | 2.66634e+08 | 1.50627e+06 | 0.191505 | 0.790036 | 3.30089 | 0.514087 | 0.000895392 | 0.0248181 | 0.000191085 | 1(Win) | true |
| Glaze | 3681.03 | 0.11157 | 8018.75ms | 9930228 | 160 | 1.31824e+09 | 2.57271e+06 | 0.122105 | 1.36649 | 4.21672 | 0.484711 | 0.00107395 | 0.0412517 | 0.00134062 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6316.71 | 0.0782274 | 9546.97ms | 10018896 | 320 | 4.48049e+08 | 1.51262e+06 | 0.178906 | 0.789741 | 3.30086 | 0.51408 | 0.000897123 | 0.0247946 | 0.000323179 | 1(Win) | true |
| Glaze | 4062.56 | 0.189067 | 7292.99ms | 9930228 | 30 | 5.82736e+08 | 2.33109e+06 | 0.0607585 | 1.24 | 4.21647 | 0.484654 | 0.0010685 | 0.0219785 | 0.000187649 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 827.469 | 0.11604 | 6587.66ms | 1834197 | 40 | 2.40694e+08 | 2.11395e+06 | 0.241208 | 6.09095 | 24.8926 | 5.2043 | 0.0267569 | 0.0821469 | 0.000279795 | 1(Win) | true |
| Jsonifier (two-stage) | 722.82 | 0.100817 | 7535.87ms | 1834197 | 80 | 4.76196e+08 | 2.42e+06 | 0.0947471 | 6.94606 | 30.3969 | 6.0675 | 0.0363401 | 0.145361 | 0.000372431 | 2(Loss) | true |
| Glaze | 687.933 | 0.222056 | 7940.07ms | 1834197 | 40 | 1.27522e+09 | 2.54273e+06 | 0.0503277 | 7.26181 | 31.9796 | 6.48943 | 0.0352391 | 0.081963 | 0.000240105 | 3(Loss) | true |
| simdjson (ondemand) | 585.195 | 0.164966 | 9316.61ms | 1834197 | 30 | 7.29458e+08 | 2.98913e+06 | 0.339493 | 8.52253 | 36.8349 | 6.22554 | 0.0415955 | 0.147059 | 0.000485262 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 924.354 | 0.221985 | 6594.21ms | 1834197 | 30 | 5.29399e+08 | 1.89238e+06 | 0.0737288 | 5.43346 | 21.9122 | 4.50918 | 0.0259874 | 0.0560519 | 0.00018504 | 1(Win) | true |
| Jsonifier (two-stage) | 810.93 | 0.103025 | 7400.83ms | 1834197 | 160 | 7.90183e+08 | 2.15706e+06 | 0.00202238 | 6.15851 | 27.4153 | 5.37204 | 0.0355472 | 0.119526 | 0.000452112 | 2(Loss) | true |
| Glaze | 755.971 | 0.184378 | 7925.43ms | 1834197 | 40 | 7.28051e+08 | 2.31388e+06 | 0.238021 | 6.57908 | 28.9974 | 5.79359 | 0.0341691 | 0.0586711 | 0.000113796 | 3(Loss) | true |
| simdjson (ondemand) | 646.261 | 0.188412 | 9150.84ms | 1834197 | 30 | 7.80218e+08 | 2.70669e+06 | 0.0586289 | 7.74583 | 33.8388 | 5.52758 | 0.0366264 | 0.11868 | 0.000452405 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1717.06 | 0.0805768 | 6797.39ms | 1922245 | 160 | 1.1841e+08 | 1.06764e+06 | 0.338872 | 2.91758 | 11.6753 | 1.31543 | 0.00404745 | 0.0579546 | 9.53215e-05 | 1(Win) | true |
| Glaze | 635.796 | 0.134234 | 8576.41ms | 1833577 | 80 | 1.09038e+09 | 2.75031e+06 | 0.107206 | 7.90654 | 16.0115 | 0.996587 | 0.00106585 | 0.0821655 | 0.00037206 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1728.31 | 0.0616986 | 6766.18ms | 1922245 | 320 | 1.37049e+08 | 1.06069e+06 | 0.04787 | 2.91743 | 11.6751 | 1.31539 | 0.00404322 | 0.0578894 | 0.000159399 | 1(Win) | true |
| Glaze | 657.283 | 0.0765985 | 8273.07ms | 1833577 | 160 | 6.64437e+08 | 2.6604e+06 | 0.0375648 | 7.6589 | 16.0106 | 0.996384 | 0.0010427 | 0.0491213 | 0.000327863 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2563.32 | 0.0984126 | 8495.57ms | 7351818 | 160 | 1.15933e+09 | 2.73522e+06 | 0.190168 | 1.94401 | 8.47563 | 1.55091 | 0.00985778 | 0.0608103 | 0.0020133 | 1(Win) | true |
| Jsonifier | 2375.79 | 0.170751 | 9221.21ms | 7351818 | 30 | 7.61763e+08 | 2.95112e+06 | 0.10732 | 2.12187 | 8.81955 | 1.90041 | 0.00654535 | 0.0334329 | 0.000382005 | 2(Loss) | true |
| simdjson (ondemand) | 2130.17 | 0.111872 | 10289ms | 7351818 | 80 | 1.08467e+09 | 3.2914e+06 | 0.231371 | 2.34958 | 10.0914 | 1.59269 | 0.0100248 | 0.061218 | 0.00186621 | 3(Loss) | true |
| Glaze | 2115.73 | 0.0803364 | 10298.1ms | 7351818 | 160 | 1.134e+09 | 3.31387e+06 | 0.235582 | 2.34843 | 11.0267 | 2.24186 | 0.00913547 | 0.0332211 | 0.000332274 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2856.31 | 0.165821 | 8321.21ms | 7351818 | 40 | 6.627e+08 | 2.45465e+06 | 0.0325816 | 1.73775 | 7.73165 | 1.37734 | 0.00957953 | 0.0542801 | 0.000978363 | 1(Win) | true |
| Jsonifier | 2564.9 | 0.0751655 | 9228.7ms | 7351818 | 160 | 6.75468e+08 | 2.73353e+06 | 0.0673181 | 1.95932 | 8.07583 | 1.72687 | 0.00631348 | 0.0269254 | 0.00114767 | 2(Loss) | true |
| simdjson (ondemand) | 2329.23 | 0.16652 | 10142.6ms | 7351818 | 40 | 1.00498e+09 | 3.01011e+06 | 0.092597 | 2.14912 | 9.34412 | 1.41869 | 0.00876012 | 0.0535354 | 0.00282949 | 3(Loss) | true |
| Glaze | 2286.87 | 0.0817772 | 10300.3ms | 7351818 | 160 | 1.00575e+09 | 3.06587e+06 | 0.754425 | 2.18503 | 10.2822 | 2.06814 | 0.00883613 | 0.0273444 | 0.000360971 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6415.65 | 0.0959413 | 9457.86ms | 10018896 | 160 | 3.26656e+08 | 1.48929e+06 | 0.0300325 | 0.779317 | 3.3001 | 0.515419 | 0.000913531 | 0.0248168 | 0.000520088 | 1(Win) | true |
| Glaze | 2911.97 | 0.225546 | 10185.9ms | 9930228 | 160 | 8.60864e+09 | 3.25216e+06 | 1.89875 | 1.72414 | 4.2167 | 0.48474 | 0.00102791 | 0.0752885 | 0.0191364 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6395.65 | 0.136903 | 9504.69ms | 10018896 | 160 | 6.69297e+08 | 1.49395e+06 | 0.00241313 | 0.779898 | 3.30007 | 0.515412 | 0.000907583 | 0.0248568 | 0.000773836 | 1(Win) | true |
| Glaze | 4046.03 | 0.13501 | 7283.42ms | 9930228 | 160 | 1.59777e+09 | 2.34061e+06 | 0.00608852 | 1.24056 | 4.21632 | 0.484654 | 0.00103228 | 0.0219864 | 0.00086608 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1275.29 | 0.233086 | 9015.72ms | 461466 | 30 | 1.94096e+07 | 345089 | 0.126339 | 3.95812 | 14.7716 | 2.95412 | 0.0200601 | 0.0360279 | 0.000281133 | 1(Win) | true |
| Glaze | 1179.33 | 0.138735 | 9703.42ms | 461466 | 320 | 8.57683e+07 | 373167 | 0.0424287 | 4.21532 | 19.1613 | 3.78988 | 0.0137152 | 0.0282472 | 7.43216e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1128.1 | 0.182607 | 5059.62ms | 461466 | 80 | 4.05985e+07 | 390116 | 0.0410703 | 4.43668 | 19.7936 | 3.48866 | 0.0174478 | 0.0759147 | 8.71137e-05 | 3(Loss) | true |
| simdjson (ondemand) | 807.556 | 0.137733 | 7104.55ms | 461466 | 320 | 1.80284e+08 | 544963 | 0.104655 | 6.17318 | 25.5566 | 4.45156 | 0.0112439 | 0.0827659 | 0.000213233 | 4(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1818.1 | 0.0826742 | 8077.3ms | 461466 | 640 | 2.56308e+07 | 242059 | 0.145287 | 2.77199 | 10.3855 | 1.98171 | 0.0181579 | 0.00503308 | 3.18753e-05 | 1(Win) | true |
| Glaze | 1563.97 | 0.23057 | 9146.4ms | 461466 | 160 | 6.7352e+07 | 281393 | 0.0765175 | 3.2043 | 15.2074 | 2.89944 | 0.0114592 | 0.00765602 | 1.40314e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1543.67 | 0.0983642 | 9239.07ms | 461466 | 640 | 5.03301e+07 | 285093 | 0.100195 | 3.2514 | 15.414 | 2.51766 | 0.0153192 | 0.0249375 | 3.37545e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1016.54 | 0.168099 | 6419.99ms | 461466 | 320 | 1.69477e+08 | 432929 | 0.137402 | 4.89277 | 21.4662 | 3.52371 | 0.00343801 | 0.029557 | 6.81524e-05 | 4(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13289.2 | 0.0636536 | 4100.17ms | 461466 | 2560 | 1.13754e+06 | 33116.1 | 0.152476 | 0.378333 | 1.61175 | 0.233655 | 0.000574757 | 0.0091896 | 9.6635e-06 | 1(Win) | true |
| Glaze | 3540 | 0.161319 | 6760.63ms | 461466 | 2560 | 1.02963e+08 | 124319 | 0.0381764 | 1.40447 | 5.36878 | 0.791465 | 0.00992035 | 0.0425328 | 6.77841e-05 | 2(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13340 | 0.0440581 | 4094.05ms | 461466 | 4890 | 1.03307e+06 | 32990.1 | 0.195146 | 0.377228 | 1.61066 | 0.233413 | 0.000572898 | 0.00912543 | 9.4174e-06 | 1(Win) | true |
| Glaze | 3872.8 | 0.197111 | 6206.98ms | 461466 | 2560 | 1.28438e+08 | 113636 | 0.0880906 | 1.27913 | 5.35474 | 0.788156 | 0.00989266 | 0.0115357 | 3.04989e-05 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2186.19 | 0.125873 | 8328.26ms | 728486 | 320 | 5.12013e+07 | 317785 | 0.0117332 | 2.28926 | 10.8898 | 2.17591 | 0.00469563 | 0.0339901 | 6.29044e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1645.7 | 0.126259 | 5480.19ms | 728486 | 320 | 9.09111e+07 | 422154 | 0.141844 | 3.03564 | 13.2316 | 2.26739 | 0.0139126 | 0.0683072 | 0.000187911 | 2(Loss) | true |
| Glaze | 1521.8 | 0.103002 | 5935.43ms | 728486 | 320 | 7.0757e+07 | 456525 | 0.253833 | 3.30475 | 14.8046 | 2.94312 | 0.010053 | 0.0303928 | 0.000131862 | 3(Loss) | true |
| simdjson (ondemand) | 1222.54 | 0.117587 | 7347.76ms | 728486 | 640 | 2.85769e+08 | 568275 | 0.434124 | 4.08695 | 16.7 | 2.84359 | 0.00841788 | 0.0750478 | 0.000429881 | 4(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3189.7 | 0.0678646 | 7499.04ms | 728486 | 1280 | 2.79665e+07 | 217807 | 0.0464248 | 1.55987 | 8.11826 | 1.56153 | 0.00348393 | 0.00730758 | 2.36986e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2207.39 | 0.0843847 | 5002.41ms | 728486 | 640 | 4.51432e+07 | 314733 | 0.379952 | 2.26993 | 10.4563 | 1.65205 | 0.0119828 | 0.031909 | 5.07946e-05 | 2(Loss) | true |
| Glaze | 1869.15 | 0.183809 | 5714.8ms | 728486 | 80 | 3.73403e+07 | 371686 | 0.0039178 | 2.67305 | 12.3019 | 2.37954 | 0.00898231 | 0.010268 | 2.68022e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1534.93 | 0.108753 | 6659.13ms | 728486 | 640 | 1.55069e+08 | 452618 | 0.125351 | 3.25255 | 14.1046 | 2.2549 | 0.00277712 | 0.0330961 | 7.34614e-05 | 4(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14280.4 | 0.0708398 | 6392.12ms | 837491 | 1280 | 2.00928e+06 | 55929.2 | 0.11887 | 0.353295 | 1.39568 | 0.240997 | 0.000457396 | 0.0144848 | 1.01755e-05 | 1(Win) | true |
| Glaze | 3865.87 | 0.100024 | 5495.13ms | 837491 | 1280 | 5.46616e+07 | 206601 | 0.172018 | 1.30099 | 4.56914 | 0.770729 | 0.00635528 | 0.0574603 | 3.56067e-05 | 2(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14114.7 | 0.0714299 | 6463.68ms | 837491 | 2560 | 4.18231e+06 | 56585.9 | 0.0748198 | 0.358412 | 1.39509 | 0.240864 | 0.000457021 | 0.014363 | 2.59051e-05 | 1(Win) | true |
| Glaze | 4444.52 | 0.118054 | 9635.79ms | 837491 | 640 | 2.88039e+07 | 179703 | 0.139955 | 1.13197 | 4.56028 | 0.768648 | 0.00630956 | 0.0159499 | 2.62092e-05 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8268.73 | 0.0970567 | 6140.25ms | 466906 | 1280 | 3.49657e+06 | 53850.6 | 0.0548135 | 0.605657 | 3.03831 | 0.415921 | 0.000966848 | 6.07389e-06 | 2.59688e-06 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 8257.24 | 0.0964258 | 6136.76ms | 466906 | 1280 | 3.46088e+06 | 53925.6 | 0.10715 | 0.605409 | 3.0372 | 0.415679 | 0.000961064 | 1.13329e-05 | 6.2362e-06 | 1(Tie) | true |
| simdjson (ondemand) | 6888.56 | 0.046952 | 7230.8ms | 466906 | 2560 | 2.35804e+06 | 64640 | 0.00176576 | 0.7303 | 3.47913 | 0.379256 | 0.000790122 | 1.69232e-05 | 6.05214e-06 | 3(Loss) | true |
| Glaze | 3410.18 | 0.0606945 | 7067.17ms | 466906 | 1280 | 8.03924e+06 | 130573 | 0.0987779 | 1.48051 | 5.74285 | 0.996691 | 0.00171966 | 2.62081e-05 | 1.84476e-05 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8438.42 | 0.0481027 | 6160.86ms | 466906 | 4890 | 3.15053e+06 | 52767.7 | 0.00248028 | 0.59483 | 3.00306 | 0.407714 | 0.000957639 | 9.3414e-06 | 5.66011e-06 | 1(Win) | true |
| Jsonifier | 8331.65 | 0.0693299 | 6193.93ms | 466906 | 2560 | 3.51462e+06 | 53443.9 | 0.157917 | 0.595742 | 3.00409 | 0.407932 | 0.000961443 | 1.36855e-05 | 8.84479e-06 | 2(Loss) | true |
| simdjson (ondemand) | 7046.57 | 0.0700793 | 7134.65ms | 466906 | 1280 | 2.51011e+06 | 63190.5 | 0.193396 | 0.714296 | 3.4401 | 0.371267 | 0.000792242 | 9.67473e-06 | 3.12563e-06 | 3(Loss) | true |
| Glaze | 3441.27 | 0.080177 | 7040.85ms | 466906 | 640 | 6.88813e+06 | 129393 | 0.022866 | 1.46075 | 5.69562 | 0.986105 | 0.00166025 | 1.95435e-05 | 1.52734e-05 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9475.99 | 0.136674 | 7158.63ms | 631514 | 640 | 4.8291e+06 | 63556.3 | 0.00129805 | 0.529012 | 2.7258 | 0.322801 | 0.00068771 | 5.86661e-05 | 5.57193e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 9351.28 | 0.0947613 | 7170.27ms | 631514 | 1280 | 4.76756e+06 | 64403.9 | 0.225153 | 0.530065 | 2.72581 | 0.322797 | 0.000686355 | 9.09199e-05 | 8.92449e-06 | 2(Loss) | true |
| simdjson (ondemand) | 8199.05 | 0.0871008 | 8124ms | 631514 | 320 | 1.30988e+06 | 73454.6 | 0.0391125 | 0.616096 | 2.90711 | 0.296111 | 0.000609725 | 0.00120972 | 8.35294e-06 | 3(Loss) | true |
| Glaze | 4029.07 | 0.0398701 | 8016.79ms | 631514 | 2560 | 9.09266e+06 | 149478 | 0.119126 | 1.24986 | 5.34914 | 0.945107 | 0.00132524 | 6.29953e-05 | 7.86676e-06 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 9575.5 | 0.0985072 | 7164.39ms | 631514 | 1280 | 4.91348e+06 | 62895.8 | 0.0754133 | 0.522068 | 2.7008 | 0.316972 | 0.000680986 | 7.07848e-05 | 6.25357e-06 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 9554.46 | 0.0991263 | 7164.21ms | 631514 | 1280 | 4.99737e+06 | 63034.3 | 0.362304 | 0.521797 | 2.7008 | 0.316975 | 0.000678429 | 5.29902e-05 | 5.8577e-06 | 1(Tie) | true |
| simdjson (ondemand) | 8372.67 | 0.0470711 | 8019.13ms | 631514 | 2560 | 2.93486e+06 | 71931.5 | 0.142679 | 0.601618 | 2.88015 | 0.290636 | 0.000594209 | 0.000754579 | 7.55439e-06 | 3(Loss) | true |
| Glaze | 4065.49 | 0.0419819 | 7989.79ms | 631514 | 2560 | 9.90157e+06 | 148139 | 0.116619 | 1.24005 | 5.31445 | 0.937357 | 0.00124985 | 6.72349e-05 | 1.57527e-05 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1965.77 | 0.190292 | 5991.3ms | 466906 | 320 | 5.94547e+07 | 226515 | 0.0214049 | 2.56165 | 7.17524 | 1.3693 | 0.0108946 | 0.01641 | 6.03307e-05 | 1(Win) | true |
| Glaze | 1838.26 | 0.0848186 | 6401.12ms | 466906 | 1280 | 5.40306e+07 | 242228 | 0.183132 | 2.73932 | 10.0587 | 1.80154 | 0.0128194 | 0.0142171 | 6.92357e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1550.34 | 0.103214 | 7531.62ms | 466906 | 1280 | 1.12484e+08 | 287211 | 0.0572083 | 3.23615 | 9.63702 | 1.56891 | 0.0205105 | 0.0307935 | 0.000170133 | 3(Loss) | true |
| simdjson (ondemand) | 920.074 | 0.208716 | 6266.68ms | 466906 | 160 | 1.63247e+08 | 483957 | 0.0653092 | 5.44828 | 18.6908 | 3.16588 | 0.0138591 | 0.0413309 | 0.000862647 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2535.59 | 0.245842 | 5435.71ms | 466906 | 320 | 5.96436e+07 | 175610 | 0.0669145 | 1.97887 | 5.68978 | 1.0287 | 0.00779611 | 0.00194046 | 3.67646e-05 | 1(Win) | true |
| Glaze | 2309.31 | 0.132282 | 5789.73ms | 466906 | 640 | 4.1637e+07 | 192818 | 0.151838 | 2.17408 | 8.57406 | 1.45943 | 0.00983049 | 0.0015546 | 6.00864e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1927.85 | 0.117855 | 6923.56ms | 466906 | 1280 | 9.48461e+07 | 230971 | 0.897855 | 2.61011 | 8.15077 | 1.22821 | 0.0162624 | 0.00533167 | 7.65244e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1036.86 | 0.103147 | 5914.02ms | 466906 | 640 | 1.25578e+08 | 429448 | 0.173433 | 4.81106 | 17.2834 | 2.8421 | 0.00982637 | 0.0102005 | 0.000109243 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16383.2 | 0.182108 | 3539.66ms | 475954 | 2560 | 6.51678e+06 | 27705.5 | 0.41564 | 0.307474 | 1.0967 | 0.142875 | 0.000281795 | 0.000405102 | 1.35608e-05 | 1(Win) | true |
| Glaze | 5977.93 | 0.161588 | 8384.81ms | 475954 | 4890 | 7.36133e+07 | 75930.1 | 0.175052 | 0.841445 | 2.36401 | 0.337293 | 0.000355067 | 0.0152814 | 8.95766e-05 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16410.7 | 0.121332 | 3535.49ms | 475954 | 4890 | 5.5073e+06 | 27659.2 | 0.108316 | 0.305987 | 1.0955 | 0.14261 | 0.000286175 | 0.000331358 | 1.04528e-05 | 1(Win) | true |
| Glaze | 7022 | 0.610639 | 7302.02ms | 475954 | 320 | 4.98572e+07 | 64640.4 | 0.111844 | 0.712801 | 2.35134 | 0.334375 | 0.000335537 | 0.0017415 | 2.03933e-05 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2482.61 | 0.135253 | 6385.86ms | 631514 | 1280 | 1.37802e+08 | 242591 | 0.126394 | 2.01638 | 6.13865 | 1.14496 | 0.00846648 | 0.0199383 | 0.000390287 | 1(Win) | true |
| Glaze STATISTICAL TIE | 2020.92 | 0.145068 | 7864.66ms | 631514 | 160 | 2.99044e+07 | 298013 | 0.00361785 | 2.49754 | 9.08613 | 1.66303 | 0.0106894 | 0.0152984 | 0.00012277 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2014.71 | 0.0989061 | 7882.97ms | 631514 | 1280 | 1.11891e+08 | 298931 | 0.0322408 | 2.4986 | 7.6225 | 1.19053 | 0.0163601 | 0.0349132 | 0.000142731 | 2(Tie) | true |
| simdjson (ondemand) | 1220.75 | 0.189213 | 6405.98ms | 631514 | 160 | 1.39423e+08 | 493350 | 0.185705 | 4.09851 | 14.1548 | 2.35676 | 0.0103974 | 0.0428677 | 0.000189376 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3175.02 | 0.201544 | 5843.05ms | 631514 | 640 | 9.35393e+07 | 189687 | 0.054097 | 1.57967 | 5.03876 | 0.892976 | 0.00617154 | 0.00321537 | 0.000103721 | 1(Win) | true |
| Jsonifier (two-stage) | 2469.27 | 0.22319 | 7249.64ms | 631514 | 320 | 9.48263e+07 | 243902 | 0.0286878 | 2.03945 | 6.5217 | 0.938339 | 0.0134089 | 0.0099679 | 7.30783e-05 | 2(Loss) | true |
| Glaze | 2426.67 | 0.183398 | 7307.51ms | 631514 | 320 | 6.62951e+07 | 248183 | 0.190511 | 2.06049 | 7.98926 | 1.41163 | 0.00833018 | 0.00272915 | 2.93689e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1369.47 | 0.258221 | 6063.7ms | 631514 | 80 | 1.03166e+08 | 439775 | 0.429014 | 3.63315 | 13.1152 | 2.11736 | 0.00758079 | 0.0135928 | 2.91363e-05 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16334.8 | 0.184389 | 4972.69ms | 716365 | 2560 | 1.52246e+07 | 41823.4 | 0.338771 | 0.308134 | 1.07356 | 0.170528 | 0.000213911 | 0.0035809 | 1.71722e-05 | 1(Win) | true |
| Glaze | 4334.19 | 0.109838 | 8503.63ms | 716365 | 2560 | 7.67354e+07 | 157626 | 0.0298735 | 1.16007 | 2.81739 | 0.463499 | 0.000548059 | 0.047651 | 6.81511e-05 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16208.5 | 0.230746 | 4972.46ms | 716365 | 1280 | 1.21078e+07 | 42149.5 | 0.00168112 | 0.306912 | 1.0728 | 0.170355 | 0.000210796 | 0.00349673 | 8.47159e-06 | 1(Win) | true |
| Glaze | 5369.69 | 0.19383 | 6919.66ms | 716365 | 1280 | 7.78437e+07 | 127229 | 0.33222 | 0.936324 | 2.80754 | 0.461218 | 0.000598923 | 0.00504337 | 3.21578e-05 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2971.06 | 0.292721 | 822.174ms | 2632 | 640 | 3914.16 | 844.841 | 0.030322 | 1.78508 | 6.70441 | 1.32713 | 0.00100565 | 6.53021e-05 | 2.31525e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2089.59 | 0.191046 | 857.915ms | 2632 | 1280 | 6741.16 | 1201.22 | 0.00162592 | 2.49805 | 10.2698 | 1.66869 | 0.000788077 | 9.73594e-05 | 2.34494e-05 | 2(Loss) | true |
| Glaze | 1962.91 | 0.132921 | 879.133ms | 2632 | 2560 | 7396.07 | 1278.75 | 0.0392685 | 2.65307 | 11.3583 | 2.13336 | 0.00175811 | 3.78455e-05 | 9.35007e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1382.35 | 0.23832 | 924.848ms | 2632 | 640 | 11985 | 1815.8 | 0.00808805 | 3.73693 | 12.9616 | 2.22341 | 0.00454324 | 7.77688e-05 | 2.84954e-05 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3621.13 | 0.316964 | 806.829ms | 2632 | 640 | 3089.47 | 693.173 | 0.133849 | 1.47471 | 5.74772 | 1.08055 | 0.000797279 | 6.8864e-05 | 1.12794e-05 | 1(Win) | true |
| Glaze | 2517.54 | 0.156965 | 840.972ms | 2632 | 2560 | 6269.96 | 997.033 | 0.0354834 | 2.08408 | 9.47948 | 1.69947 | 0.00145193 | 3.93296e-05 | 7.12386e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2392.85 | 0.299058 | 850.204ms | 2632 | 1280 | 12596.8 | 1048.99 | 0.149549 | 2.18323 | 9.31307 | 1.42211 | 0.000780953 | 5.55067e-05 | 9.49848e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1654.43 | 0.0940584 | 901.949ms | 2632 | 4890 | 9958.18 | 1517.18 | 0.27592 | 3.12844 | 11.2223 | 1.82257 | 0.00176101 | 9.25373e-05 | 2.73494e-05 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9960.84 | 0.266337 | 758.418ms | 2632 | 4890 | 2202.68 | 251.994 | 0.155192 | 0.584121 | 1.93579 | 0.308511 | 0.000383513 | 3.28659e-05 | 3.34098e-06 | 1(Win) | true |
| Glaze | 3372.09 | 0.141697 | 810.782ms | 2632 | 4890 | 5440.09 | 744.366 | 0.0322116 | 1.5674 | 4.81345 | 0.75266 | 0.000391905 | 7.24915e-05 | 8.77978e-06 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11335.6 | 0.247623 | 750.867ms | 2632 | 4890 | 1470.2 | 221.433 | 0.241082 | 0.526028 | 1.7405 | 0.263678 | 0.000381882 | 3.07681e-05 | 7.69202e-06 | 1(Win) | true |
| Glaze | 3634.45 | 0.138255 | 795.496ms | 2632 | 4890 | 4458.27 | 690.634 | 0.180519 | 1.47134 | 4.30509 | 0.647416 | 0.000385145 | 4.05579e-05 | 7.38123e-06 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3032.47 | 0.133309 | 841.773ms | 3370 | 4890 | 9761.03 | 1059.82 | 0.19631 | 1.72734 | 6.76766 | 1.33383 | 0.000622963 | 4.95167e-05 | 1.4321e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2463.88 | 0.116411 | 871.228ms | 3370 | 4890 | 11275 | 1304.4 | 0.336279 | 2.09595 | 8.60208 | 1.38368 | 0.000639408 | 5.90438e-05 | 1.40176e-05 | 2(Loss) | true |
| Glaze | 2057.57 | 0.13017 | 912.624ms | 3370 | 2560 | 10583 | 1561.98 | 0.0940196 | 2.52015 | 10.7682 | 2.06172 | 0.00176581 | 6.78088e-05 | 2.83986e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1712.34 | 0.207021 | 933.104ms | 3370 | 1280 | 19325.1 | 1876.9 | 0.00137359 | 3.00949 | 10.5125 | 1.7724 | 0.00370456 | 5.4247e-05 | 9.273e-06 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3466.43 | 0.218667 | 841.661ms | 3370 | 2560 | 10522 | 927.145 | 0.24377 | 1.49612 | 6.01972 | 1.14127 | 0.000602397 | 3.12964e-05 | 5.5638e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2819.08 | 0.132732 | 858.68ms | 3370 | 4890 | 11197.2 | 1140.05 | 0.130137 | 1.8572 | 7.8549 | 1.1911 | 0.000604213 | 6.3777e-05 | 1.38962e-05 | 2(Loss) | true |
| Glaze | 2521.02 | 0.155483 | 870.489ms | 3370 | 30 | 117.868 | 1274.83 | 0.023538 | 2.07004 | 9.29733 | 1.72285 | 0.00115727 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2069.82 | 0.372967 | 905.809ms | 3370 | 30 | 1006.13 | 1552.73 | 0.178498 | 2.46147 | 9.04481 | 1.4362 | 0.00135509 | 3.95648e-05 | 0 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10145.1 | 0.393384 | 764.16ms | 3643 | 2560 | 4646 | 342.454 | 0.166146 | 0.558376 | 1.82075 | 0.309361 | 0.000281469 | 3.18462e-05 | 5.68299e-06 | 1(Win) | true |
| Glaze | 3572.62 | 0.157172 | 834.309ms | 3682 | 4890 | 11669.6 | 982.872 | 0.141699 | 1.46746 | 4.48289 | 0.745247 | 0.000327298 | 4.47654e-05 | 6.2205e-06 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11975.3 | 0.262995 | 759.008ms | 3643 | 4890 | 2846.76 | 290.118 | 0.0324627 | 0.482461 | 1.66758 | 0.272303 | 0.000276183 | 3.5814e-05 | 8.13954e-06 | 1(Win) | true |
| Glaze | 3751.85 | 0.160275 | 830.366ms | 3682 | 4890 | 11003.2 | 935.918 | 0.237403 | 1.39184 | 4.19772 | 0.680609 | 0.0002802 | 3.77118e-05 | 1.0386e-05 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 862.754 | 0.0988363 | 1249.41ms | 4630 | 1280 | 32751.5 | 5117.93 | 0.0113584 | 5.89663 | 27.4123 | 5.65486 | 0.00669175 | 0.000105629 | 4.47152e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 793.991 | 0.385616 | 1306.14ms | 4630 | 80 | 36790.2 | 5561.16 | 0.13939 | 6.41578 | 30.2151 | 6.11728 | 0.00677916 | 5.12959e-05 | 1.34989e-05 | 2(Loss) | true |
| simdjson (ondemand) | 751.243 | 0.178304 | 1332.15ms | 4630 | 640 | 70291.7 | 5877.61 | 0.0159212 | 6.75798 | 31.5065 | 5.5054 | 0.00247671 | 7.4919e-05 | 2.53105e-05 | 3(Loss) | true |
| Glaze | 742.702 | 0.0952151 | 1335.52ms | 4630 | 2560 | 82032.3 | 5945.2 | 0.0181442 | 6.82365 | 31.3341 | 6.07668 | 0.00391005 | 7.57627e-05 | 1.94891e-05 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1046.39 | 0.0760781 | 1251.79ms | 4630 | 4890 | 50397.2 | 4219.77 | 0.156096 | 4.82977 | 23.014 | 4.63348 | 0.00469478 | 4.77017e-05 | 1.09537e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 943.188 | 0.105778 | 1302.1ms | 4630 | 2560 | 62775.8 | 4681.47 | 0.0526483 | 5.39089 | 25.8164 | 5.0959 | 0.00559901 | 4.89336e-05 | 1.15585e-05 | 2(Loss) | true |
| Glaze | 877.524 | 0.122927 | 1339.16ms | 4630 | 1280 | 48972.2 | 5031.78 | 0.0154928 | 5.80148 | 26.8613 | 5.03845 | 0.00287038 | 5.5683e-05 | 1.48488e-05 | 3(Loss) | true |
| simdjson (ondemand) | 864.805 | 0.111433 | 1351.96ms | 4630 | 2560 | 82869.8 | 5105.79 | 0.330232 | 5.85018 | 27.94 | 4.68683 | 0.00218472 | 9.56736e-05 | 4.21841e-05 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1547.98 | 0.141925 | 1028.29ms | 4630 | 2560 | 41955.8 | 2852.43 | 0.195489 | 3.25654 | 10.6786 | 0.804968 | 0.000320009 | 4.31965e-05 | 1.51863e-05 | 1(Win) | true |
| Glaze | 961.099 | 0.0720191 | 1203.78ms | 4630 | 160 | 1751.63 | 4594.23 | 0.382032 | 5.31037 | 9.80821 | 0.685961 | 0.000302376 | 8.63931e-05 | 2.96976e-05 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1578.57 | 0.429192 | 1018.62ms | 4630 | 320 | 46119.8 | 2797.16 | 0.0808203 | 3.19202 | 10.5693 | 0.780562 | 0.000278078 | 1.34989e-05 | 0 | 1(Win) | true |
| Glaze | 981.821 | 0.0406646 | 1186.89ms | 4630 | 4890 | 16354.6 | 4497.27 | 0.0768252 | 5.15984 | 9.27779 | 0.568043 | 0.000259356 | 6.35139e-05 | 2.87977e-05 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1830.05 | 0.104721 | 1346.59ms | 11579 | 1280 | 51108.6 | 6034.03 | 0.0533019 | 2.75317 | 12.7431 | 2.44607 | 0.0031586 | 3.2926e-05 | 1.57208e-05 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1782.45 | 0.148519 | 1368.51ms | 11579 | 1280 | 108363 | 6195.16 | 0.049951 | 2.84115 | 13.1841 | 2.20477 | 0.0010313 | 6.47724e-05 | 2.90127e-05 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1781.17 | 0.154184 | 1368.17ms | 11579 | 1280 | 116956 | 6199.62 | 0.0353601 | 2.81406 | 13.0283 | 2.74808 | 0.00407608 | 3.21838e-05 | 1.08629e-05 | 2(Tie) | true |
| Glaze | 1541.91 | 0.156079 | 1469.21ms | 11579 | 640 | 79963.2 | 7161.62 | 0.142571 | 3.28982 | 14.9672 | 2.8974 | 0.00464216 | 2.65837e-05 | 8.63632e-06 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2148.43 | 0.103285 | 1343.8ms | 11579 | 30 | 845.454 | 5139.83 | 0.142473 | 2.32958 | 10.9944 | 2.0405 | 0.00243256 | 8.34845e-05 | 4.31816e-05 | 1(Win) | true |
| Jsonifier | 2062.74 | 0.258624 | 1367.08ms | 11579 | 320 | 61339.4 | 5353.36 | 0.208598 | 2.42394 | 11.2817 | 2.34295 | 0.00329368 | 1.26846e-05 | 8.09655e-07 | 2(Loss) | true |
| simdjson (ondemand) | 2039.4 | 0.153481 | 1382.67ms | 11579 | 30 | 2071.9 | 5414.63 | 0.0110799 | 2.49885 | 11.8975 | 1.90707 | 0.00144227 | 3.16665e-05 | 2.01514e-05 | 3(Loss) | true |
| Glaze | 1743.6 | 0.0981154 | 1472.79ms | 11579 | 2560 | 98846.8 | 6333.21 | 0.428116 | 2.86944 | 13.1969 | 2.48683 | 0.00373501 | 2.45595e-05 | 5.80253e-06 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4295.67 | 0.0881981 | 1074.29ms | 14795 | 4890 | 41038.9 | 3284.61 | 0.0506516 | 1.18518 | 3.79263 | 0.387834 | 0.000563295 | 2.54743e-05 | 1.14586e-05 | 1(Win) | true |
| Glaze | 3613.13 | 0.093728 | 1132.22ms | 14795 | 4890 | 65510.5 | 3905.09 | 0.155226 | 1.40868 | 4.43866 | 0.530652 | 0.00099691 | 2.43547e-05 | 7.45015e-06 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4381.52 | 0.178376 | 1065.53ms | 14795 | 1280 | 42234.1 | 3220.26 | 0.0553203 | 1.1608 | 3.75735 | 0.37952 | 0.00049003 | 3.18942e-05 | 1.66336e-05 | 1(Win) | true |
| Glaze | 3828.64 | 0.135301 | 1108ms | 14795 | 2560 | 63647.7 | 3685.28 | 0.217243 | 1.33125 | 4.24475 | 0.486786 | 0.000965011 | 1.16435e-05 | 3.27391e-06 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1673.62 | 0.173331 | 920.371ms | 3223 | 4890 | 49553.1 | 1836.56 | 0.711133 | 3.07925 | 11.5991 | 2.24853 | 0.00110536 | 6.56072e-05 | 1.86543e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1358.77 | 0.264463 | 964.861ms | 3223 | 1280 | 45810.6 | 2262.11 | 0.0949615 | 3.78765 | 15.0292 | 2.61713 | 0.00104789 | 0.000115382 | 4.53285e-05 | 2(Loss) | true |
| Glaze | 1276.37 | 0.410922 | 978.229ms | 3223 | 640 | 62670.4 | 2408.14 | 0.25738 | 4.02116 | 15.3968 | 2.92864 | 0.00147718 | 3.5875e-05 | 2.90878e-06 | 3(Loss) | true |
| simdjson (ondemand) | 968.383 | 0.231778 | 1056.96ms | 3223 | 1280 | 69275.8 | 3174.05 | 0.0184637 | 5.28191 | 19.5389 | 3.12566 | 0.00221189 | 0.00022737 | 0.000127502 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2163.66 | 0.228486 | 903.445ms | 3223 | 40 | 421.426 | 1420.6 | 0.0515947 | 2.40512 | 9.63109 | 1.76792 | 0.00113249 | 1.55135e-05 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1586.18 | 0.14131 | 953.164ms | 3223 | 4890 | 36666.6 | 1937.79 | 0.259576 | 3.23974 | 13.4307 | 2.21129 | 0.00104642 | 9.66976e-05 | 2.85524e-05 | 2(Loss) | true |
| Glaze | 1569.35 | 0.177243 | 955.604ms | 3223 | 2560 | 30850.4 | 1958.58 | 0.0429386 | 3.2789 | 13.4353 | 2.45206 | 0.00109128 | 7.79311e-05 | 2.48458e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1090.93 | 0.163029 | 1043.84ms | 3223 | 2560 | 54012.9 | 2817.5 | 0.057889 | 4.69617 | 17.9255 | 2.72231 | 0.00187447 | 8.96874e-05 | 2.35126e-05 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6317.55 | 0.401122 | 783.927ms | 3223 | 2560 | 9750.25 | 486.532 | 0.218226 | 0.867125 | 2.69749 | 0.330127 | 0.000315603 | 5.26004e-05 | 1.38167e-05 | 1(Win) | true |
| Glaze | 2769.95 | 0.243884 | 848.255ms | 3223 | 2560 | 18749.3 | 1109.66 | 0.387099 | 1.88427 | 5.19392 | 0.774124 | 0.000361416 | 8.7627e-05 | 2.89666e-05 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6905.94 | 0.283767 | 782.661ms | 3223 | 4890 | 7800.25 | 445.08 | 0.205634 | 0.791533 | 2.53677 | 0.292585 | 0.000311729 | 4.9364e-05 | 1.05961e-05 | 1(Win) | true |
| Glaze | 3291.82 | 0.195532 | 827.268ms | 3223 | 4890 | 16300.2 | 933.736 | 0.591891 | 1.59524 | 4.65095 | 0.652498 | 0.000324737 | 8.70532e-05 | 3.63568e-05 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2403.03 | 0.186749 | 975.713ms | 5839 | 2560 | 47942.1 | 2317.28 | 0.360416 | 2.13214 | 8.40144 | 1.67666 | 0.000603699 | 4.47556e-05 | 1.15736e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2237.1 | 0.277251 | 989.673ms | 5839 | 1280 | 60962.5 | 2489.16 | 0.453252 | 2.28205 | 9.07827 | 1.5042 | 0.000706724 | 4.91041e-05 | 1.44502e-05 | 2(Loss) | true |
| Glaze | 1755.02 | 0.165903 | 1060.31ms | 5839 | 2560 | 70935.4 | 3172.9 | 0.539831 | 2.90941 | 11.2622 | 2.17503 | 0.00185164 | 4.29493e-05 | 1.35806e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1688.42 | 0.121969 | 1075ms | 5839 | 4890 | 79127.1 | 3298.05 | 0.143871 | 3.01201 | 11.317 | 1.75184 | 0.00103286 | 5.21492e-05 | 1.48147e-05 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2782.72 | 0.166471 | 961.777ms | 5839 | 40 | 443.887 | 2001.1 | 0.0815552 | 1.81999 | 7.51858 | 1.45265 | 0.000787806 | 2.99709e-05 | 4.28156e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2643.82 | 0.221018 | 975.781ms | 5839 | 30 | 650.116 | 2106.23 | 0.0696831 | 1.95073 | 8.19592 | 1.28018 | 0.000622253 | 6.27961e-05 | 1.14175e-05 | 2(Loss) | true |
| Glaze | 1985.43 | 0.171994 | 1040.82ms | 5839 | 2560 | 59570.8 | 2804.68 | 0.19148 | 2.57427 | 10.3523 | 1.94622 | 0.00152959 | 2.7228e-05 | 2.67597e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1893.9 | 0.247453 | 1059.04ms | 5839 | 1280 | 67757.8 | 2940.23 | 0.174823 | 2.69548 | 10.4275 | 1.52869 | 0.000925217 | 4.56253e-05 | 1.4584e-05 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9306.09 | 0.260169 | 809.026ms | 6938 | 4890 | 16732.3 | 710.996 | 0.692608 | 0.575032 | 1.88383 | 0.280196 | 0.000146197 | 3.37491e-05 | 1.22027e-05 | 1(Win) | true |
| Glaze | 3366.91 | 0.177413 | 941.53ms | 6960 | 4890 | 59818.5 | 1971.41 | 0.0754347 | 1.52342 | 4.22989 | 0.721983 | 0.000314094 | 4.47782e-05 | 1.13121e-05 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10036.4 | 0.28625 | 805.364ms | 6938 | 2560 | 9116.75 | 659.257 | 0.450589 | 0.532686 | 1.81162 | 0.263332 | 0.000145541 | 1.66092e-05 | 2.92772e-06 | 1(Win) | true |
| Glaze | 3481.71 | 0.171637 | 933.574ms | 6960 | 4890 | 52355.6 | 1906.41 | 0.389256 | 1.48022 | 3.8717 | 0.645259 | 0.000295348 | 3.58755e-05 | 1.43678e-05 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2181.4 | 0.227588 | 948.86ms | 4857 | 2560 | 59786.8 | 2123.41 | 0.577831 | 2.35719 | 8.91497 | 1.77201 | 0.000922959 | 0.000207416 | 0.00014179 | 1(Win) | true |
| Glaze | 1684.39 | 0.10461 | 1018.13ms | 4857 | 4890 | 40467 | 2749.95 | 0.37616 | 3.04537 | 12.1609 | 2.33069 | 0.00111146 | 7.95344e-05 | 2.93044e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1626.35 | 0.152018 | 1024.94ms | 4857 | 4890 | 91665.6 | 2848.09 | 0.0641324 | 3.15354 | 12.7797 | 2.16114 | 0.00106279 | 0.000115786 | 5.00616e-05 | 3(Loss) | true |
| simdjson (ondemand) | 780.882 | 0.188342 | 1335.37ms | 4857 | 1280 | 159761 | 5931.75 | 0.403338 | 6.5043 | 23.3531 | 3.89623 | 0.00328537 | 0.000105518 | 3.57088e-05 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3025.22 | 0.167226 | 914.717ms | 4857 | 4890 | 32058.1 | 1531.13 | 0.146253 | 1.71685 | 6.7134 | 1.26848 | 0.000764229 | 8.31553e-05 | 3.30516e-05 | 1(Win) | true |
| Glaze | 2409.55 | 0.124764 | 954.533ms | 4857 | 4890 | 28129 | 1922.35 | 0.239307 | 2.14331 | 9.30966 | 1.68973 | 0.00120102 | 5.98297e-05 | 1.77258e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2053.32 | 0.208562 | 989.908ms | 4857 | 2560 | 56667.6 | 2255.86 | 0.0455031 | 2.50434 | 10.5746 | 1.65761 | 0.000793635 | 7.05329e-05 | 2.47709e-05 | 3(Loss) | true |
| simdjson (ondemand) | 890.696 | 0.0904044 | 1287.06ms | 4857 | 4890 | 108085 | 5200.42 | 0.0176257 | 5.66888 | 21.0669 | 3.38625 | 0.00298206 | 6.70716e-05 | 2.08415e-05 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9937.92 | 0.290838 | 785.105ms | 4857 | 4890 | 8985.8 | 466.093 | 0.334481 | 0.549581 | 1.75705 | 0.269714 | 0.000208373 | 3.11569e-05 | 9.97864e-06 | 1(Win) | true |
| Glaze | 3073.26 | 0.190589 | 889.004ms | 4857 | 4890 | 40349.9 | 1507.2 | 0.762319 | 1.66868 | 4.13959 | 0.628578 | 0.000410514 | 5.47352e-05 | 1.30522e-05 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11205.4 | 0.343193 | 777.1ms | 4857 | 2560 | 5152.25 | 413.371 | 0.214306 | 0.495142 | 1.64237 | 0.241919 | 0.000206693 | 1.60046e-05 | 3.45828e-06 | 1(Win) | true |
| Glaze | 3706.4 | 0.286159 | 859.654ms | 4857 | 2560 | 32740.7 | 1249.73 | 0.31034 | 1.40257 | 3.68582 | 0.525428 | 0.0002194 | 3.17679e-05 | 8.12294e-06 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2561.23 | 0.22227 | 994.577ms | 6701 | 160 | 4921.12 | 2495.12 | 0.0678365 | 2.00787 | 7.91815 | 1.54731 | 0.00110898 | 3.91733e-05 | 1.11924e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2129.23 | 0.251302 | 1043.54ms | 6701 | 1280 | 72817.2 | 3001.35 | 0.224517 | 2.38382 | 9.78518 | 1.60954 | 0.00117695 | 6.93693e-05 | 2.26179e-05 | 2(Loss) | true |
| Glaze | 1892.55 | 0.110433 | 1076.03ms | 6701 | 4890 | 67997.8 | 3376.7 | 0.034271 | 2.69637 | 11.2515 | 2.21109 | 0.00142148 | 6.23171e-05 | 2.32545e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1049.14 | 0.129548 | 1352.69ms | 6701 | 2560 | 159409 | 6091.22 | 0.096961 | 4.79646 | 17.3144 | 2.84301 | 0.00218391 | 7.62479e-05 | 2.68733e-05 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3485.69 | 0.214204 | 952.652ms | 6701 | 80 | 1233.81 | 1833.38 | 0.258416 | 1.48544 | 6.14953 | 1.14565 | 0.000415983 | 7.27503e-05 | 3.91733e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2741.03 | 0.147088 | 1000.15ms | 6701 | 4890 | 57506.4 | 2331.45 | 0.147128 | 1.87267 | 7.98254 | 1.20102 | 0.000444063 | 3.89711e-05 | 1.14136e-05 | 2(Loss) | true |
| Glaze | 2636.76 | 0.237884 | 1009.85ms | 6701 | 640 | 21274.1 | 2423.65 | 0.34622 | 1.9518 | 8.94195 | 1.69512 | 0.00111154 | 4.0106e-05 | 7.2284e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1197.21 | 0.0860723 | 1299.96ms | 6701 | 4890 | 103223 | 5337.89 | 0.124424 | 4.2324 | 15.7186 | 2.48605 | 0.00265281 | 7.95596e-05 | 4.04664e-05 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11111.1 | 0.107517 | 806.96ms | 7376 | 160 | 74.1307 | 633.087 | 0.0217237 | 0.475693 | 1.59138 | 0.268438 | 0.000135575 | 1.18628e-05 | 0 | 1(Win) | true |
| Glaze | 2264.43 | 0.150062 | 1052.31ms | 7376 | 4890 | 106262 | 3106.44 | 0.474289 | 2.24878 | 4.56104 | 0.736719 | 0.000613941 | 3.85931e-05 | 9.75917e-06 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12070 | 0.24013 | 797.008ms | 7376 | 4890 | 9576.96 | 582.792 | 0.117454 | 0.449786 | 1.51573 | 0.250814 | 0.000145999 | 3.68464e-05 | 1.78548e-05 | 1(Win) | true |
| Glaze | 2857.34 | 0.203216 | 985.217ms | 7376 | 4890 | 122389 | 2461.84 | 0.0655123 | 1.79662 | 4.25231 | 0.667029 | 0.000670083 | 3.04142e-05 | 1.00364e-05 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2290.67 | 0.303157 | 803.775ms | 1691 | 4890 | 22274.5 | 704.015 | 0.267218 | 2.33337 | 7.18569 | 1.40213 | 0.00118817 | 0.000128553 | 4.51083e-05 | 1(Win) | true |
| Glaze | 1919.39 | 0.303779 | 818.051ms | 1691 | 1280 | 8338.53 | 840.198 | 0.220351 | 2.75399 | 10.1307 | 1.91839 | 0.000656047 | 0.000240704 | 0.000128899 | 2(Loss) | true |
| Jsonifier (two-stage) | 1753.22 | 0.291018 | 828.514ms | 1691 | 4890 | 35039.8 | 919.829 | 0.542139 | 2.98895 | 10.4477 | 1.72383 | 0.00062039 | 0.000132422 | 3.18056e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1347.51 | 0.216801 | 858.155ms | 1691 | 4890 | 32919.6 | 1196.77 | 0.0481852 | 3.88187 | 12.343 | 2.03903 | 0.00123111 | 0.000184303 | 7.38905e-05 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2926.39 | 0.238379 | 797.582ms | 1691 | 4890 | 8438.57 | 551.076 | 0.267894 | 1.85936 | 5.7605 | 1.04435 | 0.00128625 | 0.000100254 | 3.51917e-05 | 1(Win) | true |
| Glaze | 2358.07 | 0.165871 | 809.351ms | 1691 | 4890 | 6292.5 | 683.892 | 0.247018 | 2.27263 | 8.70373 | 1.56239 | 0.000741929 | 0.000100375 | 3.19265e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2130.96 | 0.287099 | 816.507ms | 1691 | 4890 | 23083.9 | 756.779 | 0.110513 | 2.50158 | 9.02247 | 1.36606 | 0.000596808 | 8.7677e-05 | 1.24562e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1545.93 | 0.195163 | 848.276ms | 1691 | 4890 | 20268.2 | 1043.17 | 0.0582696 | 3.40378 | 11.0544 | 1.71437 | 0.00143173 | 0.000128069 | 2.57589e-05 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9515.33 | 0.531893 | 752.038ms | 1996 | 2560 | 2898.43 | 200.049 | 0.191726 | 0.641166 | 1.63403 | 0.252557 | 0.000519594 | 4.85346e-05 | 7.43675e-06 | 1(Win) | true |
| Glaze | 3908.49 | 0.38206 | 781.791ms | 1996 | 1280 | 4431.77 | 487.026 | 0.317176 | 1.39638 | 3.74549 | 0.58517 | 0.000512353 | 6.26253e-05 | 1.76134e-05 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13185.8 | 0.401997 | 747.116ms | 1996 | 80 | 26.9429 | 144.363 | 0.0779896 | 0.494383 | 1.38377 | 0.195391 | 0.000501002 | 1.25251e-05 | 0 | 1(Win) | true |
| Glaze | 4111.05 | 0.239331 | 776.901ms | 1996 | 2560 | 3143.79 | 463.029 | 0.655894 | 1.33772 | 3.25601 | 0.480461 | 0.000505307 | 4.26635e-05 | 1.15465e-05 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2457.72 | 0.43548 | 820.819ms | 2158 | 2560 | 34042 | 837.374 | 0.417668 | 2.14415 | 6.96664 | 1.35264 | 0.00047552 | 0.000147163 | 4.29e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2116.08 | 0.373035 | 838.572ms | 2158 | 30 | 394.875 | 972.567 | 0.116395 | 2.44671 | 8.82298 | 1.42308 | 0.000494285 | 3.08928e-05 | 0 | 2(Loss) | true |
| Glaze | 2005.6 | 0.451832 | 839.587ms | 2158 | 1280 | 27515.7 | 1026.14 | 0.27767 | 2.61986 | 9.71131 | 1.86145 | 0.000485838 | 8.76101e-05 | 1.84633e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1651.86 | 0.208374 | 864.829ms | 2158 | 4890 | 32957.2 | 1245.88 | 0.489021 | 3.14287 | 10.0417 | 1.63438 | 0.00107509 | 0.000102249 | 2.24589e-05 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3091.24 | 0.29682 | 808.277ms | 2158 | 4890 | 19095.7 | 665.763 | 0.49679 | 1.72879 | 5.79286 | 1.0607 | 0.000467467 | 7.39153e-05 | 1.08978e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2518.14 | 0.250606 | 830.898ms | 2158 | 4890 | 20513.3 | 817.282 | 0.185021 | 2.08727 | 7.64886 | 1.13116 | 0.000472963 | 0.000112958 | 2.55861e-05 | 2(Loss) | true |
| Glaze | 2340.44 | 0.254519 | 831.96ms | 2158 | 1280 | 6411.51 | 879.334 | 0.0444031 | 2.24819 | 8.65477 | 1.595 | 0.000466288 | 9.81088e-05 | 2.78759e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1887.7 | 0.202996 | 859.362ms | 2158 | 4890 | 23950.7 | 1090.23 | 0.398032 | 2.76858 | 8.97451 | 1.3684 | 0.00113915 | 0.000101112 | 2.61546e-05 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10586.6 | 0.34305 | 760.188ms | 2866 | 4890 | 3835.89 | 258.179 | 0.294607 | 0.552933 | 1.54501 | 0.254362 | 0.000350916 | 4.87344e-05 | 6.35046e-06 | 1(Win) | true |
| Glaze | 3513.92 | 0.218438 | 810.816ms | 2866 | 4890 | 14116.7 | 777.83 | 0.188099 | 1.50787 | 4.17969 | 0.720167 | 0.000360335 | 8.29127e-05 | 1.69108e-05 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13285.8 | 0.230234 | 757.082ms | 2866 | 40 | 8.97372 | 205.725 | 0.0202495 | 0.454754 | 1.36253 | 0.21284 | 0.000348918 | 8.72296e-05 | 0 | 1(Win) | true |
| Glaze | 3680.72 | 0.223059 | 809.796ms | 2866 | 4890 | 13416.4 | 742.58 | 0.370737 | 1.43653 | 3.57397 | 0.584439 | 0.000482635 | 3.86022e-05 | 4.70933e-06 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2422.44 | 0.115427 | 912.605ms | 4390 | 4890 | 19460.2 | 1728.27 | 0.219127 | 2.11026 | 9.58645 | 1.83303 | 0.00206912 | 9.26534e-05 | 5.10549e-05 | 1(Win) | true |
| Glaze | 1714.31 | 0.192301 | 987.165ms | 4390 | 30 | 661.661 | 2442.17 | 0.0600199 | 2.99973 | 13.6664 | 2.63531 | 0.00113895 | 0.000129081 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1613.25 | 0.131482 | 1035.19ms | 4390 | 2560 | 29805.8 | 2595.15 | 0.115331 | 3.1425 | 14.7744 | 2.45216 | 0.00315089 | 7.53666e-05 | 2.64272e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1059.6 | 0.118312 | 1138.04ms | 4390 | 2560 | 55941.9 | 3951.13 | 0.336933 | 4.72876 | 20.298 | 3.35262 | 0.00298717 | 0.000118166 | 4.43124e-05 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2875.68 | 0.202795 | 907.61ms | 4390 | 40 | 348.676 | 1455.88 | 0.266873 | 1.77495 | 8.53349 | 1.58041 | 0.00125285 | 5.12528e-05 | 2.84738e-05 | 1(Win) | true |
| Glaze | 1958.51 | 0.0998317 | 969.642ms | 4390 | 4890 | 22270.1 | 2137.66 | 0.278511 | 2.59769 | 12.2786 | 2.32438 | 0.000261144 | 3.34931e-05 | 5.68312e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1781.75 | 0.102832 | 1000.13ms | 4390 | 4890 | 28549.9 | 2349.74 | 0.323058 | 2.85448 | 13.7271 | 2.20137 | 0.00266478 | 0.000122094 | 6.82905e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1167.78 | 0.0806724 | 1122.75ms | 4390 | 4890 | 40903.8 | 3585.11 | 0.180982 | 4.35886 | 18.8649 | 3.03326 | 0.00392862 | 5.54337e-05 | 1.25308e-05 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10914.2 | 0.242654 | 775.835ms | 4390 | 4890 | 4236.71 | 383.594 | 0.367777 | 0.504786 | 2.21298 | 0.301822 | 0.000232216 | 1.93785e-05 | 2.46889e-06 | 1(Win) | true |
| Glaze | 3615.1 | 0.373875 | 858.599ms | 4390 | 320 | 5999.2 | 1158.1 | 0.317132 | 1.43354 | 5.77836 | 0.859453 | 0.00057873 | 3.06093e-05 | 6.40661e-06 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11725.1 | 0.18405 | 771.405ms | 4390 | 2560 | 1105.62 | 357.064 | 0.0423195 | 0.475961 | 2.13804 | 0.284055 | 0.000228146 | 2.24231e-05 | 3.73719e-06 | 1(Win) | true |
| Glaze | 3757.2 | 0.302925 | 848.019ms | 4390 | 1280 | 14584.1 | 1114.29 | 0.00624032 | 1.36813 | 5.37927 | 0.771071 | 0.000553638 | 2.61603e-05 | 8.7201e-06 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3539.77 | 0.216191 | 990.609ms | 9378 | 1280 | 38190.5 | 2526.59 | 0.119033 | 1.42262 | 6.46417 | 1.26861 | 0.00159049 | 1.59949e-05 | 1.83275e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2946.76 | 0.124822 | 1043.95ms | 9378 | 2560 | 36741.4 | 3035.05 | 0.213086 | 1.73264 | 7.92514 | 1.27458 | 0.00201606 | 6.39379e-05 | 3.39475e-05 | 2(Loss) | true |
| Glaze | 2420.27 | 0.14052 | 1108.27ms | 9378 | 30 | 808.892 | 3695.27 | 0.00180414 | 2.07377 | 9.61111 | 1.88121 | 0.00303903 | 2.48809e-05 | 3.55442e-06 | 3(Loss) | true |
| simdjson (ondemand) | 2124.98 | 0.178558 | 1161.65ms | 9378 | 1280 | 72290.8 | 4208.78 | 0.122066 | 2.3592 | 10.1016 | 1.59448 | 0.00157999 | 9.38033e-05 | 4.88177e-05 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3939.02 | 0.1048 | 989.316ms | 9378 | 4890 | 27687.3 | 2270.51 | 0.0648268 | 1.29688 | 5.99446 | 1.15632 | 0.0016689 | 1.63547e-05 | 4.40486e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3224.07 | 0.13237 | 1042.83ms | 9378 | 2560 | 34516.9 | 2773.99 | 0.0851963 | 1.5707 | 7.45617 | 1.1623 | 0.0019435 | 2.59917e-05 | 1.07049e-05 | 2(Loss) | true |
| Glaze | 2681 | 0.192399 | 1093.08ms | 9378 | 30 | 1235.82 | 3335.9 | 0.16261 | 1.88934 | 8.98795 | 1.74163 | 0.00304614 | 8.88605e-05 | 1.42177e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2321.79 | 0.249824 | 1146.87ms | 9378 | 320 | 29634.1 | 3852 | 0.288382 | 2.16422 | 9.50864 | 1.46055 | 0.00190572 | 2.86575e-05 | 1.4662e-05 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16709.6 | 0.176372 | 798.265ms | 11521 | 4890 | 6576.84 | 657.545 | 0.156758 | 0.320443 | 1.49562 | 0.248676 | 9.90633e-05 | 1.11116e-05 | 2.39626e-06 | 1(Win) | true |
| Glaze | 4675.52 | 0.184008 | 979.078ms | 11521 | 1280 | 23933.4 | 2349.96 | 0.392344 | 1.08237 | 3.86425 | 0.686746 | 0.00112763 | 2.78025e-05 | 1.2206e-05 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 17630.5 | 0.285845 | 796.508ms | 11521 | 2560 | 8123.7 | 623.198 | 0.00300877 | 0.303387 | 1.46697 | 0.241819 | 8.97139e-05 | 1.71562e-05 | 8.0356e-06 | 1(Win) | true |
| Glaze | 5247.58 | 0.192923 | 951.412ms | 11521 | 640 | 10442.6 | 2093.78 | 0.195978 | 0.964545 | 3.62026 | 0.633278 | 0.00114248 | 2.08858e-05 | 6.91672e-06 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2463.32 | 0.32475 | 914.532ms | 4669 | 1280 | 44107.7 | 1807.6 | 0.0134397 | 2.08981 | 7.93553 | 1.5922 | 0.00110352 | 5.78952e-05 | 1.67327e-05 | 1(Win) | true |
| Glaze | 2085.43 | 0.147368 | 954.076ms | 4669 | 80 | 792.053 | 2135.15 | 0.0409639 | 2.47083 | 10.1167 | 1.80274 | 0.000920968 | 2.67723e-05 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1916.11 | 0.209021 | 970.497ms | 4669 | 1280 | 30199.4 | 2323.83 | 0.0434884 | 2.68432 | 11.3688 | 1.95438 | 0.00129745 | 4.66842e-05 | 8.53368e-06 | 3(Loss) | true |
| simdjson (ondemand) | 643.681 | 0.165942 | 1440.98ms | 4669 | 2560 | 337334 | 6917.57 | 0.00434262 | 7.85118 | 31.5965 | 4.52067 | 0.00346693 | 8.28269e-05 | 2.39278e-05 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2695.72 | 0.163527 | 902.56ms | 4669 | 30 | 218.875 | 1651.77 | 0.0907295 | 1.92375 | 7.48469 | 1.48169 | 0.00110659 | 0 | 0 | 1(Win) | true |
| Glaze | 2304.7 | 0.17735 | 935.543ms | 4669 | 4890 | 57410.1 | 1932.01 | 0.20888 | 2.24166 | 9.35875 | 1.63097 | 0.000791278 | 3.5784e-05 | 5.43111e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2039.45 | 0.276146 | 957.966ms | 4669 | 1280 | 46527.3 | 2183.29 | 0.186707 | 2.52654 | 10.913 | 1.84279 | 0.00109465 | 3.61426e-05 | 3.17921e-06 | 3(Loss) | true |
| simdjson (ondemand) | 672.858 | 0.187678 | 1418.59ms | 4669 | 2560 | 394883 | 6617.6 | 0.462365 | 7.49354 | 30.8385 | 4.34761 | 0.00224277 | 6.58432e-05 | 1.8406e-05 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11845.5 | 0.375351 | 771.857ms | 4669 | 40 | 79.6308 | 375.9 | 0.053234 | 0.472671 | 1.568 | 0.2281 | 0.000214179 | 8.56714e-05 | 4.28357e-05 | 1(Win) | true |
| Glaze | 2438.36 | 0.303047 | 923.723ms | 4669 | 1280 | 39199.6 | 1826.11 | 0.144685 | 2.10372 | 3.68387 | 0.507818 | 0.000293659 | 5.94011e-05 | 9.53764e-06 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13199.3 | 0.685005 | 765.029ms | 4669 | 1280 | 6835.04 | 337.343 | 0.109422 | 0.428689 | 1.45856 | 0.2024 | 0.000215015 | 2.19198e-05 | 4.51783e-06 | 1(Win) | true |
| Glaze | 2674.34 | 0.129866 | 905.64ms | 4669 | 4890 | 22861.9 | 1664.97 | 0.0206177 | 1.92685 | 3.1949 | 0.397516 | 0.000236341 | 4.91428e-05 | 1.4629e-05 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3540.57 | 0.188863 | 951.959ms | 7932 | 30 | 488.464 | 2136.53 | 0.0374579 | 1.45566 | 6.13654 | 1.2355 | 0.000760632 | 2.52143e-05 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2890.89 | 0.133692 | 998.048ms | 7932 | 4890 | 59843.8 | 2616.68 | 0.343287 | 1.77195 | 7.42915 | 1.20852 | 0.000669752 | 3.23816e-05 | 8.48212e-06 | 2(Loss) | true |
| Glaze | 2341.26 | 0.234444 | 1065.65ms | 7932 | 2560 | 146887 | 3230.97 | 0.0100357 | 2.17521 | 8.94932 | 1.66843 | 0.00160495 | 3.65903e-05 | 1.34936e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1057.58 | 0.172705 | 1457.86ms | 7932 | 2560 | 390650 | 7152.69 | 0.228809 | 4.7157 | 19.1102 | 2.68444 | 0.00170404 | 6.37745e-05 | 2.07329e-05 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3704.94 | 0.19584 | 943.156ms | 7932 | 2560 | 40930.3 | 2041.75 | 0.187922 | 1.38972 | 5.86851 | 1.16982 | 0.000903431 | 3.74275e-05 | 1.28534e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3074.1 | 0.220839 | 988.667ms | 7932 | 1280 | 37799.7 | 2460.73 | 0.0315681 | 1.67136 | 7.16087 | 1.14284 | 0.000639025 | 4.20567e-05 | 1.34936e-05 | 2(Loss) | true |
| Glaze | 2532.92 | 0.226679 | 1043.76ms | 7932 | 2560 | 117324 | 2986.49 | 0.230262 | 2.01499 | 8.50277 | 1.56732 | 0.0015268 | 4.25984e-05 | 1.55127e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1108.6 | 0.133553 | 1435.26ms | 7932 | 4890 | 406096 | 6823.48 | 0.155156 | 4.51662 | 18.664 | 2.58258 | 0.00147862 | 6.83468e-05 | 3.11183e-05 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13621 | 0.286491 | 796.371ms | 9249 | 4890 | 16830.8 | 647.57 | 0.638488 | 0.39311 | 1.33074 | 0.225862 | 0.000165961 | 1.48803e-05 | 3.405e-06 | 1(Win) | true |
| Glaze | 2701.78 | 0.187626 | 1070.15ms | 9249 | 2560 | 96054.2 | 3264.71 | 0.0866478 | 1.88757 | 3.87891 | 0.648071 | 0.000364017 | 2.91839e-05 | 4.94141e-06 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15069 | 0.251317 | 790.552ms | 9249 | 4890 | 10582.2 | 585.344 | 0.113512 | 0.358103 | 1.27106 | 0.21159 | 0.000108474 | 1.08562e-05 | 1.19396e-06 | 1(Win) | true |
| Glaze | 2928.78 | 0.252047 | 1042.7ms | 9249 | 1280 | 73754.7 | 3011.68 | 0.232449 | 1.74819 | 3.62256 | 0.590443 | 0.000349024 | 2.18774e-05 | 3.88556e-06 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 802.695 | 0.128117 | 1298.14ms | 4604 | 30 | 1473.34 | 5469.97 | 0.156247 | 6.34747 | 26.1134 | 5.61642 | 0.00456125 | 6.51607e-05 | 2.89603e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 671.018 | 0.162054 | 1397.47ms | 4604 | 2560 | 287846 | 6543.36 | 0.00195813 | 7.56473 | 31.2181 | 6.23719 | 0.00594329 | 0.000138806 | 5.82883e-05 | 2(Loss) | true |
| Glaze | 639.686 | 0.1233 | 1437.63ms | 4604 | 1280 | 91680.2 | 6863.86 | 0.111715 | 7.94536 | 34.5143 | 7.03932 | 0.00632127 | 0.000117086 | 3.91983e-05 | 3(Loss) | true |
| simdjson (ondemand) | 503.789 | 0.139133 | 1617.64ms | 4604 | 1280 | 188209 | 8715.38 | 0.20108 | 10.0809 | 40.8862 | 7.29301 | 0.00569783 | 0.000116916 | 4.46283e-05 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 963.105 | 0.118525 | 1290.6ms | 4604 | 4890 | 142776 | 4558.92 | 0.151879 | 5.288 | 21.4609 | 4.5517 | 0.0049706 | 0.000105137 | 4.1797e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 783.436 | 0.175511 | 1394.81ms | 4604 | 2560 | 247691 | 5604.44 | 0.0925237 | 6.47669 | 26.7493 | 5.21807 | 0.00548911 | 0.000120734 | 4.73433e-05 | 2(Loss) | true |
| Glaze | 747.03 | 0.0706141 | 1427.68ms | 4604 | 4890 | 84233.9 | 5877.57 | 0.251095 | 6.80738 | 29.7917 | 5.95201 | 0.00516093 | 9.75856e-05 | 3.39351e-05 | 3(Loss) | true |
| simdjson (ondemand) | 551.354 | 0.0787497 | 1635.13ms | 4604 | 4890 | 192317 | 7963.52 | 0.0974544 | 9.18082 | 37.6214 | 6.54282 | 0.00660451 | 0.000119617 | 4.65941e-05 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2465.05 | 0.136167 | 929.864ms | 4918 | 4890 | 32823.1 | 1902.66 | 0.186276 | 2.09358 | 7.83144 | 0.95425 | 0.000584015 | 0.000110774 | 4.82348e-05 | 1(Win) | true |
| Glaze | 808.907 | 0.0682918 | 1283.58ms | 4604 | 4890 | 67192.4 | 5427.96 | 0.0968242 | 6.27722 | 12.9891 | 1.08688 | 0.00156066 | 0.000156261 | 7.10239e-05 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2511.36 | 0.201929 | 928.787ms | 4918 | 2560 | 36407.9 | 1867.58 | 0.171594 | 2.0572 | 7.76454 | 0.938187 | 0.00059809 | 9.34863e-05 | 4.21761e-05 | 1(Win) | true |
| Glaze | 842.92 | 0.124596 | 1261.79ms | 4604 | 1280 | 53915.6 | 5208.94 | 0.0317614 | 6.04443 | 12.4472 | 0.970679 | 0.000843696 | 6.77061e-05 | 1.61205e-05 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2392.77 | 0.229841 | 1472.76ms | 18245 | 1280 | 357561 | 7271.81 | 0.216614 | 2.10947 | 8.84577 | 1.62845 | 0.00146872 | 4.23061e-05 | 1.69995e-05 | 1(Win) | true |
| Jsonifier | 2051.12 | 0.2232 | 1595.61ms | 18245 | 2560 | 917771 | 8483.08 | 0.0582933 | 2.45407 | 9.43004 | 2.09394 | 0.00245609 | 5.80853e-05 | 2.5692e-05 | 2(Loss) | true |
| simdjson (ondemand) | 1827.85 | 0.0990941 | 1698.85ms | 18245 | 2560 | 227795 | 9519.28 | 0.0618084 | 2.755 | 11.186 | 1.87076 | 0.00158498 | 4.42758e-05 | 2.16241e-05 | 3(Loss) | true |
| Glaze | 1788.53 | 0.213628 | 1722.32ms | 18245 | 640 | 276437 | 9728.57 | 0.153473 | 2.83079 | 11.9442 | 2.41529 | 0.00358977 | 2.06392e-05 | 7.02247e-06 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2773.95 | 0.162934 | 1469.08ms | 18245 | 2560 | 267396 | 6272.58 | 0.462312 | 1.82367 | 7.69937 | 1.3669 | 0.00137711 | 2.65912e-05 | 1.00413e-05 | 1(Win) | true |
| Jsonifier | 2340.02 | 0.168759 | 1582.46ms | 18245 | 4890 | 770000 | 7435.74 | 0.184904 | 2.15765 | 8.28824 | 1.83343 | 0.00230285 | 2.78867e-05 | 1.22285e-05 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2012.84 | 0.0757348 | 1708.08ms | 18245 | 4890 | 209590 | 8644.41 | 0.0658795 | 2.50743 | 10.4038 | 1.68985 | 0.00180932 | 4.93622e-05 | 2.27196e-05 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2012.43 | 0.17004 | 1716.49ms | 18245 | 30 | 6484.42 | 8646.17 | 0.0285372 | 2.47875 | 10.8284 | 2.15763 | 0.00317347 | 1.82698e-05 | 1.82698e-06 | 3(Tie) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6763.49 | 0.131099 | 1091.83ms | 24893 | 4890 | 103542 | 3510 | 0.227838 | 0.751563 | 2.74346 | 0.451934 | 0.000186721 | 2.39471e-05 | 9.91565e-06 | 1(Win) | true |
| Glaze | 3599.05 | 0.102065 | 1403.27ms | 24579 | 4890 | 216080 | 6512.93 | 0.393222 | 1.40677 | 3.7388 | 0.480248 | 0.000316828 | 2.06504e-05 | 8.65287e-06 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6889.14 | 0.131414 | 1086.41ms | 24893 | 4890 | 100280 | 3445.98 | 0.194125 | 0.741838 | 2.72547 | 0.447676 | 0.000187444 | 1.58388e-05 | 5.11802e-06 | 1(Win) | true |
| Glaze | 4167.99 | 0.0980115 | 1306.78ms | 24579 | 4890 | 148572 | 5623.89 | 0.0277695 | 1.21808 | 3.59514 | 0.447659 | 0.000237055 | 1.0217e-05 | 2.22146e-06 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 856.402 | 0.132821 | 1255.4ms | 4604 | 2560 | 118711 | 5126.94 | 0.11305 | 5.90185 | 24.1718 | 5.19179 | 0.00664359 | 0.000107583 | 4.41192e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 700.526 | 0.126368 | 1372.73ms | 4604 | 2560 | 160598 | 6267.74 | 0.346626 | 7.25187 | 29.6467 | 5.98806 | 0.00707919 | 0.000167059 | 7.373e-05 | 2(Loss) | true |
| Glaze | 656.474 | 0.112651 | 1423.04ms | 4604 | 30 | 1703.06 | 6688.33 | 0.0398545 | 7.75 | 33.2617 | 6.76292 | 0.00634955 | 5.06806e-05 | 7.24008e-06 | 3(Loss) | true |
| simdjson (ondemand) | 500.042 | 0.0873027 | 1620.08ms | 4604 | 4890 | 287356 | 8780.69 | 0.277917 | 10.099 | 40.0745 | 7.11219 | 0.00699183 | 0.000453593 | 0.000318208 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1055.89 | 0.146472 | 1251.13ms | 4604 | 4890 | 181404 | 4158.29 | 0.0415486 | 4.85224 | 19.9922 | 4.23317 | 0.00588845 | 0.000181535 | 9.98954e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 851.245 | 0.101858 | 1354.23ms | 4604 | 4890 | 134977 | 5158 | 0.029594 | 5.94627 | 25.4031 | 5.01553 | 0.00521841 | 8.67033e-05 | 3.57562e-05 | 2(Loss) | true |
| Glaze | 767.989 | 0.254302 | 1412.39ms | 4604 | 320 | 67641.3 | 5717.16 | 0.129158 | 6.59473 | 29.0306 | 5.78975 | 0.00521625 | 4.27617e-05 | 5.43006e-06 | 3(Loss) | true |
| simdjson (ondemand) | 546.478 | 0.0867457 | 1648.48ms | 4604 | 4890 | 237537 | 8034.58 | 0.194929 | 9.19975 | 37.5989 | 6.53186 | 0.00574316 | 0.000161858 | 7.13348e-05 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2484.16 | 0.169636 | 930.469ms | 4918 | 4890 | 50160.7 | 1888.03 | 0.270072 | 2.05879 | 7.81395 | 0.954454 | 0.000585928 | 9.1563e-05 | 4.11659e-05 | 1(Win) | true |
| Glaze | 815.499 | 0.155542 | 1285.36ms | 4604 | 640 | 44884.8 | 5384.09 | 0.0736873 | 6.24729 | 12.944 | 1.08449 | 0.0017926 | 8.38266e-05 | 2.9526e-05 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2555.51 | 0.21886 | 925.921ms | 4918 | 2560 | 41304.2 | 1835.31 | 0.0539892 | 2.0164 | 7.74705 | 0.93839 | 0.000584587 | 7.39471e-05 | 2.48608e-05 | 1(Win) | true |
| Glaze | 850.544 | 0.0875596 | 1259.46ms | 4604 | 2560 | 52302.8 | 5162.25 | 0.404296 | 5.95168 | 12.4371 | 0.97091 | 0.000972999 | 7.09302e-05 | 1.20479e-05 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2531.32 | 0.479422 | 1443.54ms | 18245 | 160 | 173760 | 6873.79 | 0.0296328 | 2.00982 | 8.44204 | 1.56333 | 0.0014754 | 2.5692e-05 | 1.33598e-05 | 1(Win) | true |
| Jsonifier | 2191.99 | 0.147015 | 1539ms | 18245 | 4890 | 665953 | 7937.89 | 0.0518462 | 2.2766 | 9.06029 | 2.01025 | 0.00230401 | 3.46006e-05 | 1.38873e-05 | 2(Loss) | true |
| simdjson (ondemand) | 1868.32 | 0.097296 | 1678.11ms | 18245 | 2560 | 210192 | 9313.07 | 0.43175 | 2.70876 | 10.9403 | 1.81592 | 0.0020314 | 3.08518e-05 | 1.2011e-05 | 3(Loss) | true |
| Glaze | 1844.37 | 0.0688097 | 1693.39ms | 18245 | 4890 | 206063 | 9434 | 0.0693538 | 2.70793 | 11.5978 | 2.33763 | 0.00371291 | 3.50041e-05 | 1.39994e-05 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2986.31 | 0.102608 | 1424.1ms | 18245 | 4890 | 174781 | 5826.52 | 0.0880112 | 1.69897 | 7.37184 | 1.31803 | 0.00142032 | 2.50062e-05 | 9.00042e-06 | 1(Win) | true |
| Jsonifier | 2551.6 | 0.0889515 | 1539.72ms | 18245 | 30 | 1103.8 | 6819.17 | 0.141468 | 1.99463 | 7.99287 | 1.76572 | 0.00221979 | 1.09619e-05 | 0 | 2(Loss) | true |
| Glaze | 2066.18 | 0.147357 | 1686.49ms | 18245 | 640 | 98553.2 | 8421.23 | 0.46748 | 2.45366 | 10.5786 | 2.10417 | 0.00341121 | 2.95458e-05 | 1.1647e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2005.39 | 0.0704214 | 1716.09ms | 18245 | 4890 | 182561 | 8676.49 | 0.0645012 | 2.51974 | 10.3607 | 1.67952 | 0.00179291 | 5.26463e-05 | 2.18005e-05 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6604.32 | 0.11947 | 1102.13ms | 24893 | 4890 | 90182.4 | 3594.59 | 0.17942 | 0.773037 | 2.74652 | 0.451814 | 0.000216748 | 2.37088e-05 | 1.08111e-05 | 1(Win) | true |
| Glaze | 3558.94 | 0.0988596 | 1407.45ms | 24579 | 4890 | 207316 | 6586.33 | 0.270584 | 1.42462 | 3.73681 | 0.480492 | 0.000421994 | 2.82134e-05 | 1.36616e-05 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6806.23 | 0.352573 | 1089.95ms | 24893 | 640 | 96787.2 | 3487.95 | 0.0773347 | 0.751718 | 2.72852 | 0.447556 | 0.000223268 | 1.1926e-05 | 3.26397e-06 | 1(Win) | true |
| Glaze | 3881.72 | 0.0969368 | 1347.79ms | 24579 | 4890 | 167558 | 6038.65 | 0.200867 | 1.30223 | 3.59408 | 0.447374 | 0.000354077 | 1.63989e-05 | 5.63269e-06 | 2(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1564.29 | 0.0927394 | 1052.18ms | 5094 | 1280 | 10617.5 | 3105.57 | 0.0266226 | 3.2755 | 11.0045 | 2.13231 | 0.0151046 | 4.46297e-05 | 7.05487e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1426.74 | 0.154055 | 1081.73ms | 5094 | 4890 | 134552 | 3404.98 | 0.0557539 | 3.56679 | 15.9515 | 2.64939 | 0.00190063 | 9.79138e-05 | 3.91414e-05 | 2(Loss) | true |
| Glaze | 1278.02 | 0.226637 | 1124.76ms | 5094 | 160 | 11874.8 | 3801.22 | 0.347198 | 3.99906 | 16.6482 | 3.20966 | 0.00414826 | 7.23891e-05 | 1.59501e-05 | 3(Loss) | true |
| simdjson (ondemand) | 837.979 | 0.0822472 | 1321.24ms | 5094 | 4890 | 111174 | 5797.3 | 0.174223 | 6.06925 | 22.7273 | 3.80075 | 0.00538024 | 0.000101928 | 4.10684e-05 | 4(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1903.64 | 0.0816281 | 1050.6ms | 5094 | 4890 | 21219.6 | 2551.96 | 0.169681 | 2.68148 | 8.48724 | 1.56027 | 0.014796 | 4.58055e-05 | 1.06384e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1743.5 | 0.0949486 | 1080.26ms | 5094 | 4890 | 34226.2 | 2786.35 | 0.245301 | 2.92859 | 13.4554 | 2.08167 | 0.00172837 | 5.12251e-05 | 1.28063e-05 | 2(Loss) | true |
| Glaze | 1634.43 | 0.177494 | 1092.59ms | 5094 | 1280 | 35625.7 | 2972.3 | 0.15075 | 3.1317 | 13.3186 | 2.47389 | 0.00384214 | 4.09489e-05 | 7.51497e-06 | 3(Loss) | true |
| simdjson (ondemand) | 979.996 | 0.171091 | 1290.01ms | 5094 | 1280 | 92073.4 | 4957.18 | 0.0463758 | 5.19527 | 19.8644 | 3.15744 | 0.00460852 | 5.79726e-05 | 1.68703e-05 | 4(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12413 | 0.176347 | 768.025ms | 5094 | 4890 | 2329.22 | 391.366 | 0.217269 | 0.450219 | 1.77601 | 0.266588 | 0.000465522 | 5.33528e-05 | 1.89485e-05 | 1(Win) | true |
| Glaze | 3544.96 | 0.146651 | 876.349ms | 5094 | 4890 | 19750.2 | 1370.4 | 0.2355 | 1.4632 | 5.8881 | 0.905968 | 0.000208112 | 7.73194e-05 | 2.22404e-05 | 2(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14073.4 | 0.169239 | 763.426ms | 5094 | 4890 | 1668.92 | 345.193 | 0.163572 | 0.401943 | 1.67314 | 0.243227 | 0.000461427 | 3.89407e-05 | 1.15618e-05 | 1(Win) | true |
| Glaze | 3898.26 | 0.505126 | 859.466ms | 5094 | 640 | 25360.4 | 1246.2 | 0.152356 | 1.33504 | 5.4413 | 0.804083 | 0.000257656 | 5.61322e-05 | 1.53367e-05 | 2(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2684.4 | 0.283959 | 1057.55ms | 8051 | 640 | 42218 | 2860.25 | 0.0126175 | 1.90883 | 8.54987 | 1.666 | 0.00200557 | 2.94994e-05 | 6.98671e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2112.9 | 0.0850799 | 1101.71ms | 8051 | 4890 | 46741.6 | 3633.88 | 0.0704603 | 2.41488 | 10.8763 | 1.75258 | 0.00157953 | 6.50251e-05 | 2.64673e-05 | 2(Loss) | true |
| Glaze | 1636.03 | 0.130587 | 1207.38ms | 8051 | 1280 | 48075.9 | 4693.1 | 0.0757853 | 3.11737 | 13.214 | 2.57546 | 0.00297178 | 5.64759e-05 | 1.60112e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1288.41 | 0.0751097 | 1336.83ms | 8051 | 4890 | 97969.6 | 5959.3 | 0.0370968 | 3.93453 | 14.8553 | 2.42678 | 0.00335372 | 7.06386e-05 | 3.08107e-05 | 4(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3342.28 | 0.116215 | 1022.45ms | 8051 | 4890 | 34853.8 | 2297.25 | 0.229727 | 1.53645 | 6.97019 | 1.30679 | 0.00197008 | 2.72547e-05 | 4.64828e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2546.56 | 0.160045 | 1098.11ms | 8051 | 1280 | 29804.8 | 3015.06 | 0.375006 | 2.0139 | 9.29698 | 1.39337 | 0.00127585 | 2.15424e-05 | 2.23187e-06 | 2(Loss) | true |
| Glaze | 2010.06 | 0.156481 | 1179.47ms | 8051 | 640 | 22865.9 | 3819.8 | 0.0925724 | 2.54394 | 11.1189 | 2.11253 | 0.00304718 | 2.07661e-05 | 3.68743e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1462.81 | 0.103065 | 1320.82ms | 8051 | 2560 | 74918.9 | 5248.83 | 0.0674265 | 3.46422 | 13.3165 | 2.07552 | 0.00296304 | 3.96399e-05 | 8.53931e-06 | 4(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14788.1 | 0.216495 | 792.166ms | 9255 | 80 | 133.572 | 596.85 | 0.00837802 | 0.365455 | 1.49822 | 0.260292 | 0.00028363 | 1.75581e-05 | 0 | 1(Win) | true |
| Glaze | 3774.61 | 0.475288 | 971.959ms | 9255 | 320 | 39525 | 2338.32 | 0.154328 | 1.36392 | 4.93852 | 0.852296 | 0.000368044 | 2.46488e-05 | 4.72717e-06 | 2(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16642.1 | 0.196393 | 785.667ms | 9255 | 4890 | 5305.19 | 530.358 | 0.269905 | 0.327312 | 1.44225 | 0.247542 | 0.000267915 | 2.09913e-05 | 4.57388e-06 | 1(Win) | true |
| Glaze | 4528.4 | 0.177382 | 930.81ms | 9255 | 2560 | 30600 | 1949.09 | 0.170502 | 1.1402 | 4.61632 | 0.778498 | 0.000275062 | 2.03015e-05 | 2.06814e-06 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5742.6 | 0.312007 | 778.349ms | 2889 | 1280 | 2868.25 | 479.777 | 0.0690903 | 0.954184 | 3.75216 | 0.539633 | 0.000352901 | 4.05633e-05 | 1.62253e-06 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5719.38 | 0.18037 | 780.062ms | 2889 | 4890 | 3691.78 | 481.725 | 0.00196052 | 0.955835 | 3.75216 | 0.539633 | 0.000350883 | 4.40285e-05 | 7.14932e-06 | 1(Tie) | true |
| simdjson (ondemand) | 5546.59 | 0.389055 | 781.243ms | 2889 | 320 | 1195.13 | 496.731 | 0.113369 | 0.989154 | 3.79716 | 0.435445 | 0.00071716 | 5.73295e-05 | 3.24507e-06 | 3(Loss) | true |
| Glaze | 3035.09 | 0.160954 | 823.547ms | 2889 | 640 | 1366.26 | 907.77 | 0.0435287 | 1.74031 | 6.80547 | 1.23364 | 0.000356957 | 2.32563e-05 | 1.62253e-06 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6063.8 | 0.219556 | 776.554ms | 2889 | 4890 | 4866.38 | 454.363 | 0.286434 | 0.90554 | 3.60609 | 0.505711 | 0.00035782 | 5.25228e-05 | 1.11841e-05 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6048.16 | 0.175315 | 775.177ms | 2889 | 160 | 102.049 | 455.538 | 0.396705 | 0.909571 | 3.60609 | 0.505711 | 0.000694444 | 2.16338e-05 | 0 | 1(Tie) | true |
| simdjson (ondemand) | 5705.66 | 0.179265 | 781.49ms | 2889 | 4890 | 3664.24 | 482.883 | 0.282651 | 0.961662 | 3.72032 | 0.417792 | 0.000729797 | 3.80118e-05 | 6.58304e-06 | 3(Loss) | true |
| Glaze | 3068.3 | 0.358122 | 821.415ms | 2889 | 640 | 6618.22 | 897.944 | 0.0142667 | 1.71902 | 6.72897 | 1.21634 | 0.00035858 | 2.32563e-05 | 5.40845e-07 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 6630.75 | 0.406685 | 784.289ms | 3808 | 1280 | 6350.31 | 547.69 | 0.314112 | 0.82245 | 3.21586 | 0.412553 | 0.000270196 | 3.13895e-05 | 3.0774e-06 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 6612.13 | 0.18546 | 785.484ms | 3808 | 4890 | 5073.67 | 549.232 | 0.165609 | 0.82082 | 3.21586 | 0.412553 | 0.000265773 | 4.47879e-05 | 1.17608e-05 | 1(Tie) | true |
| simdjson (ondemand) | 6415.16 | 0.138469 | 785.701ms | 3808 | 4890 | 3004.66 | 566.096 | 0.0588588 | 0.845737 | 3.19695 | 0.346113 | 0.000536971 | 3.7538e-05 | 4.72582e-06 | 3(Loss) | true |
| Glaze | 3375.13 | 0.183717 | 839.344ms | 3808 | 2560 | 10003.5 | 1075.99 | 0.0697884 | 1.55982 | 6.48057 | 1.20746 | 0.000379341 | 2.71837e-05 | 5.129e-06 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6980.14 | 0.160071 | 781.501ms | 3808 | 40 | 27.7429 | 520.275 | 0.110641 | 0.78236 | 3.15835 | 0.398897 | 0.000262605 | 5.2521e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 6889.19 | 0.33026 | 786.293ms | 3808 | 640 | 1939.77 | 527.144 | 0.162759 | 0.791739 | 3.13866 | 0.332721 | 0.000535468 | 1.76438e-05 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 6828.74 | 0.219585 | 784.982ms | 3808 | 4890 | 6668.49 | 531.81 | 0.290274 | 0.797139 | 3.15835 | 0.398897 | 0.000279521 | 3.96324e-05 | 4.13509e-06 | 3(Loss) | true |
| Glaze | 3430.5 | 0.121548 | 841.161ms | 3808 | 4890 | 8096.27 | 1058.62 | 0.415048 | 1.53101 | 6.42227 | 1.19433 | 0.000315556 | 3.40474e-05 | 4.77952e-06 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2589.43 | 0.63859 | 844.563ms | 2889 | 1280 | 59093.4 | 1064 | 1.09503 | 2.026 | 5.87262 | 1.05642 | 0.00139916 | 0.00011547 | 3.08281e-05 | 1(Win) | true |
| Glaze | 2351.55 | 0.23328 | 854.098ms | 2889 | 4890 | 36530 | 1171.64 | 0.339558 | 2.21391 | 8.76782 | 1.50054 | 0.000603516 | 6.9582e-05 | 1.96076e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2113.98 | 0.273486 | 867.726ms | 2889 | 4890 | 62125.8 | 1303.31 | 0.140233 | 2.4644 | 8.45414 | 1.28384 | 0.00073638 | 6.44855e-05 | 1.14672e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1021.08 | 0.14222 | 1007.28ms | 2889 | 4890 | 72012.7 | 2698.29 | 0.24511 | 5.00862 | 17.3925 | 2.86154 | 0.000843054 | 0.000179229 | 7.68021e-05 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2908.1 | 0.401371 | 839.092ms | 2889 | 2560 | 37017.6 | 947.412 | 0.189795 | 1.8109 | 5.31983 | 0.913811 | 0.00139105 | 9.85689e-05 | 2.89352e-05 | 1(Win) | true |
| Glaze | 2597.61 | 0.218029 | 850.33ms | 2889 | 4890 | 26150.7 | 1060.65 | 0.0119013 | 2.01601 | 8.16476 | 1.34995 | 0.000653278 | 6.7954e-05 | 1.53604e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2303.59 | 0.835789 | 863.162ms | 2889 | 640 | 63952.7 | 1196.03 | 0.0403841 | 2.25977 | 7.89997 | 1.14123 | 0.000937825 | 6.43605e-05 | 1.46028e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1057.54 | 0.151585 | 1006ms | 2889 | 4890 | 76264.7 | 2605.26 | 0.274435 | 4.85441 | 16.9841 | 2.7577 | 0.000785151 | 0.000172858 | 8.63582e-05 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8698.59 | 0.491331 | 765.16ms | 2963 | 80 | 203.8 | 324.85 | 0.681853 | 0.663306 | 1.61492 | 0.233547 | 0.000337496 | 5.06244e-05 | 2.53122e-05 | 1(Win) | true |
| Glaze | 4604.08 | 0.34218 | 796.116ms | 2963 | 2560 | 11290.9 | 613.746 | 0.710077 | 1.16867 | 3.08707 | 0.452245 | 0.00034356 | 7.56729e-05 | 1.25243e-05 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10166.4 | 0.352235 | 761.785ms | 2963 | 80 | 76.681 | 277.95 | 0.581239 | 0.57986 | 1.43469 | 0.192373 | 0.000337496 | 7.59366e-05 | 5.90618e-05 | 1(Win) | true |
| Glaze | 4931.28 | 0.295158 | 789.865ms | 2963 | 2560 | 7323.08 | 573.023 | 0.87858 | 1.09789 | 2.73068 | 0.379345 | 0.000340792 | 4.456e-05 | 4.08686e-06 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3179.59 | 0.66169 | 850.181ms | 3808 | 1280 | 73109 | 1142.16 | 0.0593371 | 1.64907 | 5.36502 | 0.957458 | 0.00053157 | 3.46721e-05 | 5.94965e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2732.68 | 0.133848 | 876.048ms | 3808 | 40 | 126.562 | 1328.95 | 0.184697 | 1.9067 | 6.86607 | 1.00289 | 0.000715599 | 1.96954e-05 | 0 | 2(Loss) | true |
| Glaze | 2559 | 0.240445 | 878.27ms | 3808 | 2560 | 29807.4 | 1419.14 | 0.156203 | 2.03309 | 8.34244 | 1.47794 | 0.000274402 | 3.13895e-05 | 5.129e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1336.96 | 0.195443 | 1012.53ms | 3808 | 40 | 1127.34 | 2716.3 | 0.0171832 | 3.83984 | 13.5113 | 2.18671 | 0.000603992 | 0.000137868 | 7.22164e-05 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3553.38 | 0.489436 | 846.482ms | 3808 | 2560 | 64053.7 | 1022.01 | 0.368159 | 1.48887 | 4.94564 | 0.849265 | 0.000529211 | 5.99068e-05 | 1.87722e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2929.27 | 0.388489 | 864.193ms | 3808 | 2560 | 59384.4 | 1239.76 | 0.159749 | 1.78562 | 6.44564 | 0.894695 | 0.000529518 | 5.01617e-05 | 8.51415e-06 | 2(Loss) | true |
| Glaze | 2761.22 | 0.190126 | 909.815ms | 3808 | 4890 | 30576.2 | 1315.21 | 0.10343 | 1.8894 | 7.88524 | 1.36371 | 0.00027689 | 6.27782e-05 | 2.15347e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1362.93 | 0.137047 | 1007.25ms | 3808 | 4890 | 65207.4 | 2664.55 | 0.229888 | 3.76205 | 13.2014 | 2.10793 | 0.000627674 | 7.40557e-05 | 1.82051e-05 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8850.95 | 0.309985 | 778.77ms | 4300 | 4890 | 10086.7 | 463.317 | 0.299734 | 0.624096 | 1.44721 | 0.23093 | 0.000236553 | 6.04461e-05 | 2.4635e-05 | 1(Win) | true |
| Glaze | 3047.81 | 0.236346 | 870.532ms | 4300 | 4890 | 49450.2 | 1345.49 | 0.471564 | 1.70785 | 3.7554 | 0.630941 | 0.000241309 | 5.31697e-05 | 1.02725e-05 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10165.6 | 0.416491 | 771.25ms | 4300 | 40 | 112.913 | 403.4 | 0.950951 | 0.54786 | 1.33093 | 0.203721 | 0.000232558 | 0 | 0 | 1(Win) | true |
| Glaze | 3625.74 | 0.221028 | 846.445ms | 4300 | 4890 | 30559.5 | 1131.02 | 0.416146 | 1.44765 | 3.20907 | 0.507209 | 0.00054801 | 3.6144e-05 | 7.70438e-06 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12738.8 | 0.0877856 | 4247.89ms | 466906 | 1280 | 1.2052e+06 | 34954.4 | 0.00933223 | 0.392211 | 1.90461 | 0.103008 | 9.24219e-05 | 0.000894044 | 1.77866e-06 | 1(Win) | true |
| simdjson (ondemand) | 8493.55 | 0.0447807 | 5987.67ms | 466906 | 4890 | 2.69508e+06 | 52425.2 | 0.0930676 | 0.591608 | 2.12712 | 0.0439747 | 6.57288e-05 | 0.00168257 | 2.58851e-06 | 2(Loss) | true |
| Glaze | 2599.58 | 0.13699 | 9091.8ms | 466906 | 320 | 1.76189e+07 | 171288 | 0.0197952 | 1.92414 | 7.74727 | 1.47693 | 0.00281412 | 0.00192033 | 8.90838e-06 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12747.5 | 0.226874 | 4235.59ms | 466906 | 2560 | 1.60776e+07 | 34930.6 | 0.030064 | 0.391816 | 1.90347 | 0.102753 | 9.66502e-05 | 0.000889346 | 3.82003e-06 | 1(Win) | true |
| simdjson (ondemand) | 8943.31 | 0.128016 | 5798.57ms | 466906 | 320 | 1.29998e+06 | 49788.8 | 0.25672 | 0.565314 | 2.12607 | 0.0437391 | 6.38445e-05 | 7.88703e-05 | 2.14845e-06 | 2(Loss) | true |
| Glaze | 2638.86 | 0.068878 | 9050.71ms | 466906 | 640 | 8.64504e+06 | 168738 | 0.0799833 | 1.91176 | 7.74614 | 1.47669 | 0.00266993 | 0.00201991 | 4.00007e-05 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4583.26 | 0.285571 | 7856.95ms | 699405 | 160 | 2.76349e+07 | 145531 | 0.108876 | 1.09595 | 4.23911 | 0.716087 | 0.00409896 | 0.000497092 | 2.36808e-06 | 1(Win) | true |
| Glaze | 3505.17 | 0.114802 | 5090.42ms | 699405 | 320 | 1.52718e+07 | 190292 | 0.208082 | 1.43559 | 5.22154 | 1.16244 | 0.00255145 | 0.00102963 | 3.51191e-06 | 2(Loss) | true |
| simdjson (ondemand) | 2245.23 | 0.0927377 | 8591.7ms | 767297 | 640 | 5.84654e+07 | 325914 | 0.0069607 | 2.23173 | 8.64783 | 1.18017 | 0.00304749 | 0.100958 | 1.45621e-05 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4576.68 | 0.0987421 | 7849.92ms | 699405 | 1280 | 2.65076e+07 | 145740 | 0.179515 | 1.08748 | 4.23832 | 0.71591 | 0.00396693 | 0.000382512 | 4.60548e-06 | 1(Win) | true |
| Glaze | 3496.88 | 0.140195 | 5070.06ms | 699405 | 320 | 2.28827e+07 | 190743 | 0.0689575 | 1.4333 | 5.22079 | 1.16228 | 0.00253308 | 0.0009951 | 4.69149e-06 | 2(Loss) | true |
| simdjson (ondemand) | 2229.31 | 0.353937 | 8603.47ms | 767297 | 80 | 1.07976e+08 | 328242 | 0.0514751 | 2.22752 | 8.64834 | 1.18031 | 0.00348336 | 0.0958646 | 9.48134e-06 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3179.29 | 0.195971 | 5028.06ms | 631514 | 1280 | 1.764e+08 | 189432 | 0.521441 | 1.57227 | 6.90236 | 1.2083 | 0.00847701 | 0.000114295 | 8.99005e-06 | 1(Win) | true |
| Glaze | 2673.12 | 0.0486991 | 5990.76ms | 631514 | 1280 | 1.54092e+07 | 225302 | 0.160159 | 1.88471 | 8.44884 | 1.51664 | 0.00335463 | 1.04672e-05 | 2.81813e-06 | 2(Loss) | true |
