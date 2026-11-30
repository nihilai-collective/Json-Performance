# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-44-generic using the GCC 16.2.1 compiler).  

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
| **simdjson (reflection)** | `haswell` |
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
* **simdjson (reflection):** The C++26 static reflection API (P2996). Minified serialization only, for now.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. The Partial tests always use two-stage parsing.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [23af44c](https://github.com/nihilai-collective/benchmarksuite/commit/23af44c)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2373.56 | 0.08401 | 753.154ms | 905 | 2560 | 238.891 | 363.621 | 1.00981 | 2.36968 | 11.2674 | 2.28619 | 0.00110497 | 0.000126036 | 4.14365e-05 | 1(Win) | true |
| Glaze | 1789.17 | 0.201783 | 774.741ms | 905 | 1280 | 1212.76 | 482.387 | 0.113497 | 3.09169 | 14.032 | 1.94917 | 0.00112224 | 9.66851e-05 | 4.74793e-05 | 2(Loss) | true |
| simdjson (reflection) | 1130.96 | 0.0821639 | 795.62ms | 905 | 4890 | 1922.55 | 763.138 | 0.430605 | 4.69388 | 23.274 | 5.49061 | 0.00248675 | 0.000122699 | 3.23131e-05 | 3(Loss) | true |
| simdjson (ondemand) | 468.663 | 0.0501904 | 905.783ms | 905 | 4890 | 4177.6 | 1841.57 | 0.100307 | 11.0139 | 50.8133 | 9.59227 | 0.0654365 | 0.000137387 | 4.65489e-05 | 4(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2577.72 | 0.0782919 | 748.213ms | 905 | 4890 | 336.023 | 334.821 | 0.146043 | 2.19807 | 10.7934 | 1.72818 | 0.00110542 | 0.000128123 | 3.84142e-05 | 1(Win) | true |
| Glaze | 1874.29 | 0.0648418 | 761.638ms | 905 | 1280 | 114.115 | 460.481 | 0.00780373 | 2.98333 | 13.6652 | 2.06519 | 0.00115763 | 6.73343e-05 | 4.05732e-05 | 2(Loss) | true |
| simdjson (reflection) | 1168.21 | 0.24912 | 794.277ms | 905 | 40 | 135.497 | 738.8 | 0.0315728 | 4.56 | 22.7326 | 5.37127 | 0.00439227 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 472.438 | 0.0720325 | 901.657ms | 905 | 4890 | 8467.86 | 1826.85 | 0.360976 | 10.9091 | 50.1293 | 9.45304 | 0.0705637 | 8.92565e-05 | 1.42358e-05 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2154.69 | 0.165774 | 759.871ms | 905 | 2560 | 1128.77 | 400.557 | 0.379469 | 2.57262 | 9.53812 | 1.42983 | 0.00333434 | 8.50311e-05 | 4.14365e-05 | 1(Win) | true |
| simdjson (reflection) | 256.323 | 0.0382598 | 1060.81ms | 905 | 4890 | 8115.5 | 3367.14 | 0.0151068 | 19.9584 | 95.1249 | 21.1437 | 0.0542806 | 0.00017083 | 4.18037e-05 | 2(Loss) | true |
| Glaze | 197.754 | 0.0656933 | 1162.93ms | 905 | 1280 | 10522 | 4364.39 | 0.102209 | 25.769 | 111.054 | 23.5105 | 0.0891428 | 0.000209772 | 6.3018e-05 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4047.96 | 0.410611 | 742.33ms | 905 | 320 | 245.265 | 213.213 | 0.0117268 | 1.50743 | 6.1116 | 0.598895 | 0.00110497 | 4.83425e-05 | 3.10773e-05 | 1(Win) | true |
| simdjson (reflection) | 3271.04 | 0.168853 | 750.842ms | 905 | 320 | 63.5175 | 263.853 | 0.30346 | 1.79781 | 8.44862 | 1.05083 | 0.00112914 | 5.87017e-05 | 1.03591e-05 | 2(Loss) | true |
| Glaze | 672.837 | 0.0313047 | 862.828ms | 905 | 4890 | 788.509 | 1282.74 | 0.0689986 | 7.75789 | 22.0398 | 3.36685 | 0.00119604 | 0.00011705 | 3.52507e-05 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1116.42 | 0.0867938 | 878.89ms | 1811 | 2560 | 4615.31 | 1547 | 0.0485077 | 4.64532 | 19.7311 | 3.80342 | 0.000562535 | 0.000103534 | 3.60212e-05 | 1(Win) | true |
| Glaze | 1006.39 | 0.116815 | 895.35ms | 1811 | 320 | 1286.01 | 1716.13 | 0.279385 | 5.14529 | 25.5572 | 3.73606 | 0.00101636 | 0.000184636 | 0.000113887 | 2(Loss) | true |
| simdjson (ondemand) | 426.569 | 0.282476 | 1129.16ms | 1811 | 40 | 5232.15 | 4048.82 | 0.0409752 | 11.9751 | 57.8984 | 11.5185 | 0.000648813 | 0.000317504 | 0.000262286 | 3(Loss) | true |
| simdjson (reflection) | 422.127 | 0.106756 | 1134.66ms | 1811 | 640 | 12210 | 4091.43 | 0.238763 | 12.0896 | 60.0503 | 11.9464 | 0.00130539 | 0.000166517 | 5.9532e-05 | 4(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1197.19 | 0.159031 | 868.112ms | 1811 | 640 | 3368.62 | 1442.63 | 0.00119139 | 4.33915 | 18.624 | 3.54776 | 0.00111472 | 3.70997e-05 | 5.1767e-06 | 1(Win) | true |
| Glaze | 1091.34 | 0.0878394 | 878.307ms | 1811 | 1280 | 2473.47 | 1582.55 | 0.00834223 | 4.74101 | 24.7974 | 3.4804 | 0.00105691 | 7.1611e-05 | 1.68243e-05 | 2(Loss) | true |
| simdjson (ondemand) | 437.772 | 0.0598082 | 1119.8ms | 1811 | 1280 | 7126.45 | 3945.21 | 0.0118037 | 11.6299 | 56.7847 | 11.2662 | 0.0015392 | 7.46307e-05 | 1.81184e-05 | 3(Loss) | true |
| simdjson (reflection) | 427.05 | 0.0519662 | 1126.77ms | 1811 | 2560 | 11307.3 | 4044.26 | 0.0110412 | 11.9506 | 59.0812 | 11.6941 | 0.000618184 | 8.6494e-05 | 2.13539e-05 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 407.264 | 0.047308 | 1197.36ms | 1997 | 1280 | 6264.48 | 4676.3 | 0.0669379 | 12.5658 | 55.1587 | 9.93591 | 0.0167971 | 0.000120884 | 7.43302e-06 | 1(Win) | true |
| simdjson (reflection) | 398.614 | 0.0269183 | 1205.64ms | 1997 | 2560 | 4234.34 | 4777.77 | 0.0395788 | 12.784 | 58.7156 | 10.5053 | 0.00501181 | 0.000114429 | 6.25939e-06 | 2(Loss) | true |
| Glaze | 289.043 | 0.0703909 | 1318.2ms | 1798 | 2560 | 44640.2 | 5932.35 | 0.536254 | 17.5945 | 71.0762 | 12.5873 | 0.0208802 | 0.000267876 | 9.68959e-05 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 966.075 | 0.0951175 | 928.585ms | 1997 | 30 | 105.482 | 1971.37 | 0.0169059 | 5.34215 | 16.5453 | 0.749624 | 0.0010015 | 1.66917e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 932.628 | 0.151277 | 935.228ms | 1997 | 640 | 6107.53 | 2042.07 | 0.142727 | 5.53847 | 19.2484 | 1.24287 | 0.000614985 | 6.1029e-05 | 8.60666e-06 | 2(Loss) | true |
| Glaze | 703.424 | 0.0612751 | 988.042ms | 1798 | 4890 | 10909.9 | 2437.66 | 0.327533 | 7.34542 | 26.614 | 2.36263 | 0.00140363 | 0.000184936 | 8.67813e-05 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1749.5 | 0.0737489 | 796.072ms | 1313 | 2560 | 713.267 | 715.732 | 0.0629967 | 3.05626 | 13.3679 | 2.45164 | 0.000764292 | 0.00013239 | 3.80807e-05 | 1(Win) | true |
| Glaze | 877.2 | 0.076968 | 867.667ms | 1313 | 2560 | 3090.24 | 1427.47 | 0.0247714 | 5.91358 | 24.3839 | 2.96649 | 0.000772027 | 0.000214502 | 8.65742e-05 | 2(Loss) | true |
| simdjson (reflection) | 874.513 | 0.125465 | 866.491ms | 1313 | 1280 | 4131.01 | 1431.85 | 0.162929 | 5.94545 | 27.5308 | 6.70678 | 0.000835396 | 0.000226699 | 7.19964e-05 | 3(Loss) | true |
| simdjson (ondemand) | 390.496 | 0.054872 | 1047.31ms | 1313 | 1280 | 3962.85 | 3206.62 | 0.145247 | 13.0993 | 55.2551 | 10.936 | 0.000920483 | 0.000136853 | 3.80807e-05 | 4(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2109.62 | 0.1156 | 780.75ms | 1313 | 4890 | 2302.2 | 593.553 | 0.126944 | 2.56542 | 11.904 | 2.12567 | 0.00136452 | 0.000209171 | 7.2735e-05 | 1(Win) | true |
| simdjson (reflection) | 1049.58 | 0.0653415 | 837.967ms | 1313 | 4890 | 2971.58 | 1193.03 | 0.144397 | 4.9849 | 26.246 | 6.38081 | 0.00119008 | 0.000107311 | 1.86899e-05 | 2(Loss) | true |
| Glaze | 964.993 | 0.0534593 | 847.983ms | 1313 | 80 | 38.4962 | 1297.6 | 0.115465 | 5.40042 | 22.9589 | 2.64052 | 0.00152323 | 2.85605e-05 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 405.986 | 0.0298346 | 1031.98ms | 1313 | 4890 | 4140.55 | 3084.28 | 0.0745074 | 12.6497 | 53.7548 | 10.6101 | 0.00224606 | 0.000146249 | 2.75676e-05 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1334.11 | 0.0623315 | 820.537ms | 1313 | 2560 | 876.198 | 938.586 | 0.376016 | 3.95747 | 15.9767 | 2.67867 | 0.00167823 | 0.000181181 | 6.09887e-05 | 1(Win) | true |
| simdjson (reflection) | 355.711 | 0.0757997 | 1081.09ms | 1313 | 2560 | 18226.8 | 3520.21 | 0.0510186 | 14.3548 | 69.0031 | 14.8591 | 0.013469 | 0.000533725 | 0.000293341 | 2(Loss) | true |
| Glaze | 301.818 | 0.069954 | 1137.47ms | 1313 | 160 | 1347.67 | 4148.77 | 0.0782751 | 16.9158 | 80.3846 | 16.6687 | 0.0267708 | 0.000261805 | 1.90404e-05 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2958.04 | 0.131943 | 770.295ms | 1313 | 4890 | 1525.47 | 423.312 | 0.0735986 | 1.87263 | 8.66565 | 0.897944 | 0.00076473 | 9.14249e-05 | 3.09941e-05 | 1(Win) | true |
| simdjson (reflection) | 2853.57 | 0.149193 | 785.012ms | 1313 | 320 | 137.152 | 438.809 | 0.0106812 | 1.93866 | 8.97411 | 1.03275 | 0.000761615 | 3.80807e-05 | 2.38005e-06 | 2(Loss) | true |
| Glaze | 1034.42 | 0.0978478 | 867.04ms | 1313 | 1280 | 1795.76 | 1210.51 | 0.00367886 | 5.04925 | 19.3252 | 2.52399 | 0.0011335 | 7.67565e-05 | 1.42803e-05 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1350.07 | 0.0399118 | 1026.36ms | 4215 | 4890 | 6905.52 | 2977.44 | 0.156254 | 3.7918 | 17.439 | 3.11152 | 0.000853898 | 5.90451e-05 | 1.97464e-05 | 1(Win) | true |
| simdjson (reflection) | 982.139 | 0.031291 | 1140.76ms | 4215 | 4890 | 8020.44 | 4092.84 | 0.0316014 | 5.17859 | 21.3654 | 4.48327 | 0.00135183 | 8.23333e-05 | 2.94013e-05 | 2(Loss) | true |
| Glaze | 980.8 | 0.0415749 | 1139.1ms | 4215 | 2560 | 7432.53 | 4098.43 | 0.00780657 | 5.20317 | 23.5718 | 4.68161 | 0.00163247 | 7.59935e-05 | 9.45285e-06 | 3(Loss) | true |
| simdjson (ondemand) | 911.549 | 0.0541667 | 1168.66ms | 4215 | 320 | 1825.79 | 4409.79 | 0.00467688 | 5.59853 | 25.6209 | 4.22112 | 0.00281139 | 5.63464e-05 | 9.6382e-06 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1924.3 | 0.0909411 | 986.147ms | 4215 | 640 | 2309.68 | 2088.94 | 0.207137 | 2.68623 | 12.8762 | 2.00166 | 0.000816652 | 3.29923e-05 | 1.1121e-06 | 1(Win) | true |
| Glaze | 1287.31 | 0.0366985 | 1086.22ms | 4215 | 4890 | 6421.48 | 3122.59 | 0.0376065 | 3.97696 | 18.9934 | 3.56726 | 0.00102783 | 6.4479e-05 | 1.10619e-05 | 2(Loss) | true |
| simdjson (reflection) | 1271.27 | 0.101247 | 1096.81ms | 4215 | 80 | 819.923 | 3161.97 | 0.00632476 | 4.02997 | 16.6702 | 3.3879 | 0.00310498 | 6.22776e-05 | 8.8968e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1166.05 | 0.196906 | 1127.45ms | 4215 | 30 | 1382.29 | 3447.3 | 0.169501 | 4.38807 | 21.4548 | 3.19075 | 0.00255437 | 3.95413e-05 | 7.90826e-06 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1641.13 | 0.0413341 | 973.544ms | 4215 | 4890 | 5012.3 | 2449.38 | 0.215265 | 3.12547 | 13.5701 | 2.76228 | 0.001312 | 8.36432e-05 | 1.80483e-05 | 1(Win) | true |
| simdjson (reflection) | 1429.74 | 0.038014 | 1015.05ms | 4215 | 320 | 365.523 | 2811.51 | 0.0372215 | 3.58805 | 15.5108 | 3.08565 | 0.00216044 | 6.07948e-05 | 1.4828e-06 | 2(Loss) | true |
| Glaze | 924.123 | 0.0989569 | 1167.07ms | 4215 | 320 | 5928.95 | 4349.79 | 0.0116371 | 5.52021 | 28.0273 | 5.89158 | 0.00532696 | 5.5605e-05 | 7.414e-07 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 5392.85 | 0.132728 | 822.387ms | 4215 | 1280 | 1252.84 | 745.383 | 0.0671247 | 0.988835 | 4.84531 | 0.52764 | 0.000711558 | 6.87648e-05 | 2.72464e-05 | 1(Win) | true |
| simdjson (reflection) | 4384.16 | 0.135796 | 840.192ms | 4215 | 2560 | 3968.59 | 916.877 | 0.26116 | 1.19457 | 6.24887 | 0.71815 | 0.000610913 | 5.00445e-05 | 1.66815e-05 | 2(Loss) | true |
| Glaze | 2778.27 | 0.0364142 | 899.72ms | 4215 | 640 | 177.651 | 1446.85 | 0.0412365 | 1.87233 | 9.10605 | 1.49395 | 0.001045 | 3.78114e-05 | 9.6382e-06 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1760.03 | 0.283742 | 792.844ms | 1213 | 30 | 104.34 | 657.267 | 0.313448 | 2.99008 | 13.3842 | 2.28689 | 0.00170376 | 0.00010992 | 0 | 1(Win) | true |
| simdjson (reflection) | 947.871 | 0.122438 | 849.826ms | 1213 | 1280 | 2858.05 | 1220.43 | 0.133101 | 5.5074 | 26.4279 | 6.15334 | 0.000833419 | 0.000188067 | 3.92879e-05 | 2(Loss) | true |
| Glaze | 817.919 | 0.0430364 | 871.339ms | 1213 | 4890 | 1811.68 | 1414.33 | 0.230891 | 6.31438 | 23.1946 | 3.3446 | 0.00135714 | 0.000248501 | 5.98492e-05 | 3(Loss) | true |
| simdjson (ondemand) | 361.027 | 0.0478825 | 1051.61ms | 1213 | 2560 | 6026.1 | 3204.21 | 0.180757 | 14.0881 | 58.7197 | 11.8104 | 0.00363413 | 0.000213185 | 6.95589e-05 | 4(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2110.1 | 0.0654991 | 779.552ms | 1213 | 640 | 82.5212 | 548.223 | 0.0362096 | 2.57105 | 11.958 | 1.97115 | 0.0023869 | 9.14571e-05 | 1.41694e-05 | 1(Win) | true |
| simdjson (reflection) | 1015.21 | 0.188695 | 836.529ms | 1213 | 40 | 184.922 | 1139.47 | 0.0124342 | 5.06667 | 25.202 | 5.83759 | 0.00197857 | 0.00010305 | 0 | 2(Loss) | true |
| Glaze | 877.054 | 0.0460599 | 859.049ms | 1213 | 4890 | 1804.78 | 1318.97 | 0.0343146 | 5.89497 | 21.6867 | 3.00165 | 0.00157951 | 0.000188483 | 6.17037e-05 | 3(Loss) | true |
| simdjson (ondemand) | 377.771 | 0.0537011 | 1033.53ms | 1213 | 80 | 216.331 | 3062.19 | 0.0567727 | 13.5691 | 57.2605 | 11.4947 | 0.00555441 | 0.000360676 | 0.000185491 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1391.21 | 0.0825164 | 808.182ms | 1213 | 2560 | 1205.19 | 831.511 | 0.726346 | 3.76851 | 14.8252 | 2.615 | 0.00165267 | 0.000156508 | 3.22032e-05 | 1(Win) | true |
| simdjson (reflection) | 313.459 | 0.0500693 | 1104.33ms | 1213 | 2560 | 8740.68 | 3690.46 | 0.0237888 | 16.0749 | 74.9959 | 16.338 | 0.0168507 | 0.000253117 | 3.9932e-05 | 2(Loss) | true |
| Glaze | 268.265 | 0.0582346 | 1165.93ms | 1213 | 1280 | 8071.7 | 4312.17 | 0.166976 | 18.9346 | 87.0684 | 18.3512 | 0.0295117 | 0.000213829 | 7.21352e-05 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3050.42 | 0.187647 | 771.768ms | 1213 | 320 | 162.045 | 379.228 | 0.228782 | 1.83045 | 8.05936 | 0.97197 | 0.000826979 | 7.9864e-05 | 1.80338e-05 | 1(Win) | true |
| simdjson (reflection) | 2964.46 | 0.138945 | 784.038ms | 1213 | 80 | 23.5184 | 390.225 | 0.192567 | 1.88472 | 8.70074 | 1.11789 | 0.000824402 | 8.24402e-05 | 0 | 2(Loss) | true |
| Glaze | 955.763 | 0.07587 | 864.303ms | 1213 | 1280 | 1079.37 | 1210.35 | 0.174683 | 5.46902 | 19.723 | 2.73207 | 0.00121535 | 0.000257626 | 0.000128813 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1847.04 | 0.0344741 | 5653.97ms | 94653 | 1280 | 363339 | 48871.8 | 0.0652482 | 2.72556 | 12.3327 | 2.38565 | 0.00739205 | 1.89178e-05 | 1.33547e-05 | 1(Win) | true |
| Glaze | 1406.06 | 0.0320303 | 7176.69ms | 94653 | 4890 | 2.06773e+06 | 64199.5 | 0.41373 | 3.57022 | 15.538 | 3.09688 | 0.0121073 | 1.58258e-05 | 9.47817e-06 | 2(Loss) | true |
| simdjson (reflection) | 1400.15 | 0.0374292 | 7188.65ms | 94653 | 1280 | 745330 | 64470.2 | 0.0507656 | 3.57806 | 14.1828 | 2.60921 | 0.00750279 | 1.81337e-05 | 1.16874e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1382.78 | 0.043725 | 7283.6ms | 94653 | 640 | 521441 | 65280.3 | 0.101329 | 3.63815 | 14.4632 | 2.89445 | 0.0111542 | 2.42333e-05 | 1.67553e-05 | 4(Loss) | true |
| Jsonifier (two-stage) | 1379.34 | 0.0484917 | 7289.82ms | 94653 | 4890 | 4.92461e+06 | 65443.2 | 0.103243 | 3.62161 | 16.3086 | 2.90689 | 0.0128317 | 2.56561e-05 | 1.83211e-05 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3070.68 | 0.0320736 | 4925.33ms | 94653 | 2560 | 227581 | 29396.8 | 0.110546 | 1.63547 | 8.37531 | 1.48978 | 0.00445995 | 6.94147e-06 | 3.50788e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1994.74 | 0.0166038 | 6569.21ms | 94653 | 4890 | 276070 | 45253 | 0.14715 | 2.52774 | 12.3513 | 2.00955 | 0.00878394 | 2.33357e-05 | 1.89174e-05 | 2(Loss) | true |
| Glaze | 1990.49 | 0.0962905 | 6540.24ms | 94653 | 4890 | 9.32452e+06 | 45349.8 | 0.341837 | 2.51519 | 11.7749 | 2.23988 | 0.00933778 | 1.06232e-05 | 5.6627e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1962.21 | 0.0203097 | 6594.09ms | 94653 | 4890 | 426871 | 46003.4 | 0.168822 | 2.55341 | 10.6417 | 2.02188 | 0.00734208 | 8.77816e-06 | 4.85899e-06 | 4(Loss) | true |
| simdjson (reflection) | 1796.7 | 0.0264942 | 7035.98ms | 94653 | 2560 | 453586 | 50241.1 | 0.0465723 | 2.79048 | 11.1331 | 1.89915 | 0.00402277 | 9.60333e-06 | 5.63737e-06 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15999.5 | 0.042633 | 1311.29ms | 94653 | 160 | 925.692 | 5641.93 | 0.0212648 | 0.318376 | 1.28744 | 0.180375 | 8.8349e-05 | 4.9523e-06 | 2.31107e-06 | 1(Win) | true |
| simdjson (reflection) | 13622.6 | 0.0930946 | 1443.84ms | 94653 | 30 | 1141.62 | 6626.37 | 0.0080493 | 0.373538 | 2.03779 | 0.29568 | 0.000254262 | 4.22596e-06 | 0 | 2(Loss) | true |
| Glaze | 7786.59 | 0.0335704 | 1899.59ms | 94653 | 4890 | 74062.1 | 11592.8 | 0.0387777 | 0.642908 | 3.47115 | 0.569237 | 8.07794e-05 | 1.06924e-05 | 5.38832e-06 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16215.7 | 0.080338 | 1298.1ms | 94653 | 30 | 600.01 | 5566.7 | 0.0101806 | 0.314165 | 1.28201 | 0.179139 | 6.58546e-05 | 1.76082e-06 | 0 | 1(Win) | true |
| simdjson (reflection) | 13775.5 | 0.101629 | 1402.82ms | 94653 | 160 | 7095.95 | 6552.78 | 0.0212651 | 0.369102 | 2.03222 | 0.294423 | 0.000148635 | 2.04695e-06 | 5.28245e-07 | 2(Loss) | true |
| Glaze | 9291.81 | 0.295089 | 1718.35ms | 94653 | 320 | 262982 | 9714.81 | 0.133798 | 0.54069 | 3.41879 | 0.557426 | 6.48091e-05 | 2.74027e-06 | 6.93322e-07 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2116.85 | 0.0397219 | 6357.08ms | 124597 | 1280 | 636364 | 56133 | 0.11888 | 2.35951 | 10.5897 | 2.04422 | 0.00721692 | 7.57442e-06 | 4.0004e-06 | 1(Win) | true |
| simdjson (reflection) | 1796.7 | 0.0335261 | 7349.76ms | 124597 | 1280 | 629276 | 66135.1 | 0.312573 | 2.77562 | 11.1262 | 2.00048 | 0.00582754 | 1.04838e-05 | 6.10719e-06 | 2(Loss) | true |
| simdjson (ondemand) | 1760.15 | 0.048185 | 7473.1ms | 124597 | 640 | 677207 | 67508.5 | 0.0218909 | 2.83432 | 11.3319 | 2.21555 | 0.00849568 | 9.96964e-06 | 5.8313e-06 | 3(Loss) | true |
| Jsonifier (two-stage) | 1721.07 | 0.0338311 | 7696.72ms | 124597 | 1280 | 698332 | 69041.4 | 0.443435 | 2.92378 | 13.1265 | 2.31133 | 0.0115158 | 5.14973e-05 | 4.47004e-05 | 4(Loss) | true |
| Glaze | 1633.06 | 0.0809139 | 8134.54ms | 124597 | 320 | 1.1092e+06 | 72762.2 | 0.0267467 | 3.06841 | 13.7705 | 2.73946 | 0.0124064 | 2.94449e-05 | 1.9864e-05 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3287.99 | 0.226572 | 5602.98ms | 124597 | 30 | 201136 | 36139.1 | 0.0646158 | 1.53692 | 7.58063 | 1.36363 | 0.00464431 | 3.21035e-06 | 1.60518e-06 | 1(Win) | true |
| simdjson (ondemand) | 2492.84 | 0.048189 | 6728.95ms | 124597 | 640 | 337678 | 47666.5 | 0.0413951 | 1.99591 | 8.42167 | 1.55194 | 0.00555774 | 1.40578e-05 | 1.07221e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2437.99 | 0.0216754 | 6934.93ms | 124597 | 4890 | 545753 | 48738.9 | 0.0328768 | 2.0452 | 10.1172 | 1.63042 | 0.00725728 | 8.11286e-06 | 5.19794e-06 | 3(Loss) | true |
| simdjson (reflection) | 2276.77 | 0.0292948 | 7230.43ms | 124597 | 2560 | 598410 | 52190.3 | 0.0602539 | 2.19456 | 8.79951 | 1.45988 | 0.00332086 | 1.43337e-05 | 1.09635e-05 | 4(Loss) | true |
| Glaze | 2230.05 | 0.0209759 | 7338.14ms | 124597 | 4890 | 610854 | 53283.6 | 0.0322122 | 2.25241 | 10.9166 | 2.08995 | 0.00875664 | 9.49482e-06 | 5.70182e-06 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18369.2 | 0.0376613 | 1448.1ms | 136037 | 4890 | 34596.8 | 7062.65 | 0.0430139 | 0.271385 | 0.922971 | 0.125973 | 2.82583e-05 | 3.90246e-06 | 1.52431e-06 | 1(Win) | true |
| Glaze | 7142.89 | 0.0355405 | 2566.18ms | 136076 | 2560 | 106734 | 18168 | 0.0725058 | 0.696214 | 3.7982 | 0.637872 | 7.80814e-05 | 1.11266e-05 | 7.50959e-06 | 2(Loss) | true |
| simdjson (reflection) | 604.72 | 0.190926 | 5651.94ms | 136037 | 640 | 1.07378e+08 | 214537 | 0.0327323 | 8.18157 | 34.726 | 7.10955 | 0.026478 | 0.0115912 | 0.000112619 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18512.5 | 0.0905333 | 1442.64ms | 136037 | 320 | 12881.1 | 7007.98 | 0.14009 | 0.269436 | 0.919199 | 0.12512 | 3.21833e-05 | 1.10264e-06 | 1.83774e-07 | 1(Win) | true |
| Glaze | 8077.87 | 0.0309702 | 2351.87ms | 136076 | 2560 | 63372.1 | 16065.1 | 0.0615599 | 0.620975 | 3.76371 | 0.630104 | 6.40927e-05 | 3.17206e-06 | 1.28892e-06 | 2(Loss) | true |
| simdjson (reflection) | 599.967 | 0.133113 | 5724.97ms | 136037 | 1280 | 1.0605e+08 | 216237 | 0.0329749 | 8.28898 | 34.7292 | 7.11039 | 0.0265788 | 0.0348136 | 8.98767e-05 | 3(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 927.849 | 0.167963 | 7208.16ms | 2251027 | 30 | 4.53061e+08 | 2.31368e+06 | 0.00265083 | 5.38632 | 29.164 | 6.23684 | 0.0179425 | 0.0645941 | 0.00015972 | 1(Win) | true |
| Glaze | 846.563 | 0.237632 | 7894.64ms | 2251027 | 30 | 1.08936e+09 | 2.53584e+06 | 0.230149 | 5.92054 | 30.3115 | 5.64318 | 0.00977813 | 0.0634972 | 0.00232442 | 2(Loss) | true |
| simdjson (reflection) | 834.363 | 0.116886 | 7989.66ms | 2251027 | 80 | 7.23546e+08 | 2.57292e+06 | 0.0203405 | 5.95849 | 29.0646 | 5.33689 | 0.0106677 | 0.101592 | 0.00108357 | 3(Loss) | true |
| Jsonifier (two-stage) | 786.161 | 0.0911308 | 8494.83ms | 2251027 | 160 | 9.90806e+08 | 2.73067e+06 | 0.00647098 | 6.34194 | 31.6535 | 6.57436 | 0.023295 | 0.102596 | 0.00201854 | 4(Loss) | true |
| simdjson (ondemand) | 754.75 | 0.0970281 | 8780.13ms | 2251027 | 160 | 1.21862e+09 | 2.84431e+06 | 0.488638 | 6.63206 | 30.7464 | 5.8767 | 0.0145832 | 0.108987 | 0.0038182 | 5(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1112.7 | 0.136827 | 7167.46ms | 2251027 | 40 | 2.78745e+08 | 1.92931e+06 | 0.0493133 | 4.51758 | 24.2525 | 5.06563 | 0.0174678 | 0.0416713 | 0.000640008 | 1(Win) | true |
| Glaze | 1001.31 | 0.0902685 | 7879.12ms | 2251027 | 80 | 2.99631e+08 | 2.14394e+06 | 0.507635 | 5.01432 | 25.3557 | 4.46505 | 0.00901807 | 0.040128 | 0.000113754 | 2(Loss) | true |
| simdjson (reflection) | 987.142 | 0.0916482 | 7914.53ms | 2251027 | 160 | 6.35581e+08 | 2.17471e+06 | 0.0131966 | 5.04733 | 24.1866 | 4.17432 | 0.00907657 | 0.0750685 | 0.00079424 | 3(Loss) | true |
| Jsonifier (two-stage) | 915.22 | 0.055221 | 8461.12ms | 2251027 | 160 | 2.68435e+08 | 2.34561e+06 | 0.443394 | 5.45031 | 26.7911 | 5.41749 | 0.0227859 | 0.0787302 | 0.000365439 | 4(Loss) | true |
| simdjson (ondemand) | 901.215 | 0.0753226 | 8653.63ms | 2251027 | 160 | 5.15081e+08 | 2.38206e+06 | 0.209597 | 5.55801 | 25.8224 | 4.70769 | 0.0111891 | 0.0752937 | 0.000432508 | 5(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1671.94 | 0.126577 | 7549ms | 2090326 | 40 | 9.11073e+07 | 1.19232e+06 | 0.0596422 | 2.98637 | 9.88933 | 0.875174 | 0.00523038 | 0.0522037 | 6.8231e-05 | 1(Win) | true |
| simdjson (reflection) | 1573.49 | 0.06935 | 8022.74ms | 2090326 | 160 | 1.23513e+08 | 1.26692e+06 | 0.208111 | 3.18445 | 10.1384 | 0.578353 | 0.0048875 | 0.0508221 | 0.000118866 | 2(Loss) | true |
| Glaze | 1437.08 | 0.0794913 | 8786.74ms | 2090234 | 160 | 1.9453e+08 | 1.38712e+06 | 0.19046 | 3.44933 | 9.59424 | 0.598256 | 0.0117721 | 0.0697004 | 0.000776127 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1689.13 | 0.0530386 | 7507.7ms | 2090326 | 80 | 3.13458e+07 | 1.18019e+06 | 0.0459704 | 2.99044 | 9.88918 | 0.875141 | 0.00516704 | 0.0520955 | 0.000382811 | 1(Win) | true |
| simdjson (reflection) | 1578.09 | 0.0632858 | 8030.51ms | 2090326 | 320 | 2.04517e+08 | 1.26323e+06 | 0.0624907 | 3.18151 | 10.1382 | 0.578319 | 0.00485295 | 0.0509427 | 0.000101189 | 2(Loss) | true |
| Glaze | 1516.2 | 0.127674 | 8313.3ms | 2090234 | 40 | 1.12704e+08 | 1.31474e+06 | 0.09752 | 3.2891 | 9.5901 | 0.597292 | 0.011742 | 0.0437896 | 0.000150222 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1917.93 | 0.0607713 | 8293.44ms | 5373214 | 160 | 4.21815e+08 | 2.67179e+06 | 0.0112638 | 2.60094 | 14.0465 | 2.96474 | 0.0057525 | 0.0382791 | 0.000213339 | 1(Win) | true |
| simdjson (reflection) | 1872.34 | 0.0954505 | 8543.8ms | 5373214 | 160 | 1.09188e+09 | 2.73684e+06 | 0.715976 | 2.66739 | 12.9397 | 2.26884 | 0.00473077 | 0.0613191 | 0.00037497 | 2(Loss) | true |
| Jsonifier (two-stage) | 1849.95 | 0.157448 | 8622.78ms | 5373214 | 40 | 7.60826e+08 | 2.76997e+06 | 0.0427685 | 2.69708 | 14.1134 | 2.79798 | 0.00721187 | 0.0626396 | 0.000164538 | 3(Loss) | true |
| simdjson (ondemand) | 1717.51 | 0.151492 | 9323.26ms | 5373214 | 40 | 8.17168e+08 | 2.98356e+06 | 0.324628 | 2.91111 | 13.6435 | 2.49451 | 0.00636105 | 0.0649936 | 0.000383844 | 4(Loss) | true |
| Glaze | 1540.87 | 0.0901168 | 10243ms | 5373214 | 160 | 1.43703e+09 | 3.32558e+06 | 0.864504 | 3.22758 | 15.9033 | 2.91925 | 0.00482525 | 0.0414181 | 0.000218632 | 5(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2241.37 | 0.0980698 | 8287.94ms | 5373214 | 80 | 4.02162e+08 | 2.28623e+06 | 0.121145 | 2.23262 | 12.0134 | 2.48098 | 0.00560297 | 0.028088 | 0.000220797 | 1(Win) | true |
| simdjson (reflection) | 2204.1 | 0.104166 | 8381.68ms | 5373214 | 160 | 9.38379e+08 | 2.32489e+06 | 0.138024 | 2.26798 | 10.897 | 1.78176 | 0.00402635 | 0.0499923 | 0.00018815 | 2(Loss) | true |
| Jsonifier (two-stage) | 2136.35 | 0.074691 | 8625.67ms | 5373214 | 160 | 5.13549e+08 | 2.39863e+06 | 0.161044 | 2.32938 | 12.0798 | 2.31418 | 0.00700303 | 0.0523829 | 0.0002273 | 3(Loss) | true |
| simdjson (ondemand) | 1987.13 | 0.120333 | 9213.59ms | 5373214 | 80 | 7.7032e+08 | 2.57874e+06 | 0.281235 | 2.49824 | 11.5825 | 2.00526 | 0.00491981 | 0.0507686 | 0.000396804 | 4(Loss) | true |
| Glaze | 1756.57 | 0.174417 | 10090.7ms | 5373214 | 40 | 1.03556e+09 | 2.91722e+06 | 0.582581 | 2.83375 | 13.8606 | 2.43509 | 0.00436139 | 0.0304449 | 0.000152688 | 5(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4917.41 | 0.0627574 | 8195.76ms | 6661989 | 320 | 2.10385e+08 | 1.29201e+06 | 0.18755 | 1.01647 | 3.18686 | 0.28278 | 0.00162218 | 0.0284582 | 8.16995e-05 | 1(Win) | true |
| Glaze | 3257.03 | 0.249971 | 6069.83ms | 6661897 | 80 | 1.90205e+09 | 1.95064e+06 | 0.000500475 | 1.52996 | 4.33453 | 0.464368 | 0.00373237 | 0.0633824 | 0.00249128 | 2(Loss) | true |
| simdjson (reflection) | 435.594 | 0.496205 | 10122.8ms | 6661989 | 30 | 1.57141e+11 | 1.45855e+07 | 0.58502 | 11.3946 | 36.3503 | 4.85761 | 0.0134104 | 0.254759 | 0.097022 | 3(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4926.22 | 0.0755313 | 8200.75ms | 6661989 | 320 | 3.03658e+08 | 1.2897e+06 | 0.272719 | 1.0156 | 3.18681 | 0.28277 | 0.0016255 | 0.0284199 | 0.000119419 | 1(Win) | true |
| Glaze | 3922.89 | 0.151328 | 5065.22ms | 6661897 | 40 | 2.40262e+08 | 1.61954e+06 | 0.0464298 | 1.28007 | 4.33307 | 0.464028 | 0.00372574 | 0.0248237 | 4.5415e-05 | 2(Loss) | true |
| simdjson (reflection) | 433.077 | 0.596921 | 10203.2ms | 6661989 | 30 | 2.30056e+11 | 1.46703e+07 | 1.0565 | 11.4425 | 36.341 | 4.85391 | 0.0135458 | 0.254433 | 0.101313 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2576.87 | 0.0331551 | 9878.96ms | 500299 | 2560 | 9.64756e+06 | 185156 | 0.0438098 | 1.94817 | 8.83333 | 1.66416 | 0.00945875 | 0.00594624 | 8.47142e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1902.25 | 0.140068 | 6654.4ms | 500299 | 40 | 4.93702e+06 | 250821 | 0.242555 | 2.6549 | 12.0393 | 2.14582 | 0.0136615 | 0.0364877 | 9.42436e-05 | 2(Loss) | true |
| Glaze | 1822.98 | 0.0537547 | 6878.9ms | 500299 | 640 | 1.2668e+07 | 261726 | 0.000379689 | 2.75283 | 11.6158 | 2.25981 | 0.0137778 | 0.00397955 | 0.000116443 | 3(Loss) | true |
| simdjson (reflection) | 1479.8 | 0.119503 | 8482.59ms | 500299 | 40 | 5.93836e+06 | 322423 | 0.0670821 | 3.40838 | 13.7605 | 2.38943 | 0.0171766 | 0.0334756 | 0.000210474 | 4(Loss) | true |
| simdjson (ondemand) | 1445.1 | 0.22608 | 8681.13ms | 500299 | 40 | 2.22867e+07 | 330165 | 0.042512 | 3.47 | 14.156 | 2.44051 | 0.016462 | 0.036731 | 0.000145613 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3283.09 | 0.116407 | 9512.32ms | 500299 | 30 | 858567 | 145327 | 0.0493355 | 1.53801 | 7.71274 | 1.39103 | 0.00654915 | 0.00271038 | 1.65901e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2269.04 | 0.0965043 | 6489.75ms | 500299 | 320 | 1.3177e+07 | 210275 | 0.116152 | 2.21787 | 10.9194 | 1.87293 | 0.0102493 | 0.0236314 | 3.06129e-05 | 2(Loss) | true |
| Glaze | 2158.27 | 0.0513074 | 6744.34ms | 500299 | 640 | 8.23357e+06 | 221067 | 0.177964 | 2.30697 | 10.4873 | 1.98596 | 0.00891888 | 0.00151959 | 2.03035e-05 | 3(Loss) | true |
| simdjson (reflection) | 1725.58 | 0.108453 | 8119.46ms | 500299 | 160 | 1.43879e+07 | 276500 | 0.0545007 | 2.90225 | 12.6336 | 2.11405 | 0.0107323 | 0.0179967 | 2.06377e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1721 | 0.0515917 | 8078.3ms | 500299 | 640 | 1.30929e+07 | 277235 | 0.098551 | 2.89023 | 13.0348 | 2.16497 | 0.00931978 | 0.0170327 | 2.91076e-05 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11926.1 | 0.0333416 | 4768.7ms | 500299 | 2560 | 455487 | 40006.6 | 0.0648301 | 0.41797 | 1.86392 | 0.223093 | 0.00119009 | 0.00378236 | 4.26386e-06 | 1(Win) | true |
| simdjson (reflection) | 11761.4 | 0.0587387 | 4803.68ms | 500299 | 1280 | 726772 | 40566.7 | 0.222942 | 0.424407 | 1.90819 | 0.192705 | 0.000981493 | 0.002701 | 9.35066e-06 | 2(Loss) | true |
| Glaze | 5881.23 | 0.103723 | 8901.66ms | 500299 | 1280 | 9.06322e+06 | 81126.3 | 0.222868 | 0.844173 | 3.76492 | 0.550525 | 0.00134294 | 0.0284084 | 9.85973e-06 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12002.5 | 0.02426 | 4743.98ms | 500299 | 4890 | 454785 | 39752 | 0.3571 | 0.416977 | 1.86282 | 0.222843 | 0.00116266 | 0.00369394 | 5.10206e-06 | 1(Win) | true |
| simdjson (reflection) | 11927.5 | 0.039391 | 4772.48ms | 500299 | 2560 | 635618 | 40002 | 0.0120741 | 0.423117 | 1.90708 | 0.192453 | 0.000970089 | 0.00276652 | 5.16566e-06 | 2(Loss) | true |
| Glaze | 7098.13 | 0.0556374 | 7468.6ms | 500299 | 1280 | 1.79026e+06 | 67218 | 0.0324214 | 0.701556 | 3.75128 | 0.547385 | 0.00133325 | 0.00087022 | 1.22146e-05 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4006.06 | 0.0414732 | 7201.31ms | 1151920 | 1280 | 1.6556e+07 | 274224 | 0.19855 | 1.25183 | 5.90365 | 1.12915 | 0.00445548 | 0.0183151 | 5.85008e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3703.14 | 0.0448951 | 7803.19ms | 1151920 | 1280 | 2.27046e+07 | 296656 | 0.205823 | 1.35941 | 6.01296 | 0.970625 | 0.00651866 | 0.0551589 | 0.000123136 | 2(Loss) | true |
| simdjson (reflection) | 3034.56 | 0.0891644 | 9476.92ms | 1151920 | 320 | 3.33416e+07 | 362015 | 0.101045 | 1.65733 | 6.7427 | 1.07182 | 0.00746478 | 0.0443034 | 9.48037e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2971.41 | 0.059628 | 9611.87ms | 1151920 | 640 | 3.11029e+07 | 369709 | 0.00772288 | 1.68709 | 6.91579 | 1.09416 | 0.0071957 | 0.0473797 | 6.6419e-05 | 4(Loss) | true |
| Glaze | 2573.29 | 0.0282441 | 5531.27ms | 1151920 | 640 | 9.30466e+06 | 426907 | 0.321901 | 1.96305 | 8.47623 | 1.61239 | 0.00725833 | 0.0152166 | 0.000115828 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4716.41 | 0.0606932 | 7038.64ms | 1151920 | 640 | 1.27904e+07 | 232922 | 0.00727629 | 1.0659 | 5.41709 | 1.01078 | 0.00318375 | 0.0121431 | 1.4469e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 4368.64 | 0.0404997 | 7591.87ms | 1151920 | 1280 | 1.3276e+07 | 251464 | 0.221604 | 1.15366 | 5.52682 | 0.852368 | 0.00485102 | 0.0457024 | 2.38983e-05 | 2(Loss) | true |
| simdjson (reflection) | 3548.43 | 0.0714661 | 9081.98ms | 1151920 | 320 | 1.56647e+07 | 309589 | 0.187487 | 1.41566 | 6.25046 | 0.95119 | 0.00477242 | 0.0346039 | 2.01294e-05 | 3(Loss) | true |
| simdjson (ondemand) | 3516.62 | 0.0392078 | 9022.82ms | 1151920 | 1280 | 1.92021e+07 | 312389 | 0.202236 | 1.42661 | 6.4253 | 0.973455 | 0.0042739 | 0.0337103 | 3.02464e-05 | 4(Loss) | true |
| Glaze | 2881.46 | 0.0984708 | 5424.89ms | 1151920 | 40 | 5.6376e+06 | 381250 | 0.0593094 | 1.75202 | 7.99466 | 1.49565 | 0.00531172 | 0.00988267 | 1.95543e-05 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 19595.1 | 0.0986655 | 7817.96ms | 1439562 | 2560 | 1.22331e+07 | 70062 | 0.326635 | 0.256623 | 0.696963 | 0.0780071 | 0.000491513 | 0.0185453 | 5.30869e-06 | 1(Win) | true |
| Glaze | 5695.9 | 0.211309 | 6393.19ms | 1439584 | 320 | 8.30113e+07 | 241032 | 0.211023 | 0.87662 | 3.12255 | 0.499206 | 0.000882599 | 0.0618319 | 7.54124e-06 | 2(Loss) | true |
| simdjson (reflection) | 563.132 | 0.885357 | 7671.12ms | 1439562 | 40 | 1.86354e+10 | 2.43793e+06 | 0.133754 | 8.93353 | 35.565 | 6.42592 | 0.0160157 | 0.311129 | 0.0145127 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 19744 | 0.0606825 | 7765.09ms | 1439562 | 4890 | 8.70615e+06 | 69533.7 | 0.0548951 | 0.255581 | 0.696576 | 0.0779196 | 0.000487325 | 0.0183495 | 4.70562e-06 | 1(Win) | true |
| Glaze | 7901.74 | 0.0794403 | 9302.62ms | 1439584 | 2560 | 4.87697e+07 | 173746 | 0.077658 | 0.633458 | 3.11679 | 0.497885 | 0.000878556 | 0.0178785 | 1.30127e-05 | 2(Loss) | true |
| simdjson (reflection) | 552.745 | 0.535039 | 7721.61ms | 1439562 | 160 | 2.82554e+10 | 2.48374e+06 | 0.0076058 | 9.00947 | 35.564 | 6.42575 | 0.0161659 | 0.311793 | 0.00632014 | 3(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2663.89 | 0.0778556 | 2776.64ms | 56369 | 160 | 39495.5 | 20180.1 | 0.0179909 | 1.90049 | 8.63798 | 1.73746 | 0.00190098 | 1.71859e-05 | 1.03115e-05 | 1(Win) | true |
| Glaze | 2006.57 | 0.027432 | 3418.13ms | 56369 | 4890 | 264116 | 26790.8 | 0.257712 | 2.50924 | 11.2531 | 2.284 | 0.00418371 | 5.51616e-05 | 3.41346e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1847.99 | 0.0947106 | 3647.13ms | 56369 | 80 | 60725.5 | 29089.9 | 0.0363396 | 2.73716 | 12.6223 | 2.21794 | 0.00335446 | 6.65259e-06 | 1.10877e-06 | 3(Loss) | true |
| simdjson (reflection) | 1597.53 | 0.0608633 | 4112.82ms | 56369 | 640 | 268456 | 33650.5 | 0.126602 | 3.13989 | 13.6415 | 2.32082 | 0.00318282 | 2.66104e-05 | 1.51346e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1342.59 | 0.176812 | 4769.72ms | 56369 | 30 | 150363 | 40040.3 | 0.102209 | 3.77031 | 14.9169 | 2.72591 | 0.00916993 | 1.36009e-05 | 8.87012e-06 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3905.69 | 0.185477 | 2473.93ms | 56369 | 1280 | 834205 | 13763.9 | 0.116836 | 1.29792 | 6.59196 | 1.26875 | 0.00131328 | 3.13642e-05 | 1.16282e-05 | 1(Win) | true |
| Glaze | 2910.13 | 0.0687886 | 2934.52ms | 56369 | 2560 | 413359 | 18472.6 | 0.442341 | 1.73268 | 8.96184 | 1.75726 | 0.00208114 | 1.37695e-05 | 5.68242e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2393.93 | 0.0312174 | 3343.26ms | 56369 | 2560 | 125803 | 22455.8 | 0.118778 | 2.10198 | 10.5828 | 1.75102 | 0.00251855 | 2.04429e-05 | 1.04986e-05 | 3(Loss) | true |
| simdjson (reflection) | 1820.88 | 0.0386576 | 4075.56ms | 56369 | 2560 | 333449 | 29522.9 | 0.00690057 | 2.74311 | 12.0995 | 1.9724 | 0.00317591 | 4.31033e-05 | 2.88279e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1637.92 | 0.0228223 | 4419.77ms | 56369 | 4890 | 274361 | 32820.7 | 0.13582 | 3.05763 | 12.7229 | 2.23012 | 0.00835163 | 2.10525e-05 | 1.03358e-05 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13458.4 | 0.0381453 | 1142.59ms | 56369 | 4890 | 11352.3 | 3994.35 | 0.299467 | 0.376664 | 1.36923 | 0.22131 | 0.000266945 | 1.00855e-05 | 3.21066e-06 | 1(Win) | true |
| simdjson (reflection) | 13059.2 | 0.0240897 | 1157.84ms | 56369 | 4890 | 4808.58 | 4116.45 | 0.0339027 | 0.390749 | 1.6769 | 0.268392 | 0.000188979 | 9.59207e-06 | 2.48509e-06 | 2(Loss) | true |
| Glaze | 6219.32 | 0.0574474 | 1611.9ms | 56369 | 2560 | 63121.4 | 8643.66 | 0.43165 | 0.808398 | 3.05349 | 0.466196 | 8.30812e-05 | 1.22796e-05 | 4.44892e-06 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13985.5 | 0.127173 | 1132.46ms | 56369 | 160 | 3823.23 | 3843.81 | 0.0320218 | 0.365891 | 1.35912 | 0.219021 | 0.0002834 | 9.53538e-06 | 2.88279e-06 | 1(Win) | true |
| simdjson (reflection) | 13398.1 | 0.0341463 | 1139.37ms | 56369 | 2560 | 4805.29 | 4012.33 | 0.0285335 | 0.381019 | 1.66689 | 0.266122 | 0.000194484 | 1.0658e-05 | 4.01234e-06 | 2(Loss) | true |
| Glaze | 7183.74 | 0.0395879 | 1535.69ms | 56369 | 4890 | 42915.4 | 7483.24 | 0.0845655 | 0.703024 | 2.97538 | 0.448722 | 4.77245e-05 | 6.59908e-06 | 1.82481e-06 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3110.33 | 0.0201671 | 3332.57ms | 83958 | 4890 | 131798 | 25742.8 | 0.17335 | 1.62351 | 7.19747 | 1.43801 | 0.00215701 | 1.10387e-05 | 5.18567e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2544.15 | 0.0329016 | 3894.73ms | 83958 | 1280 | 137240 | 31471.6 | 0.06785 | 1.97961 | 9.06939 | 1.52442 | 0.00309922 | 1.90851e-05 | 1.01427e-05 | 2(Loss) | true |
| Glaze | 2400.44 | 0.0391147 | 4077.97ms | 83958 | 2560 | 435777 | 33355.9 | 0.0362389 | 2.10712 | 10.0082 | 2.0806 | 0.00427739 | 1.9434e-05 | 9.75655e-06 | 3(Loss) | true |
| simdjson (reflection) | 2274.74 | 0.0854361 | 4279.12ms | 83958 | 160 | 144699 | 35199 | 0.0553233 | 2.22388 | 9.63816 | 1.58095 | 0.00248532 | 9.7519e-06 | 3.20101e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1882.3 | 0.0398941 | 4981.28ms | 83958 | 1280 | 368617 | 42537.7 | 0.0515821 | 2.65204 | 10.4827 | 1.84918 | 0.0069096 | 2.17184e-05 | 1.2925e-05 | 5(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4121.25 | 0.0568155 | 3037.67ms | 83958 | 320 | 38989.6 | 19428.2 | 0.207086 | 1.22461 | 5.83202 | 1.12554 | 0.00183812 | 7.92807e-06 | 2.49381e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3274.17 | 0.029476 | 3547.73ms | 83958 | 2560 | 133015 | 24454.6 | 0.088461 | 1.53916 | 7.69613 | 1.21043 | 0.00183304 | 1.31623e-05 | 6.36014e-06 | 2(Loss) | true |
| Glaze | 3248.92 | 0.0568281 | 3548.17ms | 83958 | 1280 | 251064 | 24644.7 | 0.0233846 | 1.55309 | 8.49046 | 1.73169 | 0.00202949 | 7.66752e-06 | 3.03351e-06 | 3(Loss) | true |
| simdjson (reflection) | 2599.19 | 0.0239406 | 4198ms | 83958 | 2560 | 139238 | 30805.2 | 0.00638548 | 1.94315 | 8.59057 | 1.3444 | 0.00229767 | 9.05401e-06 | 2.75435e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2342.9 | 0.0214651 | 4560.49ms | 83958 | 4890 | 263141 | 34174.9 | 0.0465861 | 2.14947 | 9.00966 | 1.51675 | 0.0056412 | 1.08293e-05 | 4.29663e-06 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18249.6 | 0.0725468 | 1231.87ms | 94370 | 640 | 8191.77 | 4931.52 | 0.0431033 | 0.279144 | 0.85986 | 0.132182 | 0.000160936 | 4.90092e-06 | 1.87096e-06 | 1(Win) | true |
| Glaze | 6000.71 | 0.141547 | 2253.54ms | 94370 | 640 | 288433 | 14997.9 | 0.0329216 | 0.84041 | 3.65734 | 0.618163 | 0.00034174 | 5.89435e-06 | 1.57293e-06 | 2(Loss) | true |
| simdjson (reflection) | 522.905 | 0.167431 | 9174.67ms | 94370 | 2560 | 2.12587e+08 | 172112 | 0.262705 | 9.50209 | 38.7932 | 7.53339 | 0.0223265 | 0.00355583 | 0.000230112 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18470.5 | 0.0349153 | 1225.56ms | 94370 | 2560 | 7409.42 | 4872.55 | 0.0145046 | 0.27588 | 0.854127 | 0.130889 | 0.000163105 | 4.25519e-06 | 1.45703e-06 | 1(Win) | true |
| Glaze | 7099.05 | 0.0423085 | 2013.14ms | 94370 | 2560 | 73648.2 | 12677.5 | 0.0432886 | 0.712939 | 3.60407 | 0.605966 | 0.000287817 | 1.39453e-05 | 7.48384e-06 | 2(Loss) | true |
| simdjson (reflection) | 514.573 | 0.230407 | 9377.74ms | 94370 | 1280 | 2.07862e+08 | 174899 | 0.0926797 | 9.67514 | 38.791 | 7.53269 | 0.0224695 | 0.0090922 | 0.000183843 | 3(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2160.83 | 0.0202316 | 3103.38ms | 53331 | 2560 | 58052.5 | 23537.4 | 0.164063 | 2.34171 | 8.4621 | 1.64303 | 0.00113792 | 3.03382e-05 | 1.76814e-05 | 1(Win) | true |
| simdjson (reflection) | 1757.13 | 0.049002 | 3631.99ms | 53331 | 1280 | 257506 | 28945.1 | 0.058382 | 2.85977 | 10.7883 | 1.88224 | 0.00204445 | 3.12758e-05 | 1.66414e-05 | 2(Loss) | true |
| simdjson (ondemand) | 1477.93 | 0.120658 | 4183.47ms | 53331 | 80 | 137927 | 34413.2 | 0.00486756 | 3.40561 | 11.0519 | 2.03758 | 0.00252152 | 1.38287e-05 | 7.73471e-06 | 3(Loss) | true |
| Jsonifier (two-stage) | 1460.78 | 0.146956 | 4247.54ms | 53331 | 320 | 837754 | 34817.4 | 0.0865556 | 3.45496 | 11.0446 | 1.9156 | 0.0124286 | 9.77972e-05 | 5.29711e-05 | 4(Loss) | true |
| Glaze | 1426.11 | 0.0572214 | 4298.7ms | 53331 | 2560 | 1.06613e+06 | 35663.7 | 0.00301326 | 3.53833 | 11.6651 | 2.2824 | 0.0222504 | 0.000138785 | 9.29045e-05 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3027.17 | 0.0314759 | 2883.8ms | 53331 | 4890 | 136757 | 16801.3 | 0.173035 | 1.66329 | 6.24427 | 1.14436 | 0.000753664 | 1.68834e-05 | 9.64766e-06 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1925.06 | 0.181654 | 3970.58ms | 53331 | 160 | 368538 | 26420.2 | 0.176265 | 2.61288 | 8.82731 | 1.41776 | 0.0087428 | 8.00426e-05 | 6.39872e-05 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1919.56 | 0.0758843 | 3983.6ms | 53331 | 640 | 258725 | 26495.8 | 0.152994 | 2.63091 | 8.91723 | 1.45145 | 0.00823583 | 5.68384e-05 | 3.45425e-05 | 2(Tie) | true |
| Glaze | 1870.76 | 0.0653359 | 4045.69ms | 53331 | 2560 | 807729 | 27187 | 0.0824967 | 2.67287 | 9.43855 | 1.7803 | 0.0179468 | 5.05393e-05 | 3.34512e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1655.92 | 0.0620511 | 4324.67ms | 53331 | 640 | 232466 | 30714.3 | 0.192049 | 3.04584 | 9.14383 | 1.61413 | 0.00890224 | 7.29231e-05 | 4.46211e-05 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13434.7 | 0.151227 | 1153.75ms | 58581 | 40 | 1581.89 | 4158.43 | 0.0623621 | 0.373666 | 1.10321 | 0.16729 | 5.03576e-05 | 8.10843e-06 | 2.1338e-06 | 1(Win) | true |
| simdjson (reflection) | 11403.2 | 0.0908498 | 1241.17ms | 58581 | 160 | 3169.78 | 4899.26 | 0.0278026 | 0.447208 | 1.48222 | 0.20761 | 2.6139e-05 | 5.12111e-06 | 1.38697e-06 | 2(Loss) | true |
| Glaze | 6903.72 | 0.0861661 | 1555.26ms | 58581 | 2560 | 124469 | 8092.33 | 0.0368057 | 0.728309 | 2.43654 | 0.371213 | 4.91574e-05 | 2.65058e-05 | 1.45165e-05 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13898.8 | 0.0980223 | 1148.43ms | 58581 | 40 | 620.969 | 4019.57 | 0.0101597 | 0.367721 | 1.09332 | 0.165327 | 3.49943e-05 | 6.82815e-06 | 2.1338e-06 | 1(Win) | true |
| simdjson (reflection) | 11586.8 | 0.0684975 | 1227.81ms | 58581 | 4890 | 53339 | 4821.62 | 0.0159931 | 0.436542 | 1.47317 | 0.205545 | 3.42176e-05 | 9.4498e-06 | 3.81553e-06 | 2(Loss) | true |
| Glaze | 8624.28 | 0.130381 | 1398.01ms | 58581 | 1280 | 91307.7 | 6477.9 | 0.117257 | 0.589881 | 2.36218 | 0.354176 | 3.26871e-05 | 1.18159e-05 | 6.22802e-06 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2323.96 | 0.0234497 | 3432.51ms | 65103 | 4890 | 191923 | 26716 | 0.121468 | 2.16105 | 7.62613 | 1.46327 | 0.000831399 | 4.08916e-05 | 2.43817e-05 | 1(Win) | true |
| simdjson (reflection) | 2147.2 | 0.0242539 | 3629.32ms | 65103 | 4890 | 240508 | 28915.3 | 0.102029 | 2.35504 | 9.10691 | 1.552 | 0.000819234 | 6.53738e-05 | 3.71097e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1938.17 | 0.0188868 | 3958.63ms | 65103 | 4890 | 178997 | 32033.8 | 0.0329173 | 2.59666 | 9.6009 | 1.62041 | 0.00109235 | 3.52187e-05 | 2.1206e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1813.81 | 0.0259295 | 4156ms | 65103 | 2560 | 201673 | 34230.2 | 0.155119 | 2.78733 | 9.30862 | 1.67733 | 0.000965693 | 7.04713e-05 | 4.72568e-05 | 4(Loss) | true |
| Glaze | 1797 | 0.0591142 | 4194ms | 65103 | 4890 | 2.03986e+06 | 34550.5 | 0.0208091 | 2.79999 | 10.8301 | 2.12844 | 0.00487611 | 5.83879e-05 | 3.47287e-05 | 5(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2835.87 | 0.0533751 | 3494.57ms | 65103 | 4890 | 667755 | 21893.5 | 0.098933 | 1.7772 | 5.81102 | 1.05452 | 0.00537017 | 4.24936e-05 | 2.78935e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2459.36 | 0.0302818 | 3726.04ms | 65103 | 2560 | 149611 | 25245.2 | 0.0800296 | 2.04369 | 7.7853 | 1.21279 | 0.000823869 | 2.27044e-05 | 1.26122e-05 | 2(Loss) | true |
| simdjson (reflection) | 2292.7 | 0.0319418 | 4036.85ms | 65103 | 4890 | 365877 | 27080.3 | 0.12078 | 2.20929 | 7.58298 | 1.20348 | 0.00684522 | 3.15404e-05 | 1.58e-05 | 3(Loss) | true |
| Glaze | 2033.52 | 0.137396 | 4381.07ms | 65103 | 1280 | 2.25249e+06 | 30531.8 | 0.120913 | 2.48233 | 8.99651 | 1.71669 | 0.0114189 | 1.54443e-05 | 6.76812e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1992.24 | 0.060573 | 4405.59ms | 65103 | 640 | 228064 | 31164.5 | 0.158873 | 2.54881 | 7.77189 | 1.33699 | 0.00724755 | 2.64245e-05 | 1.32722e-05 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16372 | 0.0828401 | 1208.48ms | 78778 | 40 | 578.028 | 4588.85 | 0.144707 | 0.305999 | 0.847965 | 0.124261 | 3.58603e-05 | 6.98164e-06 | 2.22143e-06 | 1(Win) | true |
| Glaze | 5075.2 | 0.07863 | 2226.26ms | 78778 | 4890 | 662505 | 14803.1 | 0.0755822 | 0.987981 | 2.87169 | 0.448882 | 0.000234038 | 2.10293e-05 | 1.09105e-05 | 2(Loss) | true |
| simdjson (reflection) | 629.117 | 0.316702 | 6512.32ms | 78778 | 320 | 4.57721e+07 | 119419 | 0.0175673 | 7.97374 | 29.3323 | 6.5976 | 0.033959 | 0.000363998 | 0.00011484 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16588.8 | 0.0850547 | 1200.11ms | 78778 | 2560 | 37985.5 | 4528.88 | 0.106842 | 0.301338 | 0.839994 | 0.122839 | 2.54374e-05 | 1.32393e-05 | 7.50229e-06 | 1(Win) | true |
| Glaze | 5875.36 | 0.134399 | 2031.24ms | 78778 | 2560 | 756094 | 12787 | 0.299866 | 0.862271 | 2.80596 | 0.434093 | 6.91669e-05 | 1.74888e-05 | 9.36671e-06 | 2(Loss) | true |
| simdjson (reflection) | 621.863 | 0.154368 | 6562.08ms | 78778 | 1280 | 4.4519e+07 | 120812 | 0.122126 | 8.00881 | 29.3312 | 6.59734 | 0.0342448 | 0.00160934 | 0.000286882 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2730.75 | 0.0338051 | 1145.47ms | 11812 | 4890 | 9509.43 | 4125.16 | 0.0175579 | 1.86632 | 9.51482 | 1.61217 | 0.00146943 | 4.74891e-05 | 2.40475e-05 | 1(Win) | true |
| Glaze | 1906.86 | 0.0569323 | 1319.85ms | 11812 | 1280 | 14478.9 | 5907.51 | 0.0662383 | 2.64945 | 13.1073 | 2.62441 | 0.00142208 | 2.66546e-05 | 5.29123e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1727.38 | 0.093403 | 1392.53ms | 11812 | 160 | 5936.29 | 6521.34 | 0.00939313 | 2.93289 | 14.0935 | 2.25119 | 0.00735058 | 2.27523e-05 | 1.58737e-06 | 3(Loss) | true |
| simdjson (reflection) | 1574.56 | 0.0615567 | 1454.03ms | 11812 | 320 | 6206.25 | 7154.25 | 0.0354995 | 3.22889 | 12.8527 | 2.04974 | 0.00420018 | 3.96842e-05 | 2.06358e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1201.34 | 0.0475294 | 1675.12ms | 11812 | 640 | 12712.2 | 9376.89 | 0.00504924 | 4.22497 | 17.2155 | 3.078 | 0.00663176 | 2.07681e-05 | 6.34948e-06 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3201.62 | 0.0417888 | 1133.46ms | 11812 | 2560 | 5534.36 | 3518.47 | 0.0027534 | 1.59237 | 8.61251 | 1.40019 | 0.000676682 | 1.4154e-05 | 1.71965e-06 | 1(Win) | true |
| Glaze | 2186.07 | 0.0842606 | 1296.67ms | 11812 | 320 | 6032.81 | 5153 | 0.0470984 | 2.32881 | 12.0633 | 2.38393 | 0.000781779 | 1.69319e-05 | 5.29123e-07 | 2(Loss) | true |
| Jsonifier (two-stage) | 1902.52 | 0.164712 | 1380.11ms | 11812 | 30 | 2853.38 | 5921 | 0.095613 | 2.67644 | 13.1897 | 2.03886 | 0.0067756 | 7.90157e-05 | 4.51518e-05 | 3(Loss) | true |
| simdjson (reflection) | 1658.25 | 0.0310483 | 1468.44ms | 11812 | 2560 | 11388.5 | 6793.21 | 0.0442273 | 3.06533 | 12.2699 | 1.90984 | 0.00458895 | 2.18263e-05 | 3.17474e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1273 | 0.0455089 | 1677.35ms | 11812 | 640 | 10379.2 | 8849 | 0.0431555 | 3.98862 | 16.4583 | 2.90569 | 0.00636654 | 2.22232e-05 | 2.24877e-06 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13105 | 0.0694529 | 817.268ms | 11812 | 2560 | 912.413 | 859.579 | 0.254291 | 0.404175 | 1.86683 | 0.220454 | 8.50896e-05 | 1.70311e-05 | 7.04395e-06 | 1(Win) | true |
| simdjson (reflection) | 9727.55 | 0.051538 | 848.903ms | 11812 | 4890 | 1741.82 | 1158.03 | 0.242003 | 0.536425 | 2.32418 | 0.342029 | 0.000107893 | 3.98541e-05 | 1.1236e-05 | 2(Loss) | true |
| Glaze | 4667.01 | 0.0751766 | 980.993ms | 11812 | 2560 | 8428.96 | 2413.71 | 0.141132 | 1.10134 | 4.6225 | 0.716052 | 0.000157216 | 7.0208e-05 | 2.58609e-05 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13686.3 | 0.080104 | 811.481ms | 11812 | 2560 | 1112.81 | 823.069 | 0.0513301 | 0.386591 | 1.82501 | 0.210718 | 8.49904e-05 | 9.65649e-06 | 2.05035e-06 | 1(Win) | true |
| simdjson (reflection) | 10383.3 | 0.146725 | 842.058ms | 11812 | 160 | 405.416 | 1084.89 | 0.266286 | 0.505865 | 2.28149 | 0.332205 | 0.000122757 | 2.22232e-05 | 5.29123e-07 | 2(Loss) | true |
| Glaze | 4930.43 | 0.0940179 | 961.414ms | 11812 | 4890 | 22563.6 | 2284.75 | 0.0990334 | 1.03436 | 4.35083 | 0.655943 | 0.000149029 | 2.35801e-05 | 6.14605e-06 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4038.8 | 0.0661961 | 1337.43ms | 25388 | 80 | 1259.82 | 5994.82 | 0.0129295 | 1.26065 | 6.16549 | 1.07515 | 0.00251891 | 1.13242e-05 | 3.44651e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3193.69 | 0.062978 | 1495.47ms | 25388 | 640 | 14589.2 | 7581.17 | 0.0719605 | 1.57622 | 7.61803 | 1.17351 | 0.00319171 | 9.60099e-06 | 1.16935e-06 | 2(Loss) | true |
| simdjson (reflection) | 3084.49 | 0.0252866 | 1519.97ms | 25388 | 4890 | 19265.5 | 7849.57 | 0.0827904 | 1.62869 | 6.66494 | 0.978671 | 0.00199195 | 3.27272e-05 | 1.86069e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2416.87 | 0.0339207 | 1744.65ms | 25388 | 1280 | 14780.5 | 10017.9 | 0.0422114 | 2.0994 | 8.73523 | 1.46606 | 0.00306983 | 5.72367e-05 | 3.67115e-05 | 4(Loss) | true |
| Glaze | 2389.37 | 0.0280062 | 1756.94ms | 25388 | 2560 | 20617.6 | 10133.2 | 0.0536124 | 2.11345 | 9.43542 | 1.8142 | 0.00599571 | 2.09868e-05 | 8.09314e-06 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4388.21 | 0.0587986 | 1330.48ms | 25388 | 1280 | 13471.8 | 5517.48 | 0.0954271 | 1.14792 | 5.77103 | 0.982118 | 0.00239468 | 7.97005e-06 | 1.84634e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3506.02 | 0.0464044 | 1482.07ms | 25388 | 160 | 1643.11 | 6905.79 | 0.142565 | 1.45115 | 7.22318 | 1.08035 | 0.00290541 | 9.35481e-06 | 9.84717e-07 | 2(Loss) | true |
| simdjson (reflection) | 3274.77 | 0.0522287 | 1532.12ms | 25388 | 320 | 4771.61 | 7393.47 | 0.0518348 | 1.55328 | 6.41823 | 0.919096 | 0.00214385 | 1.02164e-05 | 6.15448e-07 | 3(Loss) | true |
| Glaze | 2583.03 | 0.0960067 | 1728.55ms | 25388 | 40 | 3239.38 | 9373.45 | 0.0304143 | 1.9668 | 8.94356 | 1.70128 | 0.00549275 | 4.92359e-06 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 2539.45 | 0.0828495 | 1748.06ms | 25388 | 640 | 39933.6 | 9534.32 | 0.0476303 | 1.99023 | 8.36777 | 1.38274 | 0.00301927 | 3.49575e-05 | 2.03713e-05 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 20242.8 | 0.0526928 | 878.751ms | 31235 | 2560 | 1539.17 | 1471.54 | 0.136628 | 0.257026 | 0.756619 | 0.0838483 | 3.21029e-05 | 1.4657e-05 | 6.51563e-06 | 1(Win) | true |
| Glaze | 6614.52 | 0.051675 | 1187.96ms | 31235 | 4890 | 26482.4 | 4503.43 | 0.104718 | 0.762623 | 3.7522 | 0.631279 | 0.000701497 | 1.87444e-05 | 6.86792e-06 | 2(Loss) | true |
| simdjson (reflection) | 532.999 | 0.114336 | 6350.07ms | 31235 | 4890 | 1.99666e+07 | 55887.5 | 0.290714 | 9.37382 | 38.2523 | 7.0462 | 0.0156321 | 0.000137823 | 9.09197e-05 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 21061.6 | 0.0566264 | 874.152ms | 31235 | 2560 | 1642.02 | 1414.33 | 0.115 | 0.246468 | 0.739011 | 0.0796863 | 3.21279e-05 | 1.05426e-05 | 4.32708e-06 | 1(Win) | true |
| Glaze | 7564.84 | 0.133324 | 1130.66ms | 31235 | 1280 | 35278.4 | 3937.69 | 0.204873 | 0.67391 | 3.62862 | 0.603938 | 0.000704388 | 1.77835e-05 | 9.3795e-06 | 2(Loss) | true |
| simdjson (reflection) | 532.919 | 0.208644 | 6351.29ms | 31235 | 1280 | 1.74093e+07 | 55895.9 | 0.390093 | 9.35927 | 38.3143 | 7.06599 | 0.0160918 | 8.66666e-05 | 4.96989e-05 | 3(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2672.43 | 0.0187433 | 4601.38ms | 108313 | 2560 | 134363 | 38652.2 | 0.0273952 | 1.88658 | 7.86705 | 1.60519 | 0.0026207 | 1.74227e-05 | 1.13531e-05 | 1(Win) | true |
| Glaze | 2217.42 | 0.0703067 | 5409.55ms | 108313 | 320 | 343249 | 46583.5 | 0.184167 | 2.27773 | 10.0504 | 1.92537 | 0.0032188 | 2.13502e-05 | 1.31852e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1997.48 | 0.0729998 | 5951.58ms | 108313 | 30 | 42752.3 | 51712.8 | 0.000966889 | 2.53245 | 11.169 | 1.95969 | 0.00317844 | 4.70858e-05 | 3.87765e-05 | 3(Loss) | true |
| simdjson (reflection) | 1742.92 | 0.0274418 | 6657.11ms | 108313 | 2560 | 677125 | 59265.6 | 0.143 | 2.87208 | 12.7489 | 1.84583 | 0.00161715 | 1.27812e-05 | 6.43751e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1489.65 | 0.0237084 | 7689.13ms | 108313 | 4890 | 1.32162e+06 | 69342.1 | 0.182976 | 3.36653 | 14.6819 | 2.50007 | 0.00273249 | 2.82583e-05 | 1.60143e-05 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3107.31 | 0.053157 | 4270.3ms | 108313 | 160 | 49961.1 | 33242.7 | 0.00355329 | 1.62811 | 7.12553 | 1.43108 | 0.00259035 | 8.54006e-06 | 4.61625e-06 | 1(Win) | true |
| Glaze | 2458.26 | 0.0225322 | 5110.35ms | 108313 | 4890 | 438348 | 42019.7 | 0.147901 | 2.05286 | 9.35759 | 1.76218 | 0.00287639 | 1.49344e-05 | 9.50438e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2242.16 | 0.0729151 | 5578.19ms | 108313 | 40 | 45136 | 46069.6 | 0.0441528 | 2.25688 | 10.4265 | 1.78558 | 0.00280645 | 1.80034e-05 | 1.24639e-05 | 3(Loss) | true |
| simdjson (reflection) | 1790.72 | 0.0289771 | 6696.39ms | 108313 | 1280 | 357623 | 57683.7 | 0.129826 | 2.81773 | 12.4823 | 1.7828 | 0.00192891 | 2.07443e-05 | 1.37333e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1576.48 | 0.332731 | 7531.06ms | 108313 | 80 | 3.80244e+06 | 65522.8 | 0.0473275 | 3.17127 | 14.0468 | 2.35461 | 0.00275117 | 1.38488e-05 | 5.88572e-06 | 5(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18719.8 | 0.0237657 | 1292.88ms | 108313 | 4890 | 8409.52 | 5517.98 | 0.0182519 | 0.271511 | 1.16422 | 0.150028 | 5.35353e-05 | 4.12914e-06 | 1.28575e-06 | 1(Win) | true |
| simdjson (reflection) | 16200.8 | 0.0610538 | 1378.93ms | 108313 | 160 | 2424.58 | 6375.95 | 0.0272434 | 0.314161 | 1.45084 | 0.155845 | 7.80146e-05 | 2.65434e-06 | 1.15406e-07 | 2(Loss) | true |
| Glaze | 5460.49 | 0.125563 | 2630.51ms | 108313 | 640 | 361080 | 18916.9 | 0.0450701 | 0.924952 | 3.01672 | 0.397109 | 0.000263718 | 3.50547e-06 | 1.06751e-06 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18835.9 | 0.0284296 | 1288.07ms | 108313 | 4890 | 11886.2 | 5483.97 | 0.00680956 | 0.269529 | 1.15916 | 0.148874 | 6.26526e-05 | 5.20532e-06 | 2.17313e-06 | 1(Win) | true |
| simdjson (reflection) | 15790.6 | 0.0687044 | 1389.55ms | 108313 | 2560 | 51709.7 | 6541.57 | 0.0350227 | 0.321817 | 1.44602 | 0.154755 | 6.50134e-05 | 6.68635e-06 | 2.89958e-06 | 2(Loss) | true |
| Glaze | 6501.65 | 0.0564849 | 2325.1ms | 108313 | 4890 | 393811 | 15887.5 | 0.278689 | 0.775592 | 2.97166 | 0.386768 | 0.000256541 | 1.07184e-05 | 6.82903e-06 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3635.02 | 0.042491 | 5582.2ms | 183677 | 640 | 268330 | 48189 | 0.19421 | 1.3826 | 6.18295 | 1.19964 | 0.00171019 | 1.26581e-05 | 7.97085e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3096.92 | 0.0230886 | 6413.39ms | 183677 | 640 | 109150 | 56561.9 | 0.0725558 | 1.63201 | 7.3464 | 1.21531 | 0.00169532 | 1.4436e-05 | 1.0055e-05 | 2(Loss) | true |
| simdjson (reflection) | 2781.36 | 0.0547738 | 7105.28ms | 183677 | 160 | 190397 | 62979.2 | 0.018832 | 1.8178 | 8.10494 | 1.11203 | 0.00104337 | 6.94153e-06 | 2.82425e-06 | 3(Loss) | true |
| Glaze | 2589.25 | 0.016747 | 7524.58ms | 183677 | 4890 | 627694 | 67652.2 | 0.137607 | 1.94561 | 8.75353 | 1.71473 | 0.00316801 | 2.82293e-05 | 2.01763e-05 | 4(Loss) | true |
| simdjson (ondemand) | 2390.96 | 0.0275682 | 8099.16ms | 183677 | 2560 | 1.04429e+06 | 73262.6 | 0.0791195 | 2.11309 | 9.24797 | 1.49818 | 0.00163224 | 6.69824e-05 | 5.03176e-05 | 5(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4097.26 | 0.0463407 | 5215.66ms | 183677 | 640 | 251204 | 42752.5 | 0.113687 | 1.22485 | 5.74405 | 1.09633 | 0.0015564 | 5.33375e-06 | 2.98588e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3418.42 | 0.0229382 | 6038.69ms | 183677 | 2560 | 353685 | 51242.4 | 0.144396 | 1.47523 | 6.90672 | 1.11204 | 0.00163791 | 1.49443e-05 | 8.34303e-06 | 2(Loss) | true |
| simdjson (reflection) | 2810.32 | 0.0244019 | 7166.36ms | 183677 | 2560 | 592221 | 62330.2 | 0.0573642 | 1.78014 | 7.95254 | 1.07578 | 0.00111344 | 2.46505e-05 | 1.88234e-05 | 3(Loss) | true |
| Glaze | 2763.68 | 0.0213142 | 7248.21ms | 183677 | 4890 | 892450 | 63382.2 | 0.169648 | 1.80663 | 8.34955 | 1.61983 | 0.00292601 | 8.70092e-06 | 4.55699e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2505.99 | 0.116093 | 7919.89ms | 183677 | 640 | 4.21449e+06 | 69899.8 | 0.0520876 | 1.97582 | 8.86576 | 1.41137 | 0.00162445 | 1.68775e-05 | 1.15862e-05 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 25552.1 | 0.036588 | 1539.73ms | 213963 | 640 | 5463.63 | 7985.68 | 0.0511201 | 0.198806 | 0.631824 | 0.0759244 | 2.85169e-05 | 2.68738e-06 | 1.35099e-06 | 1(Win) | true |
| Glaze | 5437.89 | 0.0778209 | 4497.25ms | 213963 | 2560 | 2.18297e+06 | 37523.9 | 0.0151235 | 0.916953 | 3.5944 | 0.575361 | 0.00054037 | 1.90837e-05 | 1.46893e-05 | 2(Loss) | true |
| simdjson (reflection) | 457.981 | 0.236734 | 5766.4ms | 213963 | 640 | 7.12006e+08 | 445545 | 0.00634787 | 10.9005 | 41.5543 | 8.42142 | 0.0403329 | 0.208752 | 0.000564598 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 25544.3 | 0.0916224 | 1538.53ms | 213963 | 320 | 17141.3 | 7988.14 | 0.0294882 | 0.197601 | 0.629319 | 0.0753635 | 3.09633e-05 | 3.2862e-06 | 1.76724e-06 | 1(Win) | true |
| Glaze | 6291.51 | 0.059929 | 4004.97ms | 213963 | 4890 | 1.84736e+06 | 32432.8 | 0.254414 | 0.800378 | 3.56743 | 0.569169 | 0.000527166 | 5.61036e-06 | 3.21138e-06 | 2(Loss) | true |
| simdjson (reflection) | 454.978 | 0.236531 | 5792.49ms | 213963 | 640 | 7.20199e+08 | 448486 | 0.287647 | 10.998 | 41.5579 | 8.42301 | 0.0411715 | 0.212105 | 0.00084513 | 3(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 780.981 | 0.0670405 | 6977.75ms | 1834197 | 160 | 3.6075e+08 | 2.23978e+06 | 0.0499578 | 6.42456 | 26.4197 | 5.50002 | 0.0324344 | 0.0826082 | 0.00218574 | 1(Win) | true |
| simdjson (reflection) | 673.083 | 0.0999543 | 8128.92ms | 1834197 | 80 | 5.39819e+08 | 2.59883e+06 | 0.152987 | 7.42508 | 32.2493 | 5.95005 | 0.0312796 | 0.135894 | 0.00462838 | 2(Loss) | true |
| Jsonifier (two-stage) | 669.612 | 0.0703115 | 8165.59ms | 1834197 | 160 | 5.39782e+08 | 2.6123e+06 | 0.0352018 | 7.49736 | 30.7078 | 5.98818 | 0.0407221 | 0.146121 | 0.00471898 | 3(Loss) | true |
| Glaze | 644.759 | 0.127817 | 8450.11ms | 1834197 | 30 | 3.6074e+08 | 2.71299e+06 | 0.175049 | 7.79969 | 32.3749 | 6.32347 | 0.0345359 | 0.08168 | 0.000950298 | 4(Loss) | true |
| simdjson (ondemand) | 548.721 | 0.0925279 | 9974.96ms | 1834197 | 80 | 6.96025e+08 | 3.18783e+06 | 0.188837 | 9.15253 | 37.5365 | 7.14861 | 0.0375926 | 0.147367 | 0.00521121 | 5(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 860.71 | 0.0974617 | 6991.87ms | 1834197 | 80 | 3.1386e+08 | 2.03231e+06 | 0.0554407 | 5.83649 | 23.4168 | 4.7994 | 0.031687 | 0.0556965 | 0.00515863 | 1(Win) | true |
| simdjson (reflection) | 752.864 | 0.0634062 | 7905.38ms | 1834197 | 160 | 3.4725e+08 | 2.32343e+06 | 0.635053 | 6.62898 | 29.2205 | 5.23314 | 0.0260315 | 0.11162 | 0.000410302 | 2(Loss) | true |
| Jsonifier (two-stage) | 727.908 | 0.0635429 | 8232.21ms | 1834197 | 40 | 9.3268e+07 | 2.40309e+06 | 0.0590513 | 6.93286 | 27.7064 | 5.28855 | 0.0397495 | 0.119395 | 0.0145994 | 3(Loss) | true |
| Glaze | 703.629 | 0.159697 | 8467.93ms | 1834197 | 40 | 6.3046e+08 | 2.48601e+06 | 0.171591 | 7.13633 | 29.3645 | 5.62321 | 0.0329472 | 0.0578154 | 0.00197942 | 4(Loss) | true |
| simdjson (ondemand) | 599.07 | 0.0958806 | 9772.31ms | 1834197 | 80 | 6.27029e+08 | 2.9199e+06 | 0.167296 | 8.35129 | 34.5162 | 6.44817 | 0.0317913 | 0.119054 | 0.00671111 | 5(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1801.94 | 0.0808435 | 6471.39ms | 1922245 | 160 | 1.0823e+08 | 1.01735e+06 | 0.00489716 | 2.80018 | 11.2029 | 1.57993 | 0.00546774 | 0.0583238 | 0.000317539 | 1(Win) | true |
| simdjson (reflection) | 1346.45 | 0.0896168 | 8627.96ms | 1922245 | 80 | 1.19099e+08 | 1.36151e+06 | 0.02652 | 3.74448 | 13.5128 | 1.13444 | 0.00917283 | 0.0502693 | 0.000153785 | 2(Loss) | true |
| Glaze | 975.335 | 0.190282 | 5574.25ms | 1833577 | 160 | 1.86211e+09 | 1.79286e+06 | 0.0441628 | 5.13724 | 16.0487 | 1.05284 | 0.000991085 | 0.0498774 | 0.000153058 | 3(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1804.34 | 0.0280231 | 6467.58ms | 1922245 | 320 | 2.59397e+07 | 1.01599e+06 | 0.154315 | 2.79716 | 11.2027 | 1.5799 | 0.00546233 | 0.058327 | 6.44494e-05 | 1(Win) | true |
| simdjson (reflection) | 1342.69 | 0.146026 | 8674.51ms | 1922245 | 40 | 1.58997e+08 | 1.36532e+06 | 0.0324493 | 3.72974 | 13.5126 | 1.1344 | 0.00875426 | 0.0504002 | 5.47277e-05 | 2(Loss) | true |
| Glaze | 975.659 | 0.512538 | 5570.57ms | 1833577 | 30 | 2.53149e+09 | 1.79226e+06 | 0.488369 | 5.13732 | 16.048 | 1.05269 | 0.000994141 | 0.0498236 | 7.62808e-05 | 3(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2467.5 | 0.0736818 | 8881.88ms | 7351818 | 80 | 3.50661e+08 | 2.84144e+06 | 0.215955 | 2.0386 | 8.52954 | 1.53647 | 0.0108371 | 0.0615233 | 0.000495355 | 1(Win) | true |
| simdjson (reflection) | 2393.33 | 0.0991442 | 9100.34ms | 7351818 | 80 | 6.74851e+08 | 2.92949e+06 | 0.075374 | 2.07438 | 9.06235 | 1.5223 | 0.00774141 | 0.0585192 | 0.000589662 | 2(Loss) | true |
| Jsonifier | 2272.45 | 0.115463 | 9563.08ms | 7351818 | 30 | 3.80722e+08 | 3.08533e+06 | 0.0479622 | 2.19753 | 8.58277 | 1.88099 | 0.00797257 | 0.0340047 | 0.000829681 | 3(Loss) | true |
| Glaze | 2038.2 | 0.145261 | 5215.49ms | 7351818 | 30 | 7.49064e+08 | 3.43993e+06 | 1.42647 | 2.46758 | 11.2408 | 2.23951 | 0.00902221 | 0.0332044 | 0.000606771 | 4(Loss) | true |
| simdjson (ondemand) | 2005.66 | 0.119321 | 5246.57ms | 7351818 | 80 | 1.39187e+09 | 3.49573e+06 | 0.369902 | 2.50029 | 10.3806 | 1.82108 | 0.00896347 | 0.0612832 | 0.00126998 | 5(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2660.05 | 0.0644694 | 8903.45ms | 7351818 | 160 | 4.61996e+08 | 2.63576e+06 | 0.259699 | 1.88381 | 7.78122 | 1.36176 | 0.0106297 | 0.0547913 | 0.000553786 | 1(Win) | true |
| simdjson (reflection) | 2647.23 | 0.124386 | 8839.27ms | 7351818 | 160 | 1.73646e+09 | 2.64851e+06 | 0.127874 | 1.8859 | 8.30599 | 1.34337 | 0.00655853 | 0.0520192 | 0.00146311 | 2(Loss) | true |
| Jsonifier | 2454.44 | 0.1158 | 9586.7ms | 7351818 | 30 | 3.28263e+08 | 2.85655e+06 | 0.264112 | 2.05371 | 7.83402 | 1.70633 | 0.0077805 | 0.0273714 | 0.00359436 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2167.68 | 0.148328 | 5218.01ms | 7351818 | 30 | 6.90509e+08 | 3.23445e+06 | 0.0378963 | 2.29763 | 9.62643 | 1.64618 | 0.00782683 | 0.0537422 | 0.000571423 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 2163.31 | 0.16113 | 5233.33ms | 7351818 | 40 | 1.09085e+09 | 3.24098e+06 | 0.149732 | 2.32165 | 10.4899 | 2.06504 | 0.00866054 | 0.0271855 | 0.00116121 | 4(Tie) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8505.91 | 0.0468014 | 7150.7ms | 10018896 | 80 | 2.21109e+07 | 1.12331e+06 | 0.0464592 | 0.593359 | 2.24913 | 0.303548 | 0.00105667 | 0.0250185 | 0.000225508 | 1(Win) | true |
| Glaze | 3611.38 | 0.208734 | 8121.31ms | 9930228 | 160 | 4.7938e+09 | 2.62233e+06 | 0.144061 | 1.38888 | 4.41557 | 0.474372 | 0.000782862 | 0.0416813 | 0.00386431 | 2(Loss) | true |
| simdjson (reflection) | 288.133 | 0.125333 | 9959.93ms | 10018896 | 30 | 5.1821e+10 | 3.3161e+07 | 0.388034 | 12.5672 | 35.9037 | 5.25876 | 0.0181149 | 0.267047 | 0.118318 | 3(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8455.8 | 0.175225 | 7164.73ms | 10018896 | 30 | 1.17609e+08 | 1.12997e+06 | 0.0598981 | 0.592764 | 2.2491 | 0.303541 | 0.00107163 | 0.0249375 | 0.000210875 | 1(Win) | true |
| Glaze | 4018.05 | 0.284697 | 7349.04ms | 9930228 | 30 | 1.35075e+09 | 2.35692e+06 | 0.0650357 | 1.24961 | 4.4153 | 0.474313 | 0.000795672 | 0.0224303 | 0.000313313 | 2(Loss) | true |
| simdjson (reflection) | 327.148 | 2.15576 | 8724.07ms | 10018896 | 30 | 1.18926e+13 | 2.92063e+07 | 1.05553 | 12.1648 | 35.9044 | 5.26016 | 0.0176208 | 0.290985 | 0.139218 | 3(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 785.486 | 0.0757518 | 6912.61ms | 1834197 | 160 | 4.55325e+08 | 2.22694e+06 | 0.0222988 | 6.37502 | 25.4617 | 5.34641 | 0.0312726 | 0.0841198 | 0.000894571 | 1(Win) | true |
| Jsonifier (two-stage) | 666.422 | 0.0523844 | 8196.42ms | 1834197 | 160 | 3.02494e+08 | 2.6248e+06 | 0.113891 | 7.55559 | 30.4959 | 5.9056 | 0.0438629 | 0.148105 | 0.000493987 | 2(Loss) | true |
| simdjson (reflection) | 659.768 | 0.0933147 | 8216.1ms | 1834197 | 80 | 4.89666e+08 | 2.65128e+06 | 0.183753 | 7.53305 | 32.2946 | 5.99846 | 0.0317569 | 0.136309 | 0.000806061 | 3(Loss) | true |
| Glaze | 651.28 | 0.0851813 | 8370.02ms | 1834197 | 40 | 2.09366e+08 | 2.68583e+06 | 0.077487 | 7.7552 | 32.3325 | 6.31414 | 0.0347996 | 0.0827488 | 0.000367245 | 4(Loss) | true |
| simdjson (ondemand) | 563.952 | 0.108705 | 9664.7ms | 1834197 | 160 | 1.81898e+09 | 3.10173e+06 | 0.174508 | 8.95004 | 36.9483 | 7.13341 | 0.0370716 | 0.148067 | 0.00223392 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 881.864 | 0.0606094 | 6904ms | 1834197 | 160 | 2.31253e+08 | 1.98356e+06 | 0.137037 | 5.70365 | 22.4879 | 4.65679 | 0.0303491 | 0.0570976 | 0.000139104 | 1(Win) | true |
| simdjson (reflection) | 742.047 | 0.0645389 | 8060.08ms | 1834197 | 160 | 3.70333e+08 | 2.3573e+06 | 0.0257039 | 6.74566 | 29.2819 | 5.29401 | 0.0265519 | 0.111907 | 0.000343137 | 2(Loss) | true |
| Jsonifier (two-stage) | 729.31 | 0.123365 | 8164.84ms | 1834197 | 40 | 3.50194e+08 | 2.39847e+06 | 0.149139 | 6.87793 | 27.5217 | 5.21586 | 0.0428815 | 0.120985 | 0.000239165 | 3(Loss) | true |
| Glaze | 710.36 | 0.129268 | 8419.01ms | 1834197 | 40 | 4.05301e+08 | 2.46245e+06 | 0.156913 | 7.05721 | 29.3539 | 5.62366 | 0.0334194 | 0.0586135 | 0.000482077 | 4(Loss) | true |
| simdjson (ondemand) | 621.513 | 0.0612604 | 9470.24ms | 1834197 | 160 | 4.75632e+08 | 2.81447e+06 | 0.288301 | 8.05764 | 33.9553 | 6.44118 | 0.0318974 | 0.119235 | 0.00105645 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1795.95 | 0.0362792 | 6489.83ms | 1922245 | 320 | 4.3883e+07 | 1.02074e+06 | 0.0382636 | 2.80264 | 11.1515 | 1.56313 | 0.00548811 | 0.0601442 | 7.47693e-05 | 1(Win) | true |
| simdjson (reflection) | 1332.29 | 0.104857 | 8737.5ms | 1922245 | 30 | 6.245e+07 | 1.37597e+06 | 0.0145452 | 3.78377 | 13.6344 | 1.13441 | 0.00953439 | 0.0523282 | 0.000187732 | 2(Loss) | true |
| Glaze | 962.955 | 0.395376 | 5696.63ms | 1833577 | 80 | 4.12379e+09 | 1.81591e+06 | 0.385726 | 5.21049 | 16.0436 | 1.0529 | 0.00100061 | 0.0769275 | 0.000150907 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1800.77 | 0.0462909 | 6490.01ms | 1922245 | 80 | 1.77657e+07 | 1.01801e+06 | 0.0313972 | 2.80252 | 11.1514 | 1.56309 | 0.00538305 | 0.0599537 | 0.000266368 | 1(Win) | true |
| simdjson (reflection) | 1328.11 | 0.043609 | 8762.41ms | 1922245 | 320 | 1.15944e+08 | 1.3803e+06 | 0.110525 | 3.79482 | 13.6342 | 1.13437 | 0.0101683 | 0.0522085 | 9.83063e-05 | 2(Loss) | true |
| Glaze | 1004.23 | 0.258723 | 5419.5ms | 1833577 | 160 | 3.2473e+09 | 1.74127e+06 | 0.423149 | 5.02559 | 16.0427 | 1.0527 | 0.000987482 | 0.0495945 | 0.000110225 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2437.24 | 0.0657902 | 8975.96ms | 7351818 | 160 | 5.73108e+08 | 2.87671e+06 | 0.0618952 | 2.05627 | 8.47601 | 1.51541 | 0.0116039 | 0.0618149 | 0.00114194 | 1(Win) | true |
| simdjson (reflection) | 2371.83 | 0.102084 | 9206.41ms | 7351818 | 80 | 7.28506e+08 | 2.95605e+06 | 0.137301 | 2.10052 | 9.07327 | 1.53435 | 0.00784025 | 0.0587459 | 0.000914372 | 2(Loss) | true |
| Jsonifier | 2317.62 | 0.140371 | 9404.17ms | 7351818 | 40 | 7.21312e+08 | 3.02519e+06 | 0.0634851 | 2.1627 | 8.43565 | 1.83897 | 0.00813768 | 0.0344276 | 0.000294179 | 3(Loss) | true |
| simdjson (ondemand) | 2044.06 | 0.17044 | 5167.76ms | 7351818 | 40 | 1.36711e+09 | 3.43005e+06 | 0.364356 | 2.44581 | 10.2346 | 1.81768 | 0.00904631 | 0.061305 | 0.00070824 | 4(Loss) | true |
| Glaze | 2019.81 | 0.126852 | 5266.78ms | 7351818 | 30 | 5.8168e+08 | 3.47124e+06 | 0.49915 | 2.49552 | 11.2337 | 2.23732 | 0.00905722 | 0.0336965 | 0.000498262 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2657.61 | 0.0728048 | 8958.82ms | 7351818 | 160 | 5.90266e+08 | 2.63818e+06 | 0.033287 | 1.88837 | 7.73439 | 1.34344 | 0.0113116 | 0.0549638 | 0.00059304 | 1(Win) | true |
| simdjson (reflection) | 2629.64 | 0.071988 | 9034.85ms | 7351818 | 160 | 5.89436e+08 | 2.66623e+06 | 0.0289082 | 1.90328 | 8.32149 | 1.35863 | 0.00663313 | 0.0521006 | 0.00049412 | 2(Loss) | true |
| Jsonifier | 2501.74 | 0.0978505 | 9445.42ms | 7351818 | 160 | 1.20324e+09 | 2.80254e+06 | 0.00947287 | 1.99902 | 7.69388 | 1.66697 | 0.00790864 | 0.0276245 | 0.00108723 | 3(Loss) | true |
| simdjson (ondemand) | 2230.58 | 0.145167 | 5048.64ms | 7351818 | 40 | 8.32817e+08 | 3.14324e+06 | 0.202711 | 2.24615 | 9.4868 | 1.64462 | 0.00790706 | 0.0536568 | 0.000937965 | 4(Loss) | true |
| Glaze | 2152.14 | 0.174097 | 5275.29ms | 7351818 | 30 | 9.65054e+08 | 3.25781e+06 | 0.0572932 | 2.33517 | 10.4905 | 2.065 | 0.00876391 | 0.027623 | 0.000341349 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8451.58 | 0.069097 | 7204.05ms | 10018896 | 30 | 1.83064e+07 | 1.13053e+06 | 0.0103481 | 0.597276 | 2.2454 | 0.299759 | 0.001074 | 0.025145 | 0.000125323 | 1(Win) | true |
| Glaze | 3082.22 | 0.304623 | 9634.21ms | 9930228 | 80 | 7.00817e+09 | 3.07252e+06 | 0.215863 | 1.61749 | 4.41438 | 0.474337 | 0.000746543 | 0.0755866 | 0.00984875 | 2(Loss) | true |
| simdjson (reflection) | 434.985 | 0.561433 | 6620.52ms | 10018896 | 30 | 4.56255e+11 | 2.19657e+07 | 0.541989 | 11.5129 | 35.8507 | 5.249 | 0.0159027 | 0.314136 | 0.157586 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8370.16 | 0.180888 | 7260.42ms | 10018896 | 320 | 1.3644e+09 | 1.14153e+06 | 0.122606 | 0.598125 | 2.24537 | 0.299752 | 0.00104608 | 0.0251237 | 0.000227105 | 1(Win) | true |
| Glaze | 4088.08 | 0.138942 | 7295.48ms | 9930228 | 80 | 8.28775e+08 | 2.31654e+06 | 0.0610877 | 1.2331 | 4.414 | 0.474254 | 0.000779659 | 0.0224336 | 0.000358374 | 2(Loss) | true |
| simdjson (reflection) | 368.842 | 1.68665 | 7760.23ms | 10018896 | 30 | 5.727e+12 | 2.59047e+07 | 0.219301 | 11.7567 | 35.8496 | 5.2464 | 0.0164183 | 0.29017 | 0.145594 | 3(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1616.67 | 0.033699 | 7196.03ms | 461466 | 1280 | 1.07715e+07 | 272218 | 0.0576244 | 3.11892 | 14.7646 | 2.81608 | 0.00847592 | 0.041585 | 0.000276102 | 1(Win) | true |
| simdjson (reflection) | 1195.78 | 0.118309 | 9650.61ms | 461466 | 320 | 6.06683e+07 | 368033 | 0.228191 | 4.19476 | 18.4539 | 3.18557 | 0.00968305 | 0.0632624 | 0.000340044 | 2(Loss) | true |
| Jsonifier (two-stage) | 1127.82 | 0.0489927 | 5067.57ms | 461466 | 640 | 2.33909e+07 | 390213 | 0.2109 | 4.46018 | 19.6352 | 3.42785 | 0.0208317 | 0.0793996 | 0.000210951 | 3(Loss) | true |
| Glaze | 1046.37 | 0.0893502 | 5418.79ms | 461466 | 640 | 9.03821e+07 | 420587 | 0.509593 | 4.78229 | 20.1251 | 3.93415 | 0.0240455 | 0.0297161 | 0.000193991 | 4(Loss) | true |
| simdjson (ondemand) | 979.159 | 0.0755634 | 5808.29ms | 461466 | 640 | 7.38204e+07 | 449455 | 0.172223 | 5.11152 | 20.181 | 3.56395 | 0.0117286 | 0.0909743 | 0.000185394 | 5(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2503.74 | 0.0588601 | 6356.09ms | 461466 | 320 | 3.42526e+06 | 175772 | 0.167861 | 2.00965 | 10.5691 | 1.88944 | 0.00651727 | 0.005907 | 1.99974e-05 | 1(Win) | true |
| simdjson (reflection) | 1555.85 | 0.102678 | 9083.72ms | 461466 | 640 | 5.39856e+07 | 282860 | 0.136936 | 3.20399 | 14.8649 | 2.35951 | 0.00377254 | 0.0265457 | 3.90637e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1502.53 | 0.0474389 | 9379.02ms | 461466 | 640 | 1.23562e+07 | 292899 | 0.251969 | 3.34483 | 15.4354 | 2.50014 | 0.0183225 | 0.027588 | 2.58991e-05 | 3(Loss) | true |
| Glaze | 1324.77 | 0.237325 | 5207.75ms | 461466 | 160 | 9.94507e+07 | 332200 | 0.0209613 | 3.78364 | 16.3022 | 3.0768 | 0.0215214 | 0.00558561 | 6.29922e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1292.11 | 0.0937271 | 5229.71ms | 461466 | 640 | 6.52214e+07 | 340596 | 0.0736634 | 3.85523 | 16.2022 | 2.66528 | 0.00355904 | 0.0275571 | 4.32386e-05 | 5(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14481.9 | 0.0349371 | 3804.09ms | 461466 | 2560 | 288566 | 30388.9 | 0.026163 | 0.346718 | 1.52472 | 0.197044 | 4.2354e-05 | 0.0089783 | 5.49793e-06 | 1(Win) | true |
| simdjson (reflection) | 11743.3 | 0.0274482 | 4514.19ms | 461466 | 2560 | 270873 | 37475.7 | 0.145238 | 0.427806 | 2.22335 | 0.309412 | 0.00163648 | 0.00739582 | 3.47458e-05 | 2(Loss) | true |
| Glaze | 4539.87 | 0.123707 | 5398.06ms | 461466 | 320 | 4.60181e+06 | 96938.4 | 0.204656 | 1.10489 | 4.66043 | 0.714538 | 0.0091283 | 0.0484951 | 1.92051e-05 | 3(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14591.5 | 0.0741035 | 3797.16ms | 461466 | 40 | 19980.9 | 30160.5 | 0.07842 | 0.347114 | 1.52357 | 0.196782 | 4.29609e-05 | 0.0089557 | 3.44554e-05 | 1(Win) | true |
| simdjson (reflection) | 11929.4 | 0.0376541 | 4466.65ms | 461466 | 640 | 123494 | 36891.1 | 0.0859856 | 0.423159 | 2.22218 | 0.309145 | 0.0016637 | 0.00568536 | 5.43106e-06 | 2(Loss) | true |
| Glaze | 5183.8 | 0.018963 | 9313.82ms | 461466 | 2560 | 663493 | 84896.8 | 0.267748 | 0.973344 | 4.64554 | 0.711034 | 0.00904515 | 0.0120923 | 3.32272e-05 | 3(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2160.67 | 0.121228 | 8331.8ms | 728486 | 30 | 4.55822e+06 | 321539 | 0.0215676 | 2.33832 | 10.7586 | 2.0437 | 0.00577398 | 0.0393308 | 5.70132e-05 | 1(Win) | true |
| simdjson (reflection) | 1776.12 | 0.120668 | 5084.69ms | 728486 | 320 | 7.1291e+07 | 391156 | 0.24147 | 2.81252 | 12.2581 | 2.04252 | 0.00727599 | 0.0607786 | 5.06616e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1680.83 | 0.0968381 | 5391.26ms | 728486 | 160 | 2.56334e+07 | 413330 | 0.17254 | 3.00017 | 13.187 | 2.23765 | 0.0159152 | 0.0750112 | 0.000117487 | 3(Loss) | true |
| simdjson (ondemand) | 1480.64 | 0.0792098 | 6081.23ms | 728486 | 640 | 8.84057e+07 | 469214 | 0.0679102 | 3.38705 | 13.3488 | 2.28163 | 0.00855372 | 0.0787699 | 0.000291735 | 4(Loss) | true |
| Glaze | 1463.03 | 0.0499072 | 6140.16ms | 728486 | 640 | 3.59451e+07 | 474861 | 0.0499609 | 3.45129 | 15.1924 | 2.97971 | 0.0144732 | 0.032038 | 0.000261381 | 5(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3143.73 | 0.0565423 | 7511.24ms | 728486 | 320 | 4.99631e+06 | 220992 | 0.0459831 | 1.59912 | 8.09843 | 1.45629 | 0.00442871 | 0.00821336 | 1.88876e-05 | 1(Win) | true |
| simdjson (reflection) | 2304.99 | 0.0743718 | 9541.68ms | 728486 | 1280 | 6.43178e+07 | 301406 | 0.129969 | 2.15869 | 9.97912 | 1.51776 | 0.00315129 | 0.0296123 | 2.01563e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2205.22 | 0.0334008 | 9983.48ms | 728486 | 1280 | 1.4173e+07 | 315043 | 0.138802 | 2.28194 | 10.5291 | 1.65078 | 0.0141497 | 0.0363022 | 0.000103181 | 3(Loss) | true |
| simdjson (ondemand) | 1930.15 | 0.131489 | 5486.56ms | 728486 | 320 | 7.1679e+07 | 359941 | 0.0225018 | 2.57826 | 10.8264 | 1.7116 | 0.00324701 | 0.0321284 | 2.02475e-05 | 4(Loss) | true |
| Glaze | 1799.28 | 0.0930904 | 5868.93ms | 728486 | 160 | 2.06717e+07 | 386121 | 0.0971435 | 2.80198 | 12.7665 | 2.43583 | 0.0128386 | 0.0106572 | 2.43227e-05 | 5(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 17520.2 | 0.103408 | 5370.29ms | 837491 | 30 | 66667.5 | 45587.1 | 0.0256586 | 0.28857 | 0.891403 | 0.108573 | 6.02594e-05 | 0.0161064 | 0.000384402 | 1(Win) | true |
| Glaze | 4846.23 | 0.0421607 | 8892.63ms | 837491 | 2560 | 1.23597e+07 | 164807 | 0.055546 | 1.03386 | 4.43648 | 0.7302 | 0.00583992 | 0.0587631 | 5.69549e-05 | 2(Loss) | true |
| simdjson (reflection) | 526.71 | 0.633946 | 9612.17ms | 837491 | 80 | 7.39284e+09 | 1.51638e+06 | 0.00191323 | 9.52937 | 37.1826 | 7.10467 | 0.0243012 | 0.351868 | 0.0046598 | 3(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 17487.3 | 0.0578693 | 5356.55ms | 837491 | 2560 | 1.78835e+06 | 45672.9 | 0.0296985 | 0.288395 | 0.890769 | 0.108429 | 3.18133e-05 | 0.0161285 | 5.62506e-06 | 1(Win) | true |
| Glaze | 5722.36 | 0.0726242 | 7564.93ms | 837491 | 1280 | 1.31517e+07 | 139574 | 0.0223974 | 0.869669 | 4.42726 | 0.728068 | 0.00574465 | 0.0194694 | 2.66887e-05 | 2(Loss) | true |
| simdjson (reflection) | 527.418 | 0.326617 | 9636.86ms | 837491 | 320 | 7.82848e+09 | 1.51435e+06 | 1.0067 | 9.48616 | 37.1827 | 7.1047 | 0.0242044 | 0.352458 | 0.00566449 | 3(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8403.79 | 0.137627 | 6052.62ms | 466906 | 1280 | 6.80657e+06 | 52985.2 | 0.258923 | 0.599827 | 3.05582 | 0.404422 | 0.000995652 | 9.32669e-06 | 7.04271e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 8373.84 | 0.0299789 | 6057.06ms | 466906 | 4890 | 1.24266e+06 | 53174.7 | 0.060396 | 0.599742 | 3.05432 | 0.404071 | 0.000990529 | 1.10999e-05 | 9.0002e-06 | 2(Loss) | true |
| simdjson (ondemand) | 7001.48 | 0.0298847 | 7104.4ms | 466906 | 2560 | 924733 | 63597.4 | 0.0524498 | 0.718175 | 3.5922 | 0.370592 | 0.000883627 | 5.03648e-06 | 3.29379e-06 | 3(Loss) | true |
| simdjson (reflection) | 6894.73 | 0.171599 | 7248.16ms | 466906 | 40 | 491262 | 64582.2 | 0.135071 | 0.732651 | 3.56255 | 0.369444 | 0.00097525 | 7.81742e-06 | 7.01426e-06 | 4(Loss) | true |
| Glaze | 3199.41 | 0.0864176 | 7490.07ms | 466906 | 640 | 9.2577e+06 | 139174 | 0.115285 | 1.57187 | 6.4433 | 1.02723 | 0.00155639 | 3.85517e-06 | 1.98782e-06 | 5(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8588.59 | 0.0369114 | 6106.95ms | 466906 | 2560 | 937509 | 51845.1 | 0.0846421 | 0.588217 | 3.02326 | 0.397061 | 0.000979457 | 1.34094e-05 | 1.11187e-05 | 1(Win) | true |
| Jsonifier | 8510.47 | 0.050274 | 6156.63ms | 466906 | 1280 | 885625 | 52321 | 0.0309633 | 0.588928 | 3.02461 | 0.397367 | 0.000997205 | 3.45191e-06 | 2.23211e-06 | 2(Loss) | true |
| simdjson (ondemand) | 7132.4 | 0.025833 | 7136.55ms | 466906 | 2560 | 665853 | 62430.1 | 0.0165552 | 0.706688 | 3.55937 | 0.363876 | 0.00086449 | 6.37926e-06 | 4.97541e-06 | 3(Loss) | true |
| simdjson (reflection) | 6887.52 | 0.0379929 | 7358.4ms | 466906 | 4890 | 2.95017e+06 | 64649.7 | 0.314032 | 0.728429 | 3.5497 | 0.366868 | 0.000986542 | 1.17105e-05 | 9.90903e-06 | 4(Loss) | true |
| Glaze | 3253.79 | 0.0765571 | 7452.66ms | 466906 | 160 | 1.75619e+06 | 136848 | 0.0584429 | 1.55208 | 6.39973 | 1.01732 | 0.00150841 | 1.26364e-05 | 1.02804e-05 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 9495.11 | 0.0382122 | 7100.79ms | 631514 | 2560 | 1.50387e+06 | 63428.3 | 0.133513 | 0.53045 | 2.68566 | 0.310142 | 0.000775209 | 3.65194e-06 | 2.29793e-06 | 1(Win) | true |
| Jsonifier | 9460.18 | 0.0402807 | 7105.28ms | 631514 | 2560 | 1.68346e+06 | 63662.5 | 0.074478 | 0.533049 | 2.68566 | 0.310142 | 0.000773741 | 1.65822e-05 | 1.44556e-05 | 2(Loss) | true |
| simdjson (ondemand) | 8340.07 | 0.0205267 | 7980.94ms | 631514 | 2560 | 562480 | 72212.7 | 0.05246 | 0.604971 | 3.02907 | 0.289994 | 0.000666756 | 2.48411e-05 | 4.65214e-06 | 3(Loss) | true |
| simdjson (reflection) | 8178.45 | 0.0233583 | 8104.24ms | 631514 | 4890 | 1.44682e+06 | 73639.8 | 0.0443929 | 0.616326 | 3.00697 | 0.28912 | 0.000731461 | 3.56753e-05 | 9.17618e-06 | 4(Loss) | true |
| Glaze | 3817.01 | 0.0485075 | 8436.22ms | 631514 | 1280 | 7.49805e+06 | 157783 | 0.00762461 | 1.3162 | 5.8565 | 0.962425 | 0.00136279 | 1.47129e-05 | 1.15929e-05 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9644.28 | 0.0363506 | 7134.68ms | 631514 | 2560 | 1.31914e+06 | 62447.2 | 0.00609677 | 0.523344 | 2.66286 | 0.305015 | 0.000772752 | 1.1695e-05 | 1.01294e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 9606.64 | 0.0292803 | 7161.77ms | 631514 | 4890 | 1.64771e+06 | 62691.9 | 0.00995888 | 0.524583 | 2.66286 | 0.305015 | 0.00077733 | 2.62945e-06 | 1.88789e-06 | 2(Loss) | true |
| simdjson (ondemand) | 8442.38 | 0.0324533 | 8043.7ms | 631514 | 320 | 171516 | 71337.6 | 0.0513054 | 0.598706 | 3.00653 | 0.285462 | 0.000696803 | 1.19158e-05 | 2.74143e-06 | 3(Loss) | true |
| simdjson (reflection) | 8231.29 | 0.0213085 | 8194.51ms | 631514 | 4890 | 1.18863e+06 | 73167 | 0.0240399 | 0.612901 | 2.9987 | 0.287522 | 0.000729617 | 1.33088e-05 | 3.69903e-06 | 4(Loss) | true |
| Glaze | 3878.62 | 0.0504192 | 8388.83ms | 631514 | 40 | 245167 | 155276 | 0.0458059 | 1.30299 | 5.8245 | 0.955179 | 0.00133936 | 1.18762e-06 | 5.14636e-07 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2018.6 | 0.121373 | 5854.09ms | 466906 | 40 | 2.86721e+06 | 220586 | 0.0268977 | 2.50263 | 7.25583 | 1.28783 | 0.0104189 | 0.0181322 | 0.000107195 | 1(Win) | true |
| Glaze | 1730.73 | 0.0569037 | 6767.74ms | 466906 | 1280 | 2.7434e+07 | 257276 | 0.0668735 | 2.90917 | 10.4171 | 1.86822 | 0.013238 | 0.0152603 | 0.00011179 | 2(Loss) | true |
| simdjson (reflection) | 1578.75 | 0.238899 | 7391.89ms | 466906 | 160 | 7.26407e+07 | 282043 | 0.395929 | 3.14647 | 10.0999 | 1.51217 | 0.0131396 | 0.0367277 | 0.000263369 | 3(Loss) | true |
| Jsonifier (two-stage) | 1553.38 | 0.0537107 | 7555.71ms | 466906 | 1280 | 3.03414e+07 | 286650 | 0.0718332 | 3.24613 | 9.53843 | 1.49314 | 0.0194922 | 0.0357818 | 0.000186273 | 4(Loss) | true |
| simdjson (ondemand) | 1174.63 | 0.113162 | 9931.46ms | 466906 | 320 | 5.88855e+07 | 379077 | 0.159645 | 4.28115 | 13.0735 | 2.74665 | 0.0122029 | 0.0506248 | 0.000156389 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2595.66 | 0.150751 | 9994.78ms | 466906 | 30 | 2.00633e+06 | 171547 | 0.00122414 | 1.94634 | 5.82132 | 0.962971 | 0.00781228 | 0.00233373 | 3.03416e-05 | 1(Win) | true |
| Glaze | 2231.98 | 0.0970646 | 5986.76ms | 466906 | 640 | 2.39982e+07 | 199498 | 0.05518 | 2.23895 | 8.9833 | 1.5422 | 0.00765644 | 0.00184172 | 2.0832e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1985.77 | 0.098324 | 6666.45ms | 466906 | 640 | 3.11102e+07 | 224234 | 0.0670271 | 2.53365 | 8.1036 | 1.16855 | 0.0123576 | 0.00914688 | 3.26317e-05 | 3(Loss) | true |
| simdjson (reflection) | 1847.03 | 0.164337 | 7092.64ms | 466906 | 320 | 5.02264e+07 | 241077 | 0.00793378 | 2.70809 | 9.04813 | 1.26591 | 0.00935323 | 0.021844 | 5.96814e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1347.58 | 0.13392 | 9382.46ms | 466906 | 320 | 6.26593e+07 | 330426 | 0.0386379 | 3.71765 | 11.7261 | 2.44239 | 0.010311 | 0.015744 | 3.26417e-05 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15883.1 | 0.0480362 | 3634.24ms | 475954 | 640 | 120608 | 28577.8 | 0.213486 | 0.316127 | 1.02214 | 0.145149 | 0.000271452 | 0.00288993 | 8.07917e-06 | 1(Win) | true |
| simdjson (reflection) | 12815.1 | 0.0340833 | 4313.15ms | 475954 | 2560 | 373085 | 35419.5 | 0.0399051 | 0.393173 | 1.27104 | 0.180557 | 0.000275665 | 0.00377974 | 6.50092e-06 | 2(Loss) | true |
| Glaze | 7377.72 | 0.131122 | 6944.08ms | 475954 | 2560 | 1.66602e+07 | 61523.8 | 0.0874225 | 0.677274 | 2.22758 | 0.324914 | 0.000265579 | 0.0170684 | 9.67711e-06 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15909.8 | 0.097625 | 3610.93ms | 475954 | 160 | 124120 | 28529.9 | 0.235615 | 0.315718 | 1.0214 | 0.145107 | 0.00026808 | 0.00285986 | 1.12275e-05 | 1(Win) | true |
| simdjson (reflection) | 12705.5 | 0.0208545 | 4352.53ms | 475954 | 4890 | 271431 | 35725.2 | 0.0411857 | 0.39638 | 1.26996 | 0.180312 | 0.000272658 | 0.00431445 | 1.17362e-05 | 2(Loss) | true |
| Glaze | 9039.18 | 0.0942448 | 5809.74ms | 475954 | 4890 | 1.09521e+07 | 50215.3 | 0.108856 | 0.556567 | 2.21522 | 0.322105 | 0.000264864 | 0.00431428 | 1.51529e-05 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2456.97 | 0.0468149 | 6468.95ms | 631514 | 640 | 8.42777e+06 | 245122 | 0.020671 | 2.06038 | 6.03708 | 1.06269 | 0.00801043 | 0.0217239 | 0.000382021 | 1(Win) | true |
| simdjson (reflection) | 2080.61 | 0.111547 | 7609.58ms | 631514 | 640 | 6.67236e+07 | 289462 | 0.308982 | 2.42705 | 7.84041 | 1.1342 | 0.00992707 | 0.0357535 | 0.000264632 | 2(Loss) | true |
| Jsonifier (two-stage) | 1977.93 | 0.10275 | 7968.65ms | 631514 | 320 | 3.13229e+07 | 304489 | 0.192232 | 2.57299 | 7.64235 | 1.14664 | 0.0150348 | 0.0375583 | 0.000305847 | 3(Loss) | true |
| Glaze | 1859.82 | 0.0418231 | 8452.9ms | 631514 | 640 | 1.17392e+07 | 323827 | 0.0947699 | 2.71153 | 9.29256 | 1.71695 | 0.0105818 | 0.0181903 | 0.000205639 | 4(Loss) | true |
| simdjson (ondemand) | 1529.16 | 0.138975 | 5125.98ms | 631514 | 320 | 9.58707e+07 | 393849 | 0.0685488 | 3.31115 | 10.0465 | 2.04849 | 0.0106038 | 0.0488159 | 0.000414376 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3259.89 | 0.0412967 | 5614.11ms | 631514 | 1280 | 7.45075e+06 | 184748 | 0.118982 | 1.56236 | 4.97624 | 0.822967 | 0.00381606 | 0.0049099 | 7.86082e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2414.87 | 0.0801243 | 7281.43ms | 631514 | 640 | 2.55556e+07 | 249396 | 0.270169 | 2.11268 | 6.57954 | 0.906932 | 0.0120936 | 0.0135831 | 0.000129038 | 2(Loss) | true |
| simdjson (reflection) | 2390.78 | 0.140411 | 7348.68ms | 631514 | 640 | 8.00707e+07 | 251909 | 0.1877 | 2.1059 | 7.06787 | 0.953499 | 0.00700315 | 0.0242567 | 0.000274422 | 3(Loss) | true |
| Glaze | 2287.72 | 0.0453556 | 7611.28ms | 631514 | 1280 | 1.82487e+07 | 263257 | 0.0488861 | 2.20576 | 8.2328 | 1.47698 | 0.00634076 | 0.00387099 | 2.47223e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1777.24 | 0.0657516 | 9551.63ms | 631514 | 1280 | 6.3547e+07 | 338872 | 0.103266 | 2.84968 | 9.04253 | 1.82184 | 0.00777455 | 0.0217441 | 0.000211593 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18951.4 | 0.0264102 | 4371.17ms | 716365 | 4890 | 443238 | 36048.9 | 0.116029 | 0.268455 | 0.725838 | 0.0964467 | 0.000177707 | 0.00540687 | 1.42908e-05 | 1(Win) | true |
| Glaze | 5208.27 | 0.122144 | 7116.08ms | 716365 | 1280 | 3.28575e+07 | 131172 | 0.223078 | 0.967987 | 2.70613 | 0.438133 | 0.000350232 | 0.0503435 | 5.96021e-05 | 2(Loss) | true |
| simdjson (reflection) | 519.622 | 0.235726 | 8312.84ms | 716365 | 320 | 3.07368e+09 | 1.31476e+06 | 0.0528951 | 9.72135 | 30.5323 | 6.82825 | 0.0695748 | 0.29235 | 0.000903485 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 19013.3 | 0.0444151 | 4363.78ms | 716365 | 1280 | 326007 | 35931.7 | 0.162624 | 0.266203 | 0.724758 | 0.0964202 | 0.000175454 | 0.00496153 | 1.00289e-05 | 1(Win) | true |
| Glaze | 6546.91 | 0.129834 | 5720.61ms | 716365 | 1280 | 2.34956e+07 | 104351 | 0.0878087 | 0.775884 | 2.69622 | 0.435824 | 0.000343621 | 0.00404096 | 4.32173e-05 | 2(Loss) | true |
| simdjson (reflection) | 519.455 | 0.236433 | 8324.92ms | 716365 | 320 | 3.09414e+09 | 1.31518e+06 | 0.385622 | 9.76308 | 30.5421 | 6.83051 | 0.0695981 | 0.292624 | 0.000789446 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2968.22 | 0.0785638 | 798.432ms | 2632 | 2560 | 1129.97 | 845.649 | 0.10931 | 1.81211 | 7.10752 | 1.27356 | 0.000760917 | 4.80861e-05 | 2.21136e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2029.58 | 0.0505819 | 839.697ms | 2632 | 4890 | 1913.63 | 1236.74 | 0.264982 | 2.6066 | 10.3883 | 1.67211 | 0.00112024 | 6.27016e-05 | 3.06127e-05 | 2(Loss) | true |
| Glaze | 2009.18 | 0.0641054 | 856.739ms | 2632 | 320 | 205.245 | 1249.3 | 0.0784823 | 2.64482 | 11.0171 | 2.11968 | 0.000745631 | 1.5435e-05 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1783.41 | 0.0759898 | 860.073ms | 2632 | 2560 | 2928.32 | 1407.45 | 0.0578337 | 2.96707 | 9.50456 | 1.56345 | 0.00209872 | 4.77892e-05 | 1.05374e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1712.11 | 0.187555 | 864.598ms | 2632 | 30 | 226.823 | 1466.07 | 0.328597 | 3.08961 | 10.3822 | 1.95023 | 0.00192503 | 1.26646e-05 | 0 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3644.99 | 0.0882848 | 791.912ms | 2632 | 640 | 236.554 | 688.636 | 0.306955 | 1.51621 | 6.13032 | 1.01938 | 0.00110835 | 3.50256e-05 | 1.06858e-05 | 1(Win) | true |
| Glaze | 2584.12 | 0.0498443 | 819.108ms | 2632 | 640 | 150.023 | 971.345 | 0.00402132 | 2.07527 | 9.23366 | 1.68351 | 0.00096647 | 1.42477e-05 | 5.93655e-07 | 2(Loss) | true |
| Jsonifier (two-stage) | 2336.72 | 0.0914228 | 831.956ms | 2632 | 320 | 308.615 | 1074.18 | 0.117961 | 2.28649 | 9.40426 | 1.41375 | 0.000759878 | 1.8997e-05 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1997.9 | 0.127712 | 856.712ms | 2632 | 4890 | 12589 | 1256.35 | 0.0346579 | 2.64497 | 9.00874 | 1.61512 | 0.0014022 | 0.000110952 | 6.45664e-05 | 4(Loss) | true |
| simdjson (reflection) | 1950.72 | 0.1098 | 858.884ms | 2632 | 80 | 159.69 | 1286.74 | 0.131318 | 2.72463 | 8.92249 | 1.38982 | 0.00190445 | 0.000113982 | 2.37462e-05 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10447.8 | 0.201741 | 739.499ms | 2632 | 2560 | 601.385 | 240.249 | 0.499092 | 0.570624 | 1.93047 | 0.300152 | 0.000381275 | 2.98312e-05 | 6.67862e-06 | 1(Win) | true |
| simdjson (reflection) | 7467.6 | 0.157935 | 749.742ms | 2632 | 320 | 90.181 | 336.128 | 0.278757 | 0.770614 | 2.71695 | 0.448328 | 0.000379939 | 2.96828e-05 | 7.12386e-06 | 2(Loss) | true |
| Glaze | 4526.61 | 0.152321 | 773.665ms | 2632 | 2560 | 1826.36 | 554.514 | 0.0145841 | 1.2052 | 4.0984 | 0.674393 | 0.000382165 | 5.22416e-05 | 1.79581e-05 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11590.8 | 0.166154 | 736.1ms | 2632 | 640 | 82.8605 | 216.558 | 0.434064 | 0.524724 | 1.73442 | 0.253419 | 0.000379939 | 3.08701e-05 | 5.3429e-06 | 1(Win) | true |
| simdjson (reflection) | 8251.88 | 0.134852 | 744.771ms | 2632 | 4890 | 822.787 | 304.182 | 0.726993 | 0.705927 | 2.51824 | 0.401216 | 0.000381027 | 2.96803e-05 | 1.34416e-05 | 2(Loss) | true |
| Glaze | 5258.72 | 0.151828 | 764.91ms | 2632 | 320 | 168.06 | 477.316 | 0.184311 | 1.05705 | 3.59005 | 0.569529 | 0.000379939 | 8.31117e-06 | 2.37462e-06 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3027.33 | 0.107936 | 825.111ms | 3370 | 2560 | 3361.37 | 1061.62 | 0.109456 | 1.75748 | 6.85816 | 1.24985 | 0.000596601 | 3.91784e-05 | 1.26345e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2393.76 | 0.10294 | 854.365ms | 3370 | 160 | 305.624 | 1342.61 | 0.112315 | 2.21591 | 8.73531 | 1.38724 | 0.00110905 | 2.04006e-05 | 1.8546e-06 | 2(Loss) | true |
| simdjson (reflection) | 2250.48 | 0.105266 | 863.677ms | 3370 | 80 | 180.79 | 1428.09 | 0.0148823 | 2.35301 | 7.73591 | 1.23472 | 0.00166172 | 6.30564e-05 | 1.8546e-05 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2119.59 | 0.197359 | 894.094ms | 3370 | 40 | 358.204 | 1516.28 | 0.00274804 | 2.49313 | 8.53234 | 1.56083 | 0.0015727 | 0 | 0 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 2113.79 | 0.0862681 | 884.073ms | 3370 | 1280 | 2202.14 | 1520.43 | 0.0981357 | 2.49921 | 10.6374 | 2.05668 | 0.0009477 | 2.85145e-05 | 1.3214e-05 | 4(Tie) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3548.85 | 0.0891505 | 814.831ms | 3370 | 1280 | 834.338 | 905.612 | 0.0578521 | 1.50042 | 6.09674 | 1.05134 | 0.000594167 | 3.06009e-05 | 1.08958e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2730.17 | 0.183609 | 843.799ms | 3370 | 40 | 186.866 | 1177.17 | 0.0474074 | 1.95218 | 7.96677 | 1.18546 | 0.00126855 | 2.22552e-05 | 0 | 2(Loss) | true |
| Glaze | 2598.1 | 0.0582903 | 850.822ms | 3370 | 320 | 166.376 | 1237.01 | 0.324409 | 2.04681 | 9.15015 | 1.69021 | 0.00106732 | 1.29822e-05 | 9.273e-07 | 3(Loss) | true |
| simdjson (ondemand) | 2491.06 | 0.052853 | 858.779ms | 3370 | 4890 | 2273.73 | 1290.16 | 0.300278 | 2.12136 | 7.34866 | 1.27507 | 0.00135534 | 7.00272e-05 | 3.31325e-05 | 4(Loss) | true |
| simdjson (reflection) | 2424.02 | 0.189679 | 864.089ms | 3370 | 640 | 4047.7 | 1325.85 | 0.0379618 | 2.18737 | 7.28131 | 1.09911 | 0.00150686 | 4.68286e-05 | 1.34458e-05 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13338.7 | 0.362286 | 742.292ms | 3643 | 320 | 284.933 | 260.462 | 0.242946 | 0.445937 | 1.4403 | 0.220423 | 0.000274499 | 1.71562e-05 | 8.57809e-06 | 1(Win) | true |
| Glaze | 4248.18 | 0.320956 | 801.648ms | 3682 | 2560 | 18017.5 | 826.573 | 0.223316 | 1.26121 | 4.22868 | 0.705595 | 0.000402507 | 4.15875e-05 | 1.48527e-05 | 2(Loss) | true |
| simdjson (reflection) | 515.593 | 0.091425 | 1403.02ms | 3643 | 2560 | 97157 | 6738.33 | 0.0694874 | 9.78614 | 36.0176 | 7.55092 | 0.0140578 | 0.000164163 | 4.6e-05 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16114.8 | 0.24509 | 737.851ms | 3643 | 640 | 178.689 | 215.592 | 0.023911 | 0.376152 | 1.2885 | 0.183091 | 0.000274499 | 3.64569e-05 | 1.93007e-05 | 1(Win) | true |
| Glaze | 4636.34 | 0.209789 | 795.267ms | 3682 | 640 | 1615.7 | 757.37 | 0.169502 | 1.16798 | 3.92205 | 0.637154 | 0.000274138 | 1.44283e-05 | 8.48724e-07 | 2(Loss) | true |
| simdjson (reflection) | 519.895 | 0.0966757 | 1402.2ms | 3643 | 2560 | 106847 | 6682.57 | 0.0224297 | 9.83442 | 36.0292 | 7.55368 | 0.0138626 | 0.000132639 | 5.35059e-05 | 3(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 898.414 | 0.0603464 | 1213.87ms | 4630 | 1280 | 11259.6 | 4914.79 | 0.0151193 | 5.71751 | 26.9175 | 5.70583 | 0.00278989 | 0.000138026 | 6.80008e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 800.586 | 0.104686 | 1276.65ms | 4630 | 320 | 10667.8 | 5515.35 | 0.0216488 | 6.47949 | 29.5974 | 6.05594 | 0.00451809 | 0.000155238 | 7.89687e-05 | 2(Loss) | true |
| simdjson (reflection) | 746.711 | 0.0368197 | 1317.27ms | 4630 | 4890 | 23180.7 | 5913.28 | 0.146853 | 6.90405 | 27.2368 | 5.02571 | 0.0114533 | 8.97057e-05 | 4.29757e-05 | 3(Loss) | true |
| Glaze | 738.151 | 0.0467737 | 1320.43ms | 4630 | 2560 | 20040.9 | 5981.86 | 0.231106 | 6.95868 | 29.886 | 5.69266 | 0.00603284 | 8.72368e-05 | 3.12163e-05 | 4(Loss) | true |
| simdjson (ondemand) | 670.791 | 0.086039 | 1377.94ms | 4630 | 80 | 2566.07 | 6582.55 | 0.0876551 | 7.72647 | 30.506 | 5.87624 | 0.00800756 | 8.90929e-05 | 5.12959e-05 | 5(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1098.04 | 0.0529738 | 1206.93ms | 4630 | 1280 | 5808.39 | 4021.26 | 0.0398116 | 4.73628 | 22.6428 | 4.73672 | 0.00132121 | 2.8179e-05 | 3.7122e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 956.862 | 0.033175 | 1277.15ms | 4630 | 320 | 749.957 | 4614.57 | 0.0617227 | 5.43301 | 25.3227 | 5.08639 | 0.00254927 | 2.69978e-05 | 0 | 2(Loss) | true |
| Glaze | 869.942 | 0.123155 | 1323.1ms | 4630 | 80 | 3125.9 | 5075.64 | 0.204236 | 5.97165 | 25.4538 | 4.68834 | 0.00512689 | 0.000140389 | 9.9892e-05 | 3(Loss) | true |
| simdjson (reflection) | 867.031 | 0.0818019 | 1328.03ms | 4630 | 320 | 5553.53 | 5092.68 | 0.0203682 | 5.98697 | 24.9972 | 4.50432 | 0.00656317 | 2.83477e-05 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 761.001 | 0.0599149 | 1407.33ms | 4630 | 160 | 1933.67 | 5802.24 | 0.174482 | 6.81871 | 27.8544 | 5.27127 | 0.00432235 | 6.47948e-05 | 2.02484e-05 | 5(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1761.22 | 0.100885 | 964.695ms | 4630 | 640 | 4094.16 | 2507.07 | 0.0338926 | 2.94099 | 9.7797 | 0.886394 | 0.00120714 | 2.56479e-05 | 7.42441e-06 | 1(Win) | true |
| simdjson (reflection) | 1719.61 | 0.0695586 | 969.318ms | 4630 | 4890 | 15599.6 | 2567.74 | 0.224147 | 3.02959 | 9.95313 | 0.597193 | 0.000235593 | 6.0908e-05 | 1.92132e-05 | 2(Loss) | true |
| Glaze | 1490.53 | 0.157829 | 1017.24ms | 4630 | 160 | 3497.61 | 2962.38 | 0.0396799 | 3.50331 | 9.98812 | 0.716199 | 0.000215983 | 3.7797e-05 | 0 | 3(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1800.4 | 0.0925228 | 957.86ms | 4630 | 640 | 3295.35 | 2452.51 | 0.00923712 | 2.90314 | 9.67948 | 0.862851 | 0.00120917 | 1.99109e-05 | 1.01242e-06 | 1(Win) | true |
| simdjson (reflection) | 1769.3 | 0.0775901 | 962.052ms | 4630 | 80 | 299.959 | 2495.62 | 0.0571325 | 2.95959 | 9.84125 | 0.57041 | 0.000215983 | 5.39957e-06 | 0 | 2(Loss) | true |
| Glaze | 1678.17 | 0.109231 | 981.479ms | 4630 | 640 | 5286.43 | 2631.14 | 0.243418 | 3.11026 | 9.48315 | 0.60432 | 0.000275715 | 2.56479e-05 | 1.04617e-05 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1919.9 | 0.0891187 | 1300.67ms | 11579 | 40 | 1050.95 | 5751.65 | 0.0298376 | 2.70261 | 12.546 | 2.43588 | 0.00224329 | 4.10225e-05 | 0 | 1(Win) | true |
| Jsonifier | 1884.32 | 0.0520914 | 1308.49ms | 11579 | 2560 | 23856.5 | 5860.27 | 0.0969524 | 2.73022 | 12.6199 | 2.66577 | 0.00216694 | 4.53407e-05 | 2.27041e-05 | 2(Loss) | true |
| simdjson (reflection) | 1796.05 | 0.0733094 | 1334.44ms | 11579 | 1280 | 26003.8 | 6148.28 | 0.0248098 | 2.84876 | 11.5171 | 2.00561 | 0.00379951 | 2.6921e-05 | 7.69173e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1621.81 | 0.0618487 | 1406.44ms | 11579 | 1280 | 22699.3 | 6808.81 | 0.0231142 | 3.18342 | 12.8119 | 2.34234 | 0.0030522 | 0.000123675 | 7.26666e-05 | 4(Loss) | true |
| Glaze | 1431.01 | 0.155905 | 1502.53ms | 11579 | 160 | 23157.6 | 7716.64 | 0.0254385 | 3.61261 | 15.2042 | 2.82322 | 0.00606648 | 6.20736e-05 | 3.45453e-05 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2242.63 | 0.0391087 | 1302.64ms | 11579 | 4890 | 18133.5 | 4923.94 | 0.132628 | 2.29442 | 10.8566 | 2.05337 | 0.00168029 | 4.55659e-05 | 2.83462e-05 | 1(Win) | true |
| Jsonifier | 2225.33 | 0.0529826 | 1305.29ms | 11579 | 160 | 1105.96 | 4962.22 | 0.0843328 | 2.335 | 10.9354 | 2.28431 | 0.00181201 | 1.99715e-05 | 3.77839e-06 | 2(Loss) | true |
| simdjson (reflection) | 2035.58 | 0.042935 | 1358.42ms | 11579 | 2560 | 13887.7 | 5424.8 | 0.161568 | 2.53831 | 10.7448 | 1.82114 | 0.00297896 | 2.38174e-05 | 9.07489e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1770.19 | 0.0294309 | 1440.66ms | 11579 | 4890 | 16482.4 | 6238.1 | 0.00949251 | 2.91252 | 11.9911 | 2.14958 | 0.00237125 | 2.84169e-05 | 1.26807e-05 | 4(Loss) | true |
| Glaze | 1630.04 | 0.0581048 | 1503.02ms | 11579 | 640 | 9916.31 | 6774.43 | 0.00689681 | 3.17796 | 13.4878 | 2.43449 | 0.00567771 | 1.12002e-05 | 2.29402e-06 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 5318.02 | 0.0534954 | 981.91ms | 14795 | 2560 | 5157.06 | 2653.17 | 0.168353 | 0.983424 | 3.15755 | 0.285232 | 0.000493542 | 2.12012e-05 | 5.54453e-06 | 1(Win) | true |
| Glaze | 3667.44 | 0.173547 | 1110.41ms | 14795 | 640 | 28531.1 | 3847.26 | 0.20941 | 1.41726 | 4.54687 | 0.522204 | 7.08643e-05 | 1.68976e-05 | 6.3366e-07 | 2(Loss) | true |
| simdjson (reflection) | 469.157 | 0.17953 | 3741.77ms | 14795 | 640 | 1.86572e+06 | 30074.4 | 0.107979 | 10.9117 | 37.7221 | 5.23657 | 0.00507847 | 0.000140989 | 8.48048e-05 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 5471.49 | 0.10164 | 974.989ms | 14795 | 320 | 2198.36 | 2578.75 | 0.186605 | 0.956422 | 3.11693 | 0.275904 | 0.000475667 | 6.97026e-06 | 0 | 1(Win) | true |
| Glaze | 4044.54 | 0.0476118 | 1067.79ms | 14795 | 4890 | 13490.5 | 3488.56 | 0.0207216 | 1.28631 | 4.33721 | 0.47462 | 0.000131449 | 3.62694e-05 | 2.05259e-05 | 2(Loss) | true |
| simdjson (reflection) | 469.771 | 0.0683338 | 3737.72ms | 14795 | 4890 | 2.05986e+06 | 30035.1 | 0.00108744 | 10.8926 | 37.7201 | 5.23691 | 0.00475943 | 7.24834e-05 | 3.96282e-05 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1906.65 | 0.0711142 | 881.227ms | 3223 | 320 | 420.574 | 1612.09 | 0.0596693 | 2.76927 | 10.6509 | 1.98449 | 0.00110728 | 3.5875e-05 | 6.78715e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1441.21 | 0.0493821 | 934.588ms | 3223 | 4890 | 5423.92 | 2132.71 | 0.0737493 | 3.61253 | 14.0894 | 2.44276 | 0.00138365 | 6.87162e-05 | 3.07732e-05 | 2(Loss) | true |
| Glaze | 1352.65 | 0.107237 | 943.888ms | 3223 | 2560 | 15201.2 | 2272.35 | 0.0115506 | 3.8629 | 14.6196 | 2.83339 | 0.00224667 | 0.000106413 | 5.28428e-05 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1248.87 | 0.14484 | 969.1ms | 3223 | 40 | 508.302 | 2461.18 | 0.182168 | 4.18966 | 15.6596 | 2.73937 | 0.00173751 | 6.2054e-05 | 1.55135e-05 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1247.28 | 0.0467466 | 967.681ms | 3223 | 4890 | 6489.31 | 2464.31 | 0.241862 | 4.1605 | 15.2231 | 2.6041 | 0.00157552 | 0.000133308 | 5.71683e-05 | 4(Tie) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2346.38 | 0.0788236 | 868.812ms | 3223 | 640 | 682.364 | 1309.97 | 0.064011 | 2.26141 | 9.15483 | 1.59541 | 0.00123866 | 6.6902e-05 | 2.32702e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1696.82 | 0.0599833 | 924.427ms | 3223 | 320 | 377.795 | 1811.44 | 0.0984303 | 3.10613 | 12.5923 | 2.05306 | 0.00118872 | 3.39358e-05 | 3.87837e-06 | 2(Loss) | true |
| Glaze | 1608.15 | 0.13693 | 931.075ms | 3223 | 80 | 547.969 | 1911.33 | 0.0326891 | 3.27136 | 13.0661 | 2.43376 | 0.00126435 | 3.1027e-05 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1416.49 | 0.0503914 | 959.689ms | 3223 | 4890 | 5846.76 | 2169.94 | 0.178782 | 3.70113 | 14.1095 | 2.34564 | 0.00184493 | 8.40711e-05 | 3.08366e-05 | 4(Loss) | true |
| simdjson (reflection) | 1370.36 | 0.113574 | 969.589ms | 3223 | 640 | 4153.26 | 2242.98 | 0.350859 | 3.82466 | 14.0984 | 2.29227 | 0.00184805 | 0.000100838 | 2.66638e-05 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 7464.72 | 0.242491 | 761.647ms | 3223 | 160 | 159.516 | 411.762 | 0.248312 | 0.757741 | 2.25411 | 0.309339 | 0.00031027 | 1.93919e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 7301.51 | 0.308857 | 758.041ms | 3223 | 4890 | 8266.46 | 420.967 | 0.243481 | 0.771608 | 2.46665 | 0.315545 | 0.000310651 | 4.58743e-05 | 1.12306e-05 | 2(Loss) | true |
| Glaze | 3461.74 | 0.145086 | 810.536ms | 3223 | 640 | 1062.09 | 887.905 | 0.0687593 | 1.55669 | 4.95408 | 0.757059 | 0.000315603 | 9.64746e-05 | 3.24814e-05 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8284.31 | 0.0586077 | 754.346ms | 3223 | 1280 | 60.524 | 371.026 | 0.0225355 | 0.684209 | 2.08439 | 0.269004 | 0.000310512 | 3.12694e-05 | 1.38167e-05 | 1(Win) | true |
| simdjson (reflection) | 7945.09 | 0.228771 | 756.473ms | 3223 | 30 | 23.4989 | 386.867 | 0.13805 | 0.714996 | 2.29693 | 0.27583 | 0.00031027 | 0 | 0 | 2(Loss) | true |
| Glaze | 4068.14 | 0.190415 | 793.922ms | 3223 | 1280 | 2649.38 | 755.553 | 0.258659 | 1.33116 | 4.40243 | 0.633573 | 0.000313179 | 6.30236e-05 | 2.03615e-05 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2558.33 | 0.0779425 | 935.947ms | 5839 | 2560 | 7368.03 | 2176.61 | 0.0222487 | 2.04028 | 7.84912 | 1.48433 | 0.000601492 | 2.99709e-05 | 1.11053e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2375.45 | 0.0589637 | 957.647ms | 5839 | 2560 | 4890.95 | 2344.19 | 0.168251 | 2.19546 | 8.52869 | 1.41343 | 0.000710136 | 2.62914e-05 | 7.22512e-06 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 2134.39 | 0.144302 | 986.873ms | 5839 | 80 | 1133.87 | 2608.95 | 0.00862342 | 2.45099 | 9.08221 | 1.48039 | 0.000952646 | 3.8534e-05 | 2.14078e-06 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 2127.05 | 0.118645 | 985.439ms | 5839 | 640 | 6174.41 | 2617.94 | 0.0239391 | 2.45969 | 9.23463 | 1.53708 | 0.00129731 | 2.48865e-05 | 3.47876e-06 | 3(Tie) | true |
| Glaze | 1792.12 | 0.0908488 | 1032.77ms | 5839 | 80 | 637.486 | 3107.21 | 0.209225 | 2.912 | 11.2009 | 2.14044 | 0.00198022 | 2.35486e-05 | 0 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3004.98 | 0.0616816 | 924.04ms | 5839 | 2560 | 3344.61 | 1853.09 | 0.267353 | 1.75405 | 7.02329 | 1.2694 | 0.000613266 | 2.16085e-05 | 6.28853e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2747.68 | 0.0586397 | 944.378ms | 5839 | 4890 | 6906.16 | 2026.62 | 0.00378567 | 1.90027 | 7.70235 | 1.19832 | 0.000625019 | 3.32718e-05 | 8.89583e-06 | 2(Loss) | true |
| simdjson (ondemand) | 2432.8 | 0.0507874 | 971.146ms | 5839 | 320 | 432.439 | 2288.93 | 0.00491473 | 2.15535 | 8.38037 | 1.32009 | 0.000886282 | 2.56893e-05 | 5.35194e-07 | 3(Loss) | true |
| simdjson (reflection) | 2369.83 | 0.170815 | 984.056ms | 5839 | 40 | 644.397 | 2349.75 | 0.00070929 | 2.2112 | 8.37369 | 1.29012 | 0.00071502 | 7.7068e-05 | 1.28447e-05 | 4(Loss) | true |
| Glaze | 2003.23 | 0.0884421 | 1019.71ms | 5839 | 2560 | 15473 | 2779.76 | 0.0494121 | 2.60896 | 10.3408 | 1.91985 | 0.00156457 | 6.34874e-05 | 3.92699e-05 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15016.8 | 0.0420404 | 762.449ms | 6938 | 4890 | 167.786 | 440.612 | 0.0903101 | 0.371708 | 1.10205 | 0.143557 | 0.000144281 | 2.98584e-05 | 1.05226e-05 | 1(Win) | true |
| Glaze | 3188.1 | 0.340071 | 933.394ms | 6960 | 1280 | 64165.9 | 2081.99 | 0.395139 | 1.63255 | 4.27629 | 0.70388 | 0.000290612 | 3.72665e-05 | 8.0819e-06 | 2(Loss) | true |
| simdjson (reflection) | 490.628 | 0.0762927 | 2072.64ms | 6938 | 4890 | 517654 | 13486 | 0.250116 | 10.3773 | 38.6432 | 7.27825 | 0.00825194 | 0.000175908 | 8.37096e-05 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16965.3 | 0.168243 | 756.641ms | 6938 | 160 | 68.8868 | 390.006 | 0.53003 | 0.339839 | 1.02695 | 0.125396 | 0.000144134 | 1.98184e-05 | 1.80167e-06 | 1(Win) | true |
| Glaze | 3367.61 | 0.445536 | 920.017ms | 6960 | 1280 | 98707.5 | 1971 | 0.217008 | 1.55385 | 3.91135 | 0.627299 | 0.000342358 | 2.70519e-05 | 5.83693e-06 | 2(Loss) | true |
| simdjson (reflection) | 491.413 | 0.0721536 | 2079.14ms | 6938 | 4890 | 461530 | 13464.4 | 0.319313 | 10.389 | 38.69 | 7.28993 | 0.00876958 | 0.000324257 | 0.000206209 | 3(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2381.8 | 0.111053 | 915.869ms | 4857 | 160 | 746.289 | 1944.75 | 0.029558 | 2.20738 | 8.58534 | 1.61231 | 0.000213609 | 2.95965e-05 | 2.57361e-06 | 1(Win) | true |
| Glaze | 1840.45 | 0.121003 | 974.509ms | 4857 | 2560 | 23742 | 2516.77 | 0.00717014 | 2.82749 | 11.3265 | 2.2376 | 0.000213448 | 9.90034e-05 | 3.75585e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1688.71 | 0.121607 | 999.831ms | 4857 | 80 | 890.096 | 2742.93 | 0.0319104 | 3.09597 | 12.1604 | 2.01668 | 0.00102687 | 5.91929e-05 | 2.05888e-05 | 3(Loss) | true |
| simdjson (reflection) | 1578.71 | 0.0784779 | 1015.99ms | 4857 | 1280 | 6786.39 | 2934.05 | 0.0968298 | 3.30459 | 12.8073 | 2.14392 | 0.000936471 | 7.44737e-05 | 3.42611e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1287.24 | 0.117933 | 1084.8ms | 4857 | 80 | 1440.72 | 3598.39 | 0.0350729 | 4.04672 | 14.2162 | 2.67717 | 0.00163681 | 4.11777e-05 | 5.14721e-06 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3248.92 | 0.107472 | 888.423ms | 4857 | 320 | 751.275 | 1425.7 | 0.280251 | 1.63114 | 6.45954 | 1.12127 | 0.000357088 | 4.95419e-05 | 1.41548e-05 | 1(Win) | true |
| Glaze | 2569.74 | 0.103595 | 924.657ms | 4857 | 320 | 1115.8 | 1802.52 | 0.0938806 | 2.05112 | 8.52357 | 1.58616 | 0.0014039 | 3.98909e-05 | 2.57361e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2081.31 | 0.0640123 | 968.008ms | 4857 | 4890 | 9924.3 | 2225.52 | 0.0276491 | 2.50793 | 10.0972 | 1.54232 | 0.000953108 | 6.19349e-05 | 2.04204e-05 | 3(Loss) | true |
| simdjson (reflection) | 1827.13 | 0.0620508 | 1006.36ms | 4857 | 2560 | 6334.79 | 2535.12 | 0.015591 | 2.8408 | 11.4301 | 1.81449 | 0.00074152 | 6.69137e-05 | 1.14204e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1555.34 | 0.0822615 | 1041.86ms | 4857 | 1280 | 7682.31 | 2978.13 | 0.0841629 | 3.34572 | 11.9263 | 2.17274 | 0.00246197 | 8.702e-05 | 3.63522e-05 | 5(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10527.7 | 0.0900492 | 763.264ms | 4857 | 1280 | 200.926 | 439.98 | 0.0214807 | 0.53295 | 1.65061 | 0.270743 | 0.00020621 | 3.34569e-05 | 3.86041e-06 | 1(Win) | true |
| simdjson (reflection) | 8131.34 | 0.142376 | 775.643ms | 4857 | 4890 | 3216.59 | 569.647 | 0.209031 | 0.675639 | 2.05209 | 0.325304 | 0.000205888 | 0.000119491 | 7.01873e-05 | 2(Loss) | true |
| Glaze | 4153.15 | 0.110679 | 831.717ms | 4857 | 2560 | 3900.79 | 1115.3 | 0.0388969 | 1.28299 | 3.7099 | 0.606547 | 0.000260578 | 6.44206e-05 | 1.96237e-05 | 3(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11576.4 | 0.320912 | 757.878ms | 4857 | 4890 | 8062.56 | 400.126 | 0.363649 | 0.488647 | 1.53366 | 0.242125 | 0.000206309 | 5.35562e-05 | 2.3073e-05 | 1(Win) | true |
| simdjson (reflection) | 8854.96 | 0.0637257 | 770.849ms | 4857 | 2560 | 284.468 | 523.096 | 0.135576 | 0.626333 | 1.93515 | 0.296685 | 0.00020613 | 6.16057e-05 | 3.2733e-05 | 2(Loss) | true |
| Glaze | 4931.36 | 0.274322 | 813.159ms | 4857 | 4890 | 32466.5 | 939.294 | 0.0589413 | 1.08963 | 3.23286 | 0.496603 | 0.000211109 | 2.21467e-05 | 7.91555e-06 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2654.54 | 0.187036 | 963.33ms | 6701 | 80 | 1621.97 | 2407.41 | 0.269164 | 1.97363 | 7.44367 | 1.39875 | 0.000718176 | 1.49231e-05 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2189.88 | 0.134463 | 1018.96ms | 6701 | 80 | 1231.77 | 2918.22 | 0.10205 | 2.38559 | 9.4265 | 1.50679 | 0.000886062 | 2.98463e-05 | 0 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 2074.35 | 0.0702137 | 1034.32ms | 6701 | 1280 | 5989.24 | 3080.77 | 0.116228 | 2.48464 | 9.71557 | 1.57394 | 0.000580021 | 3.70747e-05 | 1.16587e-05 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2073.93 | 0.072188 | 1030.58ms | 6701 | 1280 | 6333.32 | 3081.38 | 0.0663071 | 2.51474 | 10.4132 | 2.10655 | 0.000293566 | 5.57286e-05 | 1.53895e-05 | 3(Tie) | true |
| simdjson (ondemand) | 1728.19 | 0.0475503 | 1095.3ms | 6701 | 4890 | 15118.6 | 3697.84 | 0.0656757 | 2.99352 | 10.7478 | 1.96254 | 0.00120722 | 6.20119e-05 | 2.72828e-05 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3347.02 | 0.0691638 | 939.758ms | 6701 | 320 | 558.047 | 1909.33 | 0.135046 | 1.54406 | 5.94225 | 1.05223 | 0.000677138 | 1.58558e-05 | 4.66348e-07 | 1(Win) | true |
| Jsonifier (two-stage) | 2748.8 | 0.102954 | 982.098ms | 6701 | 80 | 458.323 | 2324.86 | 0.0220492 | 1.90736 | 7.93106 | 1.16296 | 0.000542829 | 5.2231e-05 | 3.73079e-06 | 2(Loss) | true |
| Glaze | 2675.65 | 0.0718797 | 987.254ms | 6701 | 320 | 943.153 | 2388.42 | 0.0653318 | 1.9544 | 8.42934 | 1.64632 | 0.00108986 | 2.70482e-05 | 7.92792e-06 | 3(Loss) | true |
| simdjson (reflection) | 2421.54 | 0.0778929 | 1016.46ms | 6701 | 2560 | 10817.6 | 2639.05 | 0.013886 | 2.14651 | 8.71497 | 1.33488 | 0.000554197 | 6.7912e-05 | 2.87387e-05 | 4(Loss) | true |
| simdjson (ondemand) | 2126.62 | 0.145786 | 1051.16ms | 6701 | 320 | 6141.61 | 3005.04 | 0.137145 | 2.44966 | 8.95583 | 1.56992 | 0.00147506 | 4.05723e-05 | 1.86539e-06 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14774.1 | 0.300383 | 766.765ms | 7376 | 4890 | 10002.2 | 476.122 | 0.405088 | 0.375964 | 1.1353 | 0.177874 | 0.00013588 | 4.90731e-05 | 2.2679e-05 | 1(Win) | true |
| Glaze | 3217.68 | 0.0941984 | 948.021ms | 7376 | 4890 | 20737.2 | 2186.14 | 0.153825 | 1.62725 | 4.10521 | 0.683433 | 0.000136989 | 7.09203e-05 | 2.54237e-05 | 2(Loss) | true |
| simdjson (reflection) | 479.515 | 0.0817904 | 2209.24ms | 7376 | 4890 | 703966 | 14669.6 | 0.177137 | 10.6649 | 39.3842 | 8.02278 | 0.017165 | 0.000207798 | 0.0001226 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16589.1 | 0.595365 | 761.606ms | 7376 | 2560 | 16315.6 | 424.032 | 0.495541 | 0.342495 | 1.0583 | 0.160249 | 0.000135999 | 2.62147e-05 | 7.83792e-06 | 1(Win) | true |
| Glaze | 3960.23 | 0.207903 | 903.128ms | 7376 | 4890 | 66685.7 | 1776.24 | 0.322166 | 1.32812 | 3.79799 | 0.61307 | 0.000148827 | 3.01924e-05 | 1.24208e-05 | 2(Loss) | true |
| simdjson (reflection) | 487.668 | 0.0827992 | 2185.41ms | 7376 | 4890 | 697515 | 14424.4 | 0.536913 | 10.4928 | 39.3884 | 8.02386 | 0.014738 | 0.000215423 | 0.00013807 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2318.96 | 0.139894 | 789.981ms | 1691 | 80 | 75.7158 | 695.425 | 0.118773 | 2.34681 | 7.55943 | 1.38794 | 0.000591366 | 6.65287e-05 | 0 | 1(Win) | true |
| Glaze | 1973.07 | 0.238183 | 800.872ms | 1691 | 80 | 303.188 | 817.337 | 0.0596805 | 2.73907 | 10.1094 | 1.98581 | 0.00113099 | 0.000110881 | 7.39208e-06 | 2(Loss) | true |
| simdjson (reflection) | 1820.82 | 0.155608 | 810.904ms | 1691 | 160 | 303.904 | 885.681 | 0.00352823 | 2.95818 | 9.87995 | 1.644 | 0.00120121 | 0.000147842 | 0 | 3(Loss) | true |
| Jsonifier (two-stage) | 1767.08 | 0.124532 | 818.415ms | 1691 | 80 | 103.329 | 912.612 | 0.116289 | 3.04235 | 10.5074 | 1.71969 | 0.000591366 | 6.65287e-05 | 1.47842e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1534.01 | 0.180472 | 828.618ms | 1691 | 4890 | 17601.9 | 1051.28 | 0.0656499 | 3.47275 | 10.5766 | 1.70077 | 0.0015026 | 0.000133753 | 3.80941e-05 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3029.54 | 0.174053 | 781.362ms | 1691 | 80 | 68.6733 | 532.312 | 0.0774321 | 1.82719 | 6.01064 | 1.00296 | 0.000591366 | 9.6097e-05 | 0 | 1(Win) | true |
| Glaze | 2487.78 | 0.237573 | 790.439ms | 1691 | 30 | 71.1506 | 648.233 | 0.0308436 | 2.19604 | 8.57363 | 1.60201 | 0.00118273 | 0.000157698 | 9.8561e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2079.67 | 0.0878706 | 808.185ms | 1691 | 160 | 74.2861 | 775.444 | 0.744596 | 2.56062 | 8.95387 | 1.33412 | 0.000591366 | 0.000129361 | 7.39208e-06 | 3(Loss) | true |
| simdjson (reflection) | 2011.55 | 0.175281 | 808.165ms | 1691 | 1280 | 2527.58 | 801.701 | 0.629143 | 2.67517 | 8.92726 | 1.38675 | 0.00178195 | 0.000326637 | 0.00023516 | 4(Loss) | true |
| simdjson (ondemand) | 1814.71 | 0.121214 | 818.165ms | 1691 | 320 | 371.303 | 888.663 | 0.070281 | 2.93225 | 9.18332 | 1.35009 | 0.00156158 | 6.65287e-05 | 7.39208e-06 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8499.82 | 0.224947 | 738.778ms | 1996 | 40 | 10.1513 | 223.95 | 0.126677 | 0.714366 | 1.49549 | 0.243988 | 0.000501002 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 6636.33 | 0.361387 | 745.749ms | 1996 | 1280 | 1375.37 | 286.835 | 0.301148 | 0.880567 | 1.86723 | 0.271042 | 0.000501785 | 6.45823e-05 | 3.40525e-05 | 2(Loss) | true |
| Glaze | 4924.66 | 0.565264 | 755.717ms | 1996 | 2560 | 12221.1 | 386.531 | 0.678332 | 1.14742 | 3.54108 | 0.588177 | 0.000503742 | 8.31742e-05 | 3.20954e-05 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10091.6 | 0.387953 | 734.762ms | 1996 | 40 | 21.4199 | 188.625 | 0.0926907 | 0.622958 | 1.34519 | 0.207415 | 0.000601202 | 6.26253e-05 | 1.25251e-05 | 1(Win) | true |
| simdjson (reflection) | 7442.63 | 0.126544 | 742.377ms | 1996 | 640 | 67.0398 | 255.761 | 0.0519554 | 0.805641 | 1.70541 | 0.231463 | 0.000501002 | 4.46205e-05 | 6.26253e-06 | 2(Loss) | true |
| Glaze | 5834.68 | 0.270996 | 747.297ms | 1996 | 2560 | 2001.02 | 326.245 | 0.0919201 | 0.991484 | 2.96042 | 0.462926 | 0.000502372 | 0.000129556 | 6.39952e-05 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2594.75 | 0.250479 | 798.166ms | 2158 | 40 | 157.874 | 793.15 | 0.153162 | 2.08441 | 6.91659 | 1.27016 | 0.000463392 | 6.95088e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 2226.34 | 0.321184 | 813.651ms | 2158 | 40 | 352.605 | 924.4 | 0.0757822 | 2.41152 | 8.00927 | 1.29935 | 0.00139018 | 9.26784e-05 | 1.15848e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2112.82 | 0.367636 | 817.003ms | 2158 | 1280 | 16414.4 | 974.069 | 0.168627 | 2.53313 | 8.84013 | 1.40964 | 0.00046846 | 6.91468e-05 | 1.12228e-05 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1988.29 | 0.187385 | 825.312ms | 2158 | 80 | 300.956 | 1035.08 | 0.028975 | 2.73715 | 8.55514 | 1.34384 | 0.00124537 | 8.10936e-05 | 5.7924e-06 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1984.41 | 0.159735 | 820.577ms | 2158 | 320 | 878.188 | 1037.1 | 0.0641404 | 2.6952 | 9.70436 | 1.89666 | 0.000818177 | 0.000146258 | 6.66126e-05 | 4(Tie) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3335.14 | 0.168501 | 788.366ms | 2158 | 4890 | 5286.74 | 617.074 | 0.0197869 | 1.64263 | 5.70575 | 0.968489 | 0.000465003 | 9.87433e-05 | 4.1222e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2565.46 | 0.120075 | 807.359ms | 2158 | 2560 | 2375.31 | 802.207 | 0.0369723 | 2.10593 | 7.6228 | 1.10751 | 0.000465745 | 8.97822e-05 | 4.01848e-05 | 2(Loss) | true |
| simdjson (reflection) | 2553.7 | 0.11267 | 810.907ms | 2158 | 640 | 527.664 | 805.9 | 0.262987 | 2.11883 | 7.26274 | 1.09778 | 0.000926784 | 0.000156395 | 7.96455e-05 | 3(Loss) | true |
| Glaze | 2390 | 0.173688 | 809.202ms | 2158 | 80 | 178.952 | 861.1 | 0.557615 | 2.25716 | 8.49861 | 1.59546 | 0.000463392 | 4.63392e-05 | 3.47544e-05 | 4(Loss) | true |
| simdjson (ondemand) | 2277.71 | 0.287485 | 820.785ms | 2158 | 40 | 269.895 | 903.55 | 0.0497788 | 2.32375 | 7.46339 | 1.06905 | 0.00108897 | 2.31696e-05 | 0 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11331.2 | 0.0652798 | 741.409ms | 2866 | 160 | 3.96714 | 241.213 | 0.181705 | 0.527336 | 1.13119 | 0.182833 | 0.000348918 | 7.19644e-05 | 5.23378e-05 | 1(Win) | true |
| Glaze | 3604.24 | 0.884114 | 797.23ms | 2866 | 80 | 3596.1 | 758.337 | 0.0313087 | 1.51577 | 4.02652 | 0.670621 | 0.00275645 | 4.79763e-05 | 0 | 2(Loss) | true |
| simdjson (reflection) | 519.845 | 0.326309 | 1258.49ms | 2866 | 160 | 47095.7 | 5257.77 | 0.214666 | 9.96832 | 35.828 | 7.50349 | 0.00782013 | 6.32415e-05 | 4.36148e-06 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13980.7 | 0.169471 | 738.427ms | 2866 | 30 | 3.2931 | 195.5 | 0.205023 | 0.442568 | 0.967551 | 0.144452 | 0.000348918 | 0 | 0 | 1(Win) | true |
| Glaze | 4445.86 | 0.504947 | 780.202ms | 2866 | 320 | 3083.77 | 614.781 | 0.174145 | 1.24327 | 3.3709 | 0.529658 | 0.00136732 | 2.50785e-05 | 1.09037e-06 | 2(Loss) | true |
| simdjson (reflection) | 514.348 | 0.0658542 | 1257.9ms | 2866 | 4890 | 59884.5 | 5313.97 | 0.128594 | 10.0839 | 35.8728 | 7.51588 | 0.0090265 | 0.00020771 | 0.000111739 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2500.43 | 0.0603538 | 883.871ms | 4390 | 4890 | 4993.63 | 1674.36 | 0.312276 | 2.09719 | 9.94693 | 1.70775 | 0.000599196 | 4.20644e-05 | 1.2624e-05 | 1(Win) | true |
| Glaze | 1884.41 | 0.0432962 | 935.363ms | 4390 | 320 | 296.091 | 2221.72 | 0.113357 | 2.78323 | 13.0267 | 2.59021 | 0.000568764 | 2.70501e-05 | 1.42369e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1643.18 | 0.0874867 | 972.56ms | 4390 | 640 | 3179.96 | 2547.88 | 0.0147816 | 3.18266 | 14.6062 | 2.35786 | 0.00369483 | 9.46754e-05 | 4.55581e-05 | 3(Loss) | true |
| simdjson (reflection) | 1525.25 | 0.102549 | 992.347ms | 4390 | 640 | 5070.92 | 2744.88 | 0.137547 | 3.41071 | 13.2278 | 2.12187 | 0.00205688 | 9.68109e-05 | 4.73377e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1181.82 | 0.166731 | 1074.29ms | 4390 | 30 | 1046.6 | 3542.53 | 0.110909 | 4.41043 | 17.3155 | 3.06583 | 0.00302961 | 3.03721e-05 | 7.59301e-06 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2961.12 | 0.046776 | 881.128ms | 4390 | 640 | 279.926 | 1413.87 | 0.148969 | 1.78936 | 8.78064 | 1.43667 | 0.00059617 | 2.3135e-05 | 3.55923e-06 | 1(Win) | true |
| Glaze | 2179.81 | 0.0756541 | 926.22ms | 4390 | 1280 | 2702.5 | 1920.64 | 0.0623554 | 2.41064 | 11.6367 | 2.27198 | 0.000627847 | 2.13554e-05 | 1.95757e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1819.52 | 0.181407 | 974.062ms | 4390 | 40 | 696.921 | 2300.95 | 0.312658 | 2.88432 | 13.436 | 2.08588 | 0.00366173 | 7.40319e-05 | 6.26424e-05 | 3(Loss) | true |
| simdjson (reflection) | 1685.23 | 0.0567373 | 983.185ms | 4390 | 2560 | 5086.13 | 2484.31 | 0.0268476 | 3.08422 | 12.2212 | 1.88337 | 0.00148064 | 4.18209e-05 | 1.42369e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1293.79 | 0.0397953 | 1065.81ms | 4390 | 4890 | 8109.1 | 3235.93 | 0.117161 | 4.01099 | 15.9565 | 2.76538 | 0.00347252 | 4.45798e-05 | 1.5745e-05 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11237.4 | 0.170602 | 751.421ms | 4390 | 160 | 64.6376 | 372.562 | 0.387336 | 0.507158 | 2.00592 | 0.249886 | 0.00022779 | 4.27107e-05 | 4.27107e-06 | 1(Win) | true |
| simdjson (reflection) | 8411.99 | 0.327086 | 768.464ms | 4390 | 4890 | 12958.8 | 497.698 | 0.767777 | 0.656975 | 2.45854 | 0.375171 | 0.000228722 | 3.2049e-05 | 1.13196e-05 | 2(Loss) | true |
| Glaze | 3883.75 | 0.13884 | 831.307ms | 4390 | 4890 | 10953.9 | 1077.99 | 0.0770989 | 1.36717 | 4.76492 | 0.753075 | 0.000228769 | 5.45952e-05 | 1.55587e-05 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12165.7 | 0.0982709 | 748.412ms | 4390 | 640 | 73.1952 | 344.133 | 0.0394859 | 0.471785 | 1.8959 | 0.224374 | 0.00022779 | 1.24573e-05 | 1.06777e-06 | 1(Win) | true |
| simdjson (reflection) | 9113.13 | 0.0759573 | 762.773ms | 4390 | 1280 | 155.863 | 459.406 | 0.133502 | 0.613369 | 2.34487 | 0.348975 | 0.00022779 | 2.7584e-05 | 1.3881e-05 | 2(Loss) | true |
| Glaze | 4187.36 | 0.417 | 816.375ms | 4390 | 320 | 5562.5 | 999.825 | 0.415837 | 1.29816 | 4.36743 | 0.663098 | 0.000229926 | 2.42027e-05 | 2.84738e-06 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3787.8 | 0.161853 | 958.412ms | 9378 | 40 | 584.182 | 2361.15 | 0.164198 | 1.38309 | 6.47025 | 1.14257 | 0.0017781 | 3.73214e-05 | 3.19898e-05 | 1(Win) | true |
| simdjson (reflection) | 3018.39 | 0.102008 | 1016.89ms | 9378 | 2560 | 23387.2 | 2963.03 | 0.139364 | 1.72109 | 6.89402 | 1.02368 | 0.000879677 | 1.32458e-05 | 2.4992e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2983.34 | 0.0639901 | 1021.61ms | 9378 | 2560 | 9420.63 | 2997.83 | 0.292155 | 1.73209 | 7.93026 | 1.23747 | 0.00203123 | 3.54886e-05 | 1.52868e-05 | 3(Loss) | true |
| Glaze | 2428.88 | 0.124006 | 1092.96ms | 9378 | 640 | 13343.7 | 3682.18 | 0.0687385 | 2.13931 | 9.47121 | 1.81009 | 0.00349771 | 3.7488e-05 | 1.84941e-05 | 4(Loss) | true |
| simdjson (ondemand) | 2374.73 | 0.0584089 | 1099.92ms | 9378 | 160 | 774.228 | 3766.13 | 0.0416715 | 2.19293 | 8.80753 | 1.46556 | 0.00111431 | 2.1993e-05 | 2.66581e-06 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4233.04 | 0.0879435 | 958.549ms | 9378 | 160 | 552.387 | 2112.8 | 0.0153801 | 1.2406 | 5.92355 | 1.01557 | 0.00158949 | 2.59917e-05 | 1.4662e-05 | 1(Win) | true |
| simdjson (reflection) | 3321.71 | 0.0471342 | 1008.86ms | 9378 | 4890 | 7875.5 | 2692.45 | 0.0107885 | 1.56971 | 6.4228 | 0.912029 | 0.000780184 | 2.27657e-05 | 9.791e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 3281.32 | 0.0621346 | 1019.38ms | 9378 | 2560 | 7342.29 | 2725.6 | 0.0266067 | 1.58989 | 7.38249 | 1.11015 | 0.00205934 | 2.51586e-05 | 8.70555e-06 | 3(Loss) | true |
| Glaze | 2620.49 | 0.059151 | 1084.3ms | 9378 | 2560 | 10433.3 | 3412.93 | 0.190942 | 1.96908 | 8.81926 | 1.66112 | 0.00370119 | 1.68696e-05 | 5.78981e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2601.98 | 0.123937 | 1087.87ms | 9378 | 320 | 5807.16 | 3437.21 | 0.0765195 | 2.00154 | 8.15494 | 1.3216 | 0.00140722 | 2.29926e-05 | 9.33035e-06 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 23198.5 | 0.346569 | 761.445ms | 11521 | 4890 | 13174.9 | 473.619 | 0.302175 | 0.240403 | 0.824842 | 0.097995 | 8.7011e-05 | 2.13889e-05 | 1.49811e-05 | 1(Win) | true |
| Glaze | 5914.4 | 0.181481 | 905.374ms | 11521 | 640 | 7274.49 | 1857.72 | 0.0571612 | 0.885216 | 3.91051 | 0.66522 | 0.000238152 | 1.69527e-05 | 9.49353e-07 | 2(Loss) | true |
| simdjson (reflection) | 519.568 | 0.109666 | 2857.12ms | 11521 | 4890 | 2.62997e+06 | 21146.9 | 0.267733 | 9.74708 | 38.0506 | 7.00816 | 0.012403 | 0.000136108 | 7.9272e-05 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 27524.1 | 0.0731006 | 752.639ms | 11521 | 4890 | 416.394 | 399.188 | 0.0130066 | 0.206466 | 0.773284 | 0.0854961 | 8.68513e-05 | 1.19103e-05 | 7.02904e-06 | 1(Win) | true |
| Glaze | 7197.26 | 0.189293 | 869.787ms | 11521 | 640 | 5344.33 | 1526.59 | 0.11481 | 0.741487 | 3.64795 | 0.607847 | 0.000338512 | 5.01801e-06 | 1.35622e-07 | 2(Loss) | true |
| simdjson (reflection) | 512.872 | 0.305946 | 2876.33ms | 11521 | 640 | 2.74936e+06 | 21423 | 0.310953 | 9.85319 | 38.0984 | 7.01576 | 0.0144197 | 0.000124637 | 7.75757e-05 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2832.15 | 0.0983637 | 874.161ms | 4669 | 80 | 191.327 | 1572.2 | 0.218323 | 1.86441 | 7.26301 | 1.47505 | 0.0016224 | 1.33862e-05 | 0 | 1(Win) | true |
| Glaze | 2071.34 | 0.0658087 | 938.654ms | 4669 | 4890 | 9786.33 | 2149.67 | 0.136383 | 2.50744 | 9.62519 | 1.82544 | 0.00100471 | 4.75223e-05 | 1.74321e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1972.36 | 0.123659 | 945.736ms | 4669 | 4890 | 38109.8 | 2257.55 | 0.0827632 | 2.63821 | 10.4943 | 1.81645 | 0.00115324 | 4.41497e-05 | 1.44976e-05 | 3(Loss) | true |
| simdjson (reflection) | 1698.79 | 0.0522652 | 986.326ms | 4669 | 4890 | 9176.98 | 2621.1 | 0.00280336 | 3.04831 | 12.3752 | 1.81131 | 0.00078265 | 4.86172e-05 | 1.89651e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1347.3 | 0.31547 | 1053.67ms | 4669 | 160 | 17392.1 | 3304.9 | 0.0166392 | 3.86331 | 14.809 | 2.54894 | 0.00151398 | 3.34654e-05 | 8.0317e-06 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3116.29 | 0.13307 | 864.399ms | 4669 | 80 | 289.218 | 1428.85 | 0.0770443 | 1.69912 | 6.81688 | 1.36517 | 0.00111641 | 5.35447e-06 | 0 | 1(Win) | true |
| Glaze | 2294.31 | 0.0627175 | 918.638ms | 4669 | 2560 | 3792.8 | 1940.76 | 0.0402106 | 2.27679 | 8.88263 | 1.65282 | 0.00098405 | 4.34214e-05 | 2.27565e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2100.58 | 0.105693 | 934.67ms | 4669 | 640 | 3212.5 | 2119.75 | 0.168345 | 2.49034 | 10.0454 | 1.70593 | 0.00154945 | 3.24614e-05 | 6.69308e-06 | 3(Loss) | true |
| simdjson (reflection) | 1756.78 | 0.0611708 | 982.002ms | 4669 | 2560 | 6153.75 | 2534.58 | 0.241934 | 2.97044 | 12.081 | 1.7342 | 0.000783174 | 4.92778e-05 | 2.09159e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1475.38 | 0.0797426 | 1034.61ms | 4669 | 80 | 463.354 | 3018.01 | 0.0368756 | 3.53901 | 13.9574 | 2.37631 | 0.00145106 | 0.000107089 | 4.5513e-05 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13370 | 0.180701 | 753.751ms | 4669 | 80 | 28.9733 | 333.038 | 0.0488171 | 0.432285 | 1.33262 | 0.178839 | 0.000214179 | 8.0317e-06 | 2.67723e-06 | 1(Win) | true |
| simdjson (reflection) | 10682.1 | 0.182075 | 761.417ms | 4669 | 160 | 92.1621 | 416.837 | 0.129114 | 0.527511 | 1.61898 | 0.187192 | 0.000214179 | 2.94496e-05 | 1.20475e-05 | 2(Loss) | true |
| Glaze | 3879.45 | 0.15005 | 840.074ms | 4669 | 4890 | 14504 | 1147.77 | 0.0607266 | 1.36932 | 3.4365 | 0.49561 | 0.000214967 | 5.1727e-05 | 1.28332e-05 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15001.3 | 0.0576353 | 749.316ms | 4669 | 2560 | 74.9215 | 296.821 | 0.0961625 | 0.384593 | 1.22746 | 0.154637 | 0.000214262 | 2.52664e-05 | 1.43065e-05 | 1(Win) | true |
| simdjson (reflection) | 11901.4 | 0.241708 | 757.504ms | 4669 | 30 | 24.5333 | 374.133 | 0.0445276 | 0.477911 | 1.51381 | 0.16299 | 0.000214179 | 2.85571e-05 | 2.85571e-05 | 2(Loss) | true |
| Glaze | 4709.59 | 0.247055 | 816.467ms | 4669 | 4890 | 26679.4 | 945.454 | 0.545755 | 1.1309 | 2.95716 | 0.386378 | 0.000215449 | 2.63672e-05 | 8.62846e-06 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3641.2 | 0.0853279 | 928.341ms | 7932 | 4890 | 15366.2 | 2077.49 | 0.0351336 | 1.42992 | 5.84733 | 1.11838 | 0.000640464 | 3.07831e-05 | 1.31228e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3089.47 | 0.0415943 | 970.116ms | 7932 | 320 | 331.906 | 2448.49 | 0.167297 | 1.69553 | 6.93243 | 1.12254 | 0.00065833 | 1.5759e-05 | 3.93974e-06 | 2(Loss) | true |
| simdjson (reflection) | 2739.85 | 0.175913 | 1000.5ms | 7932 | 640 | 15097 | 2760.93 | 0.00147145 | 1.90239 | 7.86359 | 1.08976 | 0.000541517 | 1.61529e-05 | 9.84934e-07 | 3(Loss) | true |
| Glaze | 2358.81 | 0.108523 | 1043.15ms | 7932 | 640 | 7751.82 | 3206.94 | 0.163976 | 2.20398 | 8.51273 | 1.65809 | 0.00196632 | 2.44264e-05 | 2.9548e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2158.65 | 0.399741 | 1072.53ms | 7932 | 80 | 15698.1 | 3504.29 | 0.0303292 | 2.36556 | 9.29614 | 1.52395 | 0.000877774 | 2.83661e-05 | 0 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3955.32 | 0.180743 | 915.078ms | 7932 | 30 | 358.466 | 1912.5 | 0.0766297 | 1.33031 | 5.58359 | 1.05345 | 0.000617751 | 2.10119e-05 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3242.55 | 0.170625 | 957.368ms | 7932 | 30 | 475.334 | 2332.9 | 0.151686 | 1.6163 | 6.66717 | 1.05724 | 0.000626156 | 0.000142881 | 0.00010506 | 2(Loss) | true |
| simdjson (reflection) | 2801.99 | 0.0702684 | 997.056ms | 7932 | 1280 | 4606.41 | 2699.7 | 0.0104768 | 1.85357 | 7.69037 | 1.04438 | 0.000536986 | 1.76303e-05 | 2.65932e-06 | 3(Loss) | true |
| Glaze | 2534.5 | 0.0580226 | 1026ms | 7932 | 2560 | 7677.42 | 2984.63 | 0.0143464 | 2.0443 | 8.07527 | 1.55648 | 0.00199996 | 1.74826e-05 | 6.35283e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2400.76 | 0.0402333 | 1045.21ms | 7932 | 320 | 514.268 | 3150.9 | 0.0491173 | 2.17344 | 8.79488 | 1.42234 | 0.000852559 | 1.41831e-05 | 2.75782e-06 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 24848.3 | 0.0609344 | 756.314ms | 9249 | 1280 | 59.8868 | 354.975 | 0.192284 | 0.228508 | 0.701481 | 0.0864958 | 0.00010812 | 8.70026e-06 | 1.26703e-06 | 1(Win) | true |
| Glaze | 3357.71 | 0.334246 | 990.338ms | 9249 | 2560 | 197368 | 2626.95 | 0.337505 | 1.54915 | 3.78917 | 0.623635 | 0.000330779 | 3.95313e-05 | 1.21635e-05 | 2(Loss) | true |
| simdjson (reflection) | 499.951 | 0.052586 | 2500.76ms | 9249 | 4890 | 420905 | 17642.8 | 0.00894094 | 10.2124 | 40.7913 | 8.29095 | 0.0163497 | 9.01662e-05 | 4.2253e-05 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 27090.7 | 0.175186 | 752.048ms | 9249 | 2560 | 832.886 | 325.593 | 0.285027 | 0.209433 | 0.666342 | 0.0780625 | 0.000108204 | 1.76117e-05 | 3.67438e-06 | 1(Win) | true |
| Glaze | 3798.38 | 0.225525 | 958.277ms | 9249 | 4890 | 134120 | 2322.19 | 0.268674 | 1.3669 | 3.52752 | 0.565359 | 0.000376142 | 1.43718e-05 | 5.46127e-06 | 2(Loss) | true |
| simdjson (reflection) | 502.553 | 0.0519176 | 2490.31ms | 9249 | 4890 | 406035 | 17551.4 | 0.0549768 | 10.1608 | 40.8212 | 8.29874 | 0.0158815 | 9.92756e-05 | 5.38609e-05 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 768.503 | 0.16747 | 1301.77ms | 4604 | 160 | 14647.8 | 5713.34 | 0.0063444 | 6.74323 | 24.9957 | 5.34492 | 0.00518435 | 9.50261e-05 | 4.88705e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 677.006 | 0.0914216 | 1381.14ms | 4604 | 640 | 22499 | 6485.49 | 0.0105995 | 7.64155 | 29.2016 | 5.83189 | 0.00629106 | 4.37799e-05 | 1.83265e-05 | 2(Loss) | true |
| simdjson (reflection) | 672.231 | 0.054028 | 1381.38ms | 4604 | 2560 | 31879.5 | 6531.56 | 0.0173885 | 7.63276 | 27.7733 | 5.3054 | 0.00611747 | 8.60325e-05 | 3.19016e-05 | 3(Loss) | true |
| Glaze | 642.778 | 0.0878125 | 1403.81ms | 4604 | 640 | 23027.3 | 6830.85 | 0.0161975 | 7.95712 | 33.2513 | 6.7904 | 0.00496341 | 6.41426e-05 | 1.66296e-05 | 4(Loss) | true |
| simdjson (ondemand) | 505.138 | 0.115064 | 1605.08ms | 4604 | 320 | 32009.5 | 8692.11 | 0.168395 | 10.2337 | 36.6399 | 7.37685 | 0.00616176 | 9.29898e-05 | 3.93679e-05 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 943.18 | 0.116192 | 1285.42ms | 4604 | 40 | 1170.28 | 4655.23 | 0.0667263 | 5.51127 | 20.7743 | 4.38423 | 0.00421373 | 0.000195482 | 0.000119461 | 1(Win) | true |
| Jsonifier (two-stage) | 783.884 | 0.109617 | 1376.72ms | 4604 | 30 | 1130.94 | 5601.23 | 0.0214193 | 6.62272 | 24.977 | 4.86903 | 0.0055821 | 7.96409e-05 | 0 | 2(Loss) | true |
| simdjson (reflection) | 743.63 | 0.0492667 | 1404.55ms | 4604 | 2560 | 21662.3 | 5904.44 | 0.0332597 | 6.92132 | 25.7966 | 4.8182 | 0.00437366 | 0.00014729 | 6.99969e-05 | 3(Loss) | true |
| Glaze | 739.782 | 0.0761532 | 1399.45ms | 4604 | 640 | 13074.3 | 5935.15 | 0.0883517 | 6.87574 | 28.7777 | 5.76244 | 0.0052132 | 4.7513e-05 | 6.4482e-06 | 4(Loss) | true |
| simdjson (ondemand) | 554.874 | 0.217591 | 1623.02ms | 4604 | 40 | 11858.3 | 7913 | 0.0720853 | 9.32814 | 33.3968 | 6.62899 | 0.00778128 | 8.14509e-05 | 4.34405e-05 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2278.81 | 0.175214 | 929.042ms | 4918 | 640 | 8322.97 | 2058.17 | 0.0512177 | 2.30502 | 7.049 | 1.10126 | 0.000337408 | 5.62347e-05 | 1.27084e-05 | 1(Win) | true |
| simdjson (reflection) | 1770.21 | 0.330369 | 983.447ms | 4918 | 80 | 6129.37 | 2649.5 | 0.0509271 | 2.95445 | 9.70862 | 0.821675 | 0.000790464 | 5.08337e-05 | 0 | 2(Loss) | true |
| Glaze | 1229.64 | 0.209324 | 1086.51ms | 4604 | 320 | 17877.4 | 3570.73 | 0.00647668 | 4.2349 | 12.7735 | 1.08666 | 0.000460876 | 8.82385e-05 | 4.07255e-05 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2305.54 | 0.0826939 | 925.144ms | 4918 | 4890 | 13838.5 | 2034.3 | 0.00447503 | 2.26399 | 6.92965 | 1.07218 | 0.000333777 | 7.05226e-05 | 3.04378e-05 | 1(Win) | true |
| simdjson (reflection) | 1945.7 | 0.0718638 | 958.532ms | 4918 | 2560 | 7682.21 | 2410.53 | 0.0759291 | 2.67152 | 9.58662 | 0.794226 | 0.000670448 | 5.8141e-05 | 2.78791e-05 | 2(Loss) | true |
| Glaze | 1284.85 | 0.115298 | 1067.28ms | 4604 | 4890 | 75914 | 3417.31 | 0.0900898 | 4.03492 | 12.2183 | 0.967203 | 0.000547759 | 0.000100295 | 5.16133e-05 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2456.24 | 0.0283779 | 1432.97ms | 18245 | 4890 | 19761.2 | 7083.9 | 0.173959 | 2.09387 | 8.6134 | 1.59807 | 0.00115111 | 1.36407e-05 | 5.36887e-06 | 1(Win) | true |
| simdjson (reflection) | 2391.53 | 0.0879119 | 1467.27ms | 18245 | 80 | 3272.8 | 7275.57 | 0.00824609 | 2.16636 | 8.63781 | 1.5169 | 0.000927651 | 1.78131e-05 | 4.79583e-06 | 2(Loss) | true |
| Jsonifier | 2121.62 | 0.0903408 | 1543.76ms | 18245 | 40 | 2195.74 | 8201.17 | 0.0236811 | 2.44013 | 8.8103 | 1.96731 | 0.00160044 | 3.4256e-05 | 2.60345e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1861.24 | 0.0383968 | 1666.61ms | 18245 | 2560 | 32984.7 | 9348.47 | 0.0438725 | 2.76023 | 10.4827 | 1.95922 | 0.00151788 | 2.55207e-05 | 1.26961e-05 | 4(Loss) | true |
| Glaze | 1812.9 | 0.0465178 | 1690.18ms | 18245 | 1280 | 25514.5 | 9597.75 | 0.19441 | 2.83409 | 12.295 | 2.43694 | 0.00312808 | 1.974e-05 | 6.63709e-06 | 5(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2764.5 | 0.0426782 | 1454.45ms | 18245 | 2560 | 18471.6 | 6294 | 0.0955416 | 1.85235 | 7.1812 | 1.27235 | 0.00148547 | 2.02967e-05 | 5.22403e-06 | 1(Win) | true |
| simdjson (reflection) | 2673.13 | 0.0317434 | 1470.92ms | 18245 | 4890 | 20876.8 | 6509.15 | 0.0751899 | 1.92592 | 7.61255 | 1.27049 | 0.000788843 | 3.1989e-05 | 1.51987e-05 | 2(Loss) | true |
| Jsonifier | 2442.92 | 0.038472 | 1530.07ms | 18245 | 4890 | 36717.1 | 7122.54 | 0.0230617 | 2.10934 | 7.36503 | 1.63661 | 0.00190757 | 4.27044e-05 | 2.54433e-05 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2028.99 | 0.0343015 | 1681.62ms | 18245 | 4890 | 42311.8 | 8575.58 | 0.101165 | 2.54161 | 9.47935 | 1.71637 | 0.00189186 | 3.95436e-05 | 1.75189e-05 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 2027.15 | 0.0359064 | 1666.99ms | 18245 | 2560 | 24316.3 | 8583.36 | 0.00465541 | 2.54296 | 10.8343 | 2.09542 | 0.00329467 | 1.78987e-05 | 5.90915e-06 | 4(Tie) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10136.4 | 0.0991048 | 961.614ms | 24893 | 2560 | 13791.6 | 2342.03 | 0.0777965 | 0.51429 | 1.50098 | 0.216406 | 7.63581e-05 | 1.78106e-05 | 6.4024e-06 | 1(Win) | true |
| Glaze | 3538.26 | 0.0811662 | 1390.61ms | 24579 | 4890 | 141387 | 6624.84 | 0.0750334 | 1.45769 | 3.92229 | 0.474714 | 0.000283556 | 2.28635e-05 | 7.42982e-06 | 2(Loss) | true |
| simdjson (reflection) | 540.016 | 0.216307 | 5148.76ms | 24893 | 1280 | 1.15742e+07 | 43961.3 | 0.114171 | 9.39588 | 35.5943 | 5.71133 | 0.0074179 | 0.000167341 | 9.92059e-05 | 3(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10221.8 | 0.069147 | 957.46ms | 24893 | 4890 | 12611.3 | 2322.48 | 0.192863 | 0.509381 | 1.48251 | 0.212028 | 7.36485e-05 | 1.31031e-05 | 5.71772e-06 | 1(Win) | true |
| Glaze | 3766.86 | 0.0924768 | 1350.77ms | 24579 | 4890 | 161936 | 6222.78 | 0.319345 | 1.35945 | 3.77273 | 0.441597 | 0.000259919 | 1.71393e-05 | 5.55781e-06 | 2(Loss) | true |
| simdjson (reflection) | 536.011 | 0.112527 | 5170.32ms | 24893 | 4890 | 1.21459e+07 | 44289.8 | 0.188885 | 9.46296 | 35.5984 | 5.71235 | 0.00822505 | 0.00014724 | 9.8984e-05 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 837.371 | 0.108493 | 1252.87ms | 4604 | 320 | 10355.9 | 5243.46 | 0.154359 | 6.1928 | 23.3864 | 5.01933 | 0.0066559 | 3.80104e-05 | 7.46633e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 693.958 | 0.0656695 | 1354.54ms | 4604 | 4890 | 84419.1 | 6327.06 | 0.0366582 | 7.40025 | 28.5111 | 5.6414 | 0.00659953 | 0.000126546 | 7.56433e-05 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 665.619 | 0.0587798 | 1390.56ms | 4604 | 1280 | 19243.6 | 6596.44 | 0.204742 | 7.77853 | 27.982 | 5.37011 | 0.00520913 | 0.000104868 | 4.53071e-05 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 664.823 | 0.0320821 | 1389.49ms | 4604 | 4890 | 21953 | 6604.34 | 0.202469 | 7.71908 | 32.1764 | 6.55995 | 0.00663036 | 0.000154485 | 5.81872e-05 | 3(Tie) | true |
| simdjson (ondemand) | 524.668 | 0.0344869 | 1566.57ms | 4604 | 2560 | 21323 | 8368.56 | 0.0969722 | 9.83565 | 35.4386 | 7.1173 | 0.00801579 | 0.000159763 | 8.64567e-05 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1010.73 | 0.0526451 | 1247.79ms | 4604 | 4890 | 25575.5 | 4344.1 | 0.0823486 | 5.12566 | 19.1796 | 4.06299 | 0.00551552 | 0.000140893 | 7.04464e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 811.908 | 0.0940455 | 1353.85ms | 4604 | 1280 | 33108.8 | 5407.9 | 0.0719926 | 6.34683 | 24.3017 | 4.68332 | 0.0051869 | 0.000126588 | 5.9561e-05 | 2(Loss) | true |
| Glaze | 764.548 | 0.0417299 | 1382.07ms | 4604 | 2560 | 14702.7 | 5742.9 | 0.0623509 | 6.74797 | 28.0198 | 5.6073 | 0.00625229 | 9.562e-05 | 4.07255e-05 | 3(Loss) | true |
| simdjson (reflection) | 745.672 | 0.154507 | 1405.53ms | 4604 | 30 | 2483.1 | 5888.27 | 0.267914 | 6.95828 | 26.0452 | 4.89444 | 0.00257023 | 0.000202722 | 0.000123081 | 4(Loss) | true |
| simdjson (ondemand) | 569.859 | 0.16059 | 1594.47ms | 4604 | 160 | 24495.9 | 7704.91 | 0.0128149 | 9.07174 | 33.56 | 6.66595 | 0.00625136 | 5.15856e-05 | 4.07255e-06 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2435.29 | 0.263491 | 913.366ms | 4918 | 320 | 8240.57 | 1925.92 | 0.056921 | 2.16 | 7.05937 | 1.09902 | 0.000319617 | 6.48129e-05 | 6.98963e-06 | 1(Win) | true |
| simdjson (reflection) | 1845.43 | 0.0491859 | 971.959ms | 4918 | 4890 | 7641.42 | 2541.51 | 0.056142 | 2.82896 | 9.69561 | 0.822489 | 0.000741402 | 0.000114973 | 5.01476e-05 | 2(Loss) | true |
| Glaze | 1224.88 | 0.0684513 | 1085.77ms | 4604 | 2560 | 15413 | 3584.6 | 0.211439 | 4.24787 | 12.7055 | 1.0808 | 0.000657716 | 5.38764e-05 | 2.46898e-05 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2532.84 | 0.0724597 | 903.835ms | 4918 | 4890 | 8803.68 | 1851.74 | 0.0966165 | 2.07098 | 6.9331 | 1.06995 | 0.000327207 | 0.000102333 | 4.94407e-05 | 1(Win) | true |
| simdjson (reflection) | 1915.7 | 0.165429 | 964.236ms | 4918 | 160 | 2624.62 | 2448.28 | 0.196954 | 2.73372 | 9.57361 | 0.795039 | 0.000568066 | 5.84587e-05 | 2.16043e-05 | 2(Loss) | true |
| Glaze | 1317.84 | 0.0467291 | 1054.93ms | 4604 | 4890 | 11853 | 3331.76 | 0.122246 | 3.94339 | 12.2024 | 0.968289 | 0.000831588 | 6.32952e-05 | 3.01152e-05 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2528.74 | 0.0435032 | 1415.13ms | 18245 | 2560 | 22938.3 | 6880.81 | 0.0466073 | 2.03901 | 8.11855 | 1.47668 | 0.00147951 | 2.141e-05 | 9.80577e-06 | 1(Win) | true |
| simdjson (reflection) | 2386 | 0.0464182 | 1459.09ms | 18245 | 2560 | 29333.5 | 7292.46 | 0.106124 | 2.15773 | 8.06879 | 1.38964 | 0.00140381 | 2.43003e-05 | 1.18183e-05 | 2(Loss) | true |
| Jsonifier | 2298.05 | 0.0577747 | 1485.84ms | 18245 | 640 | 12246.8 | 7571.54 | 0.180668 | 2.25192 | 8.20647 | 1.81146 | 0.00205347 | 1.29316e-05 | 5.82351e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1940.78 | 0.0690325 | 1633.63ms | 18245 | 640 | 24514.5 | 8965.37 | 0.214724 | 2.66356 | 9.88731 | 1.81574 | 0.00201888 | 2.57776e-05 | 1.34455e-05 | 4(Loss) | true |
| Glaze | 1860.95 | 0.0447213 | 1670.24ms | 18245 | 2560 | 44759.9 | 9349.96 | 0.168704 | 2.77706 | 11.7867 | 2.31263 | 0.00371611 | 4.68664e-05 | 2.40434e-05 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2931.42 | 0.0545581 | 1416.38ms | 18245 | 1280 | 13423.3 | 5935.62 | 0.10182 | 1.76627 | 7.05755 | 1.2353 | 0.00122705 | 2.65912e-05 | 8.99219e-06 | 1(Win) | true |
| simdjson (reflection) | 2673.51 | 0.0864126 | 1479.99ms | 18245 | 640 | 20242.2 | 6508.21 | 0.206391 | 1.93709 | 7.55252 | 1.26331 | 0.000842782 | 2.34653e-05 | 8.30707e-06 | 2(Loss) | true |
| Jsonifier | 2583.31 | 0.0438756 | 1490.68ms | 18245 | 4890 | 42706.2 | 6735.47 | 0.178416 | 1.99584 | 7.14662 | 1.57051 | 0.00188751 | 4.02049e-05 | 2.06236e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2089.28 | 0.0285501 | 1657.45ms | 18245 | 4890 | 27645.2 | 8328.14 | 0.200582 | 2.46478 | 9.49014 | 1.71868 | 0.00130532 | 2.71918e-05 | 1.04239e-05 | 4(Loss) | true |
| Glaze | 2053.1 | 0.0433186 | 1659.23ms | 18245 | 2560 | 34503.1 | 8474.9 | 0.167877 | 2.49093 | 10.7721 | 2.08139 | 0.00318912 | 2.59489e-05 | 1.1176e-05 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10192.3 | 0.0738755 | 959.214ms | 24893 | 4890 | 14478.4 | 2329.19 | 0.236741 | 0.515073 | 1.5052 | 0.215683 | 7.01407e-05 | 2.17454e-05 | 8.41228e-06 | 1(Win) | true |
| Glaze | 3539.28 | 0.139945 | 1395ms | 24579 | 1280 | 109958 | 6622.92 | 0.155491 | 1.46227 | 3.91814 | 0.477684 | 0.000352721 | 1.84672e-05 | 4.67243e-06 | 2(Loss) | true |
| simdjson (reflection) | 552.703 | 0.155712 | 5020.95ms | 24893 | 2560 | 1.14512e+07 | 42952.2 | 0.00400775 | 9.22319 | 35.5749 | 5.7104 | 0.00765324 | 0.000163606 | 9.67893e-05 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10322 | 0.285092 | 956.135ms | 24893 | 320 | 13757.6 | 2299.92 | 0.0736982 | 0.507969 | 1.48652 | 0.211305 | 7.11796e-05 | 1.75752e-05 | 8.28546e-06 | 1(Win) | true |
| Glaze | 3858.49 | 0.0987507 | 1335.86ms | 24579 | 4890 | 175988 | 6075.01 | 0.0344964 | 1.34017 | 3.76179 | 0.442166 | 0.000359236 | 2.61916e-05 | 1.27963e-05 | 2(Loss) | true |
| simdjson (reflection) | 545.701 | 0.227165 | 5057.09ms | 24893 | 1280 | 1.25008e+07 | 43503.3 | 0.0283033 | 9.3684 | 35.583 | 5.71235 | 0.0091727 | 0.00010407 | 5.95674e-05 | 3(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2153.36 | 0.0472829 | 942.244ms | 5094 | 4890 | 5564.16 | 2256.01 | 0.0482607 | 2.43162 | 11.0563 | 2.0055 | 0.00158268 | 3.64517e-05 | 1.46128e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1470.21 | 0.0916503 | 1053.89ms | 5094 | 640 | 5869.55 | 3304.3 | 0.0615582 | 3.54342 | 15.9751 | 2.62525 | 0.00224498 | 3.06733e-05 | 8.2818e-06 | 2(Loss) | true |
| simdjson (reflection) | 1259.46 | 0.0714024 | 1113.13ms | 5094 | 2560 | 19418.4 | 3857.21 | 0.0129712 | 4.08479 | 15.8854 | 2.58129 | 0.00354507 | 6.06565e-05 | 2.69925e-05 | 3(Loss) | true |
| Glaze | 1237.58 | 0.132678 | 1113.5ms | 5094 | 640 | 17360 | 3925.42 | 0.117683 | 4.19603 | 17.3769 | 3.30899 | 0.00593928 | 5.27581e-05 | 8.89527e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1048.74 | 0.057324 | 1190.17ms | 5094 | 2560 | 18050.7 | 4632.23 | 0.238759 | 4.90417 | 17.3318 | 2.89713 | 0.00468014 | 8.77258e-05 | 4.83872e-05 | 5(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2843.62 | 0.0498918 | 941.8ms | 5094 | 4890 | 3552.58 | 1708.39 | 0.0694993 | 1.84796 | 8.59403 | 1.44857 | 0.00123326 | 3.09117e-05 | 8.75162e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1788.08 | 0.047152 | 1048.11ms | 5094 | 4890 | 8025.11 | 2716.88 | 0.11115 | 2.91443 | 13.5124 | 2.06792 | 0.00198285 | 6.79255e-05 | 2.40469e-05 | 2(Loss) | true |
| Glaze | 1569.12 | 0.0690426 | 1081.7ms | 5094 | 2560 | 11697.2 | 3096.01 | 0.0145117 | 3.31001 | 14.1883 | 2.60738 | 0.00473635 | 3.46609e-05 | 1.13491e-05 | 3(Loss) | true |
| simdjson (reflection) | 1473.61 | 0.0832694 | 1125.06ms | 5094 | 80 | 602.855 | 3296.68 | 0.0310823 | 3.54007 | 14.9639 | 2.35041 | 0.00232872 | 3.6808e-05 | 4.90773e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1298.63 | 0.127744 | 1156.63ms | 5094 | 30 | 685.085 | 3740.87 | 0.201862 | 4.01119 | 14.6425 | 2.30644 | 0.00355974 | 0.000104698 | 7.19801e-05 | 5(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12718.9 | 0.136285 | 755.484ms | 5094 | 320 | 86.7094 | 381.953 | 0.144605 | 0.447727 | 1.70554 | 0.232234 | 0.000196923 | 1.90175e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 8489.72 | 0.230541 | 775.224ms | 5094 | 4890 | 8510.11 | 572.223 | 0.36605 | 0.646992 | 2.4097 | 0.344916 | 0.000197032 | 4.05465e-05 | 1.73828e-05 | 2(Loss) | true |
| Glaze | 4355.5 | 0.0889057 | 835.057ms | 5094 | 2560 | 2517.34 | 1115.38 | 0.343303 | 1.21907 | 5.15234 | 0.827444 | 0.000197 | 5.43685e-05 | 1.2346e-05 | 3(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14231.6 | 0.144509 | 748.738ms | 5094 | 320 | 77.8655 | 341.353 | 0.0540422 | 0.4031 | 1.58854 | 0.205929 | 0.000196309 | 1.41097e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 9293.96 | 0.221727 | 771.727ms | 5094 | 1280 | 1719.35 | 522.707 | 0.348968 | 0.593345 | 2.29054 | 0.318218 | 0.000196923 | 2.03978e-05 | 6.74814e-06 | 2(Loss) | true |
| Glaze | 4846.26 | 0.598931 | 821.609ms | 5094 | 40 | 1441.84 | 1002.42 | 0.262553 | 1.10642 | 4.69925 | 0.724382 | 0.000250294 | 3.92619e-05 | 2.94464e-05 | 3(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2697.71 | 0.0499387 | 1005.67ms | 8051 | 4890 | 9878.5 | 2846.13 | 0.209169 | 1.91132 | 8.52341 | 1.55409 | 0.00196734 | 5.09533e-05 | 2.97693e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2135.05 | 0.0735509 | 1080.47ms | 8051 | 1280 | 8955.05 | 3596.18 | 0.185523 | 2.39222 | 10.9299 | 1.74289 | 0.00156541 | 4.00765e-05 | 1.99898e-05 | 2(Loss) | true |
| simdjson (reflection) | 1964.2 | 0.0962339 | 1118.22ms | 8051 | 1280 | 18113.1 | 3908.98 | 0.000939335 | 2.62537 | 10.5417 | 1.6475 | 0.00190873 | 3.66802e-05 | 1.42645e-05 | 3(Loss) | true |
| Glaze | 1639.33 | 0.0985869 | 1194.09ms | 8051 | 320 | 6822.73 | 4683.65 | 0.0302339 | 3.16709 | 13.5701 | 2.60688 | 0.00363387 | 3.6098e-05 | 8.53931e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1594.03 | 0.058006 | 1212.89ms | 8051 | 2560 | 19984.6 | 4816.75 | 0.0472492 | 3.18888 | 11.4982 | 1.85579 | 0.00298667 | 6.322e-05 | 3.31869e-05 | 5(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3379.36 | 0.0710528 | 1003.16ms | 8051 | 2560 | 6671.67 | 2272.04 | 0.0721229 | 1.53279 | 6.96522 | 1.20159 | 0.00185264 | 2.76557e-05 | 4.99744e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2570.28 | 0.161214 | 1080.68ms | 8051 | 30 | 695.771 | 2987.23 | 0.0557619 | 1.99598 | 9.37176 | 1.39026 | 0.00145324 | 4.5543e-05 | 2.07014e-05 | 2(Loss) | true |
| simdjson (reflection) | 2214.84 | 0.0594456 | 1142.04ms | 8051 | 2560 | 10871.6 | 3466.63 | 0.0503771 | 2.33512 | 10.0158 | 1.51261 | 0.00133999 | 3.58554e-05 | 1.12564e-05 | 3(Loss) | true |
| Glaze | 1992.03 | 0.184363 | 1166.02ms | 8051 | 30 | 1514.86 | 3854.37 | 0.20712 | 2.61429 | 11.5516 | 2.16271 | 0.00348611 | 8.28054e-06 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1935.45 | 0.044698 | 1180.19ms | 8051 | 4890 | 15375.3 | 3967.06 | 0.149132 | 2.65203 | 9.83356 | 1.48938 | 0.00237657 | 4.60002e-05 | 2.093e-05 | 5(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 21959.3 | 0.202777 | 761.796ms | 9255 | 160 | 106.285 | 401.938 | 0.0186561 | 0.257536 | 0.987034 | 0.127715 | 0.00010805 | 1.21556e-05 | 5.40249e-06 | 1(Win) | true |
| Glaze | 4390.82 | 0.114031 | 926.838ms | 9255 | 2560 | 13450.9 | 2010.16 | 0.39856 | 1.19054 | 4.81297 | 0.814263 | 0.000141857 | 3.89148e-05 | 1.26199e-05 | 2(Loss) | true |
| simdjson (reflection) | 525.743 | 0.131289 | 2415.51ms | 9255 | 2560 | 1.24367e+06 | 16788.1 | 0.120081 | 9.65041 | 38.1081 | 7.29694 | 0.0162736 | 7.55926e-05 | 2.84475e-05 | 3(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 25454 | 0.174785 | 752.239ms | 9255 | 640 | 235.088 | 346.753 | 0.0171202 | 0.224708 | 0.92523 | 0.113344 | 0.00010805 | 9.45435e-06 | 4.72717e-06 | 1(Win) | true |
| Glaze | 5391 | 0.0586609 | 883.301ms | 9255 | 4890 | 4510.47 | 1637.22 | 0.050865 | 0.971125 | 4.47315 | 0.737007 | 0.000176282 | 1.61743e-05 | 3.95519e-06 | 2(Loss) | true |
| simdjson (reflection) | 524.951 | 0.127069 | 2419.34ms | 9255 | 2560 | 1.16852e+06 | 16813.5 | 0.179932 | 9.68228 | 38.1136 | 7.29851 | 0.0163638 | 0.000165367 | 9.45857e-05 | 3(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 5943.46 | 0.108177 | 762.295ms | 2889 | 160 | 40.2351 | 463.562 | 0.576408 | 0.939276 | 3.76566 | 0.525095 | 0.000346141 | 1.08169e-05 | 0 | 1(Win) | true |
| Jsonifier | 5871.28 | 0.160597 | 761.874ms | 2889 | 2560 | 1453.93 | 469.262 | 0.305263 | 0.952075 | 3.76566 | 0.525095 | 0.000348304 | 6.07098e-05 | 3.96169e-05 | 2(Loss) | true |
| simdjson (ondemand) | 5577.54 | 0.283293 | 763.675ms | 2889 | 40 | 78.3327 | 493.975 | 0.00168702 | 0.995682 | 3.89789 | 0.417792 | 0.000908619 | 0.000103842 | 0.000103842 | 3(Loss) | true |
| simdjson (reflection) | 5512.64 | 0.119645 | 759.523ms | 2889 | 320 | 114.423 | 499.791 | 0.0331279 | 1.02473 | 3.87643 | 0.42333 | 0.000358039 | 2.81239e-05 | 9.7352e-06 | 4(Loss) | true |
| Glaze | 3162.45 | 0.0831454 | 802.525ms | 2889 | 160 | 83.9546 | 871.212 | 0.0114769 | 1.70138 | 7.24922 | 1.24264 | 0.000354794 | 8.65351e-06 | 0 | 5(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6269.98 | 0.110198 | 758.85ms | 2889 | 320 | 75.0346 | 439.422 | 0.195953 | 0.895612 | 3.63101 | 0.492904 | 0.000346141 | 1.62253e-05 | 3.24507e-06 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6268.15 | 0.174351 | 760.749ms | 2889 | 80 | 46.9848 | 439.55 | 0.13669 | 0.896331 | 3.63101 | 0.492904 | 0.000346141 | 4.32676e-06 | 0 | 1(Tie) | true |
| simdjson (ondemand) | 5884.9 | 0.144475 | 760.624ms | 2889 | 160 | 73.2019 | 468.175 | 0.462422 | 0.976395 | 3.82381 | 0.400831 | 0.000982174 | 6.49013e-06 | 0 | 3(Loss) | true |
| simdjson (reflection) | 5636.59 | 0.233239 | 763.18ms | 2889 | 30 | 38.9931 | 488.8 | 0.0817661 | 0.986027 | 3.81343 | 0.407061 | 0.000369217 | 5.76901e-05 | 0 | 4(Loss) | true |
| Glaze | 3187.8 | 0.0657427 | 799.677ms | 2889 | 320 | 103.314 | 864.284 | 0.0966327 | 1.69238 | 7.17965 | 1.22603 | 0.000348304 | 1.18986e-05 | 0 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 6682.17 | 0.222445 | 771.701ms | 3808 | 40 | 58.4609 | 543.475 | 0.0076673 | 0.826215 | 3.26891 | 0.408876 | 0.000262605 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 6631.38 | 0.131357 | 770.61ms | 3808 | 80 | 41.3986 | 547.638 | 0.0296641 | 0.831782 | 3.30882 | 0.332458 | 0.000636817 | 3.28256e-06 | 0 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 6615.07 | 0.116179 | 770.421ms | 3808 | 80 | 32.5441 | 548.987 | 0.331247 | 0.819141 | 3.26891 | 0.408876 | 0.000262605 | 3.28256e-06 | 0 | 2(Tie) | true |
| simdjson (reflection) | 6583.67 | 0.0782793 | 769.825ms | 3808 | 320 | 59.6627 | 551.606 | 0.127871 | 0.837241 | 3.29254 | 0.33666 | 0.000269991 | 8.20641e-06 | 8.20641e-07 | 4(Loss) | true |
| Glaze | 3557.97 | 0.0582454 | 817.19ms | 3808 | 4890 | 1728.31 | 1020.69 | 0.00956627 | 1.50453 | 6.58515 | 1.20747 | 0.000278769 | 2.27698e-05 | 1.13849e-05 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 6972.76 | 0.043578 | 766.184ms | 3808 | 2560 | 131.874 | 520.825 | 0.269453 | 0.795387 | 3.16675 | 0.384454 | 0.000264349 | 1.60025e-05 | 7.38577e-06 | 1(Win) | true |
| Jsonifier | 6950.41 | 0.146795 | 768.513ms | 3808 | 80 | 47.0633 | 522.5 | 0.254233 | 0.797157 | 3.16675 | 0.384454 | 0.000265888 | 1.31303e-05 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 6843.88 | 0.233618 | 768.137ms | 3808 | 30 | 46.1023 | 530.633 | 0.277165 | 0.810049 | 3.25263 | 0.31959 | 0.000752801 | 3.5014e-05 | 0 | 3(Loss) | true |
| simdjson (reflection) | 6748.13 | 0.137903 | 768.642ms | 3808 | 80 | 44.0619 | 538.163 | 0.0162617 | 0.818445 | 3.24475 | 0.324317 | 0.000275735 | 0 | 0 | 4(Loss) | true |
| Glaze | 3561.65 | 0.0352346 | 817.855ms | 3808 | 1280 | 165.212 | 1019.64 | 0.156062 | 1.50428 | 6.53151 | 1.19433 | 0.000444172 | 8.00125e-06 | 2.66708e-06 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2789.88 | 0.197702 | 818.223ms | 2889 | 160 | 609.909 | 987.556 | 0.105802 | 1.93777 | 5.91866 | 0.998269 | 0.000694444 | 6.05746e-05 | 4.11042e-05 | 1(Win) | true |
| Glaze | 2380.46 | 0.0425521 | 832.84ms | 2889 | 640 | 155.238 | 1157.41 | 0.031445 | 2.23875 | 8.89131 | 1.55313 | 0.000347763 | 2.48789e-05 | 5.40845e-07 | 2(Loss) | true |
| Jsonifier (two-stage) | 2110.61 | 0.0691856 | 850.17ms | 2889 | 80 | 65.253 | 1305.39 | 0.123374 | 2.51672 | 8.36864 | 1.22776 | 0.000350467 | 8.65351e-05 | 1.7307e-05 | 3(Loss) | true |
| simdjson (reflection) | 1983.74 | 0.0774148 | 859.74ms | 2889 | 4890 | 5653.03 | 1388.87 | 0.0955872 | 2.65077 | 9.21461 | 1.30045 | 0.000353502 | 0.000141571 | 7.38999e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1389.32 | 0.0404984 | 917.729ms | 2889 | 4890 | 3154.08 | 1983.1 | 0.0136243 | 3.78253 | 11.9979 | 2.40879 | 0.000348901 | 6.66798e-05 | 2.15895e-05 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3078.38 | 0.169187 | 814.64ms | 2889 | 4890 | 11212.2 | 895.005 | 0.210013 | 1.74265 | 5.35038 | 0.850831 | 0.000696103 | 5.16733e-05 | 2.4067e-05 | 1(Win) | true |
| Glaze | 2599.11 | 0.0943036 | 829.101ms | 2889 | 160 | 159.891 | 1060.04 | 0.17833 | 2.05605 | 8.32399 | 1.40222 | 0.000346141 | 4.54309e-05 | 8.65351e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2317.99 | 0.106643 | 842.594ms | 2889 | 1280 | 2056.6 | 1188.6 | 0.0377424 | 2.29203 | 7.80097 | 1.07823 | 0.000350467 | 3.1369e-05 | 5.40845e-06 | 3(Loss) | true |
| simdjson (reflection) | 2182.78 | 0.117558 | 851.249ms | 2889 | 640 | 1409.16 | 1262.23 | 0.071128 | 2.42229 | 8.66944 | 1.15853 | 0.000352631 | 4.38084e-05 | 9.19436e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1457.69 | 0.114246 | 919.173ms | 2889 | 640 | 2984.22 | 1890.09 | 0.387639 | 3.61036 | 11.5839 | 2.3008 | 0.000351008 | 7.73408e-05 | 2.4338e-05 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8457.52 | 0.162584 | 750.112ms | 2963 | 320 | 94.4237 | 334.109 | 0.0589601 | 0.681076 | 1.54337 | 0.238947 | 0.000337496 | 1.26561e-05 | 1.05467e-06 | 1(Win) | true |
| simdjson (reflection) | 7110.45 | 0.0561624 | 756.225ms | 2963 | 640 | 31.8817 | 397.406 | 0.308083 | 0.798125 | 1.85251 | 0.282821 | 0.000337496 | 2.47848e-05 | 1.05467e-06 | 2(Loss) | true |
| Glaze | 5694.66 | 0.215932 | 769.137ms | 2963 | 4890 | 5613.99 | 496.209 | 1.27263 | 0.970689 | 2.95849 | 0.455282 | 0.000339842 | 3.76836e-05 | 9.86951e-06 | 3(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9921.18 | 0.299694 | 744.465ms | 2963 | 160 | 116.577 | 284.819 | 0.350128 | 0.59233 | 1.38778 | 0.202497 | 0.000337496 | 2.10935e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 8133.96 | 0.103991 | 747.421ms | 2963 | 40 | 5.22051 | 347.4 | 0.298335 | 0.705636 | 1.68579 | 0.244347 | 0.000337496 | 1.68748e-05 | 0 | 2(Loss) | true |
| Glaze | 5986.89 | 0.683255 | 763.278ms | 2963 | 160 | 1663.97 | 471.988 | 0.250964 | 0.933726 | 2.53156 | 0.36517 | 0.000337496 | 1.89841e-05 | 2.10935e-06 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3056.46 | 0.0826853 | 840.643ms | 3808 | 160 | 154.43 | 1188.17 | 0.496713 | 1.74294 | 5.27363 | 0.889181 | 0.000262605 | 1.64128e-05 | 0 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 2541.53 | 0.0738754 | 860.242ms | 3808 | 4890 | 5448.93 | 1428.9 | 0.167237 | 2.08335 | 7.34244 | 1.0021 | 0.000272164 | 6.89003e-05 | 3.0503e-05 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2540.78 | 0.0361651 | 861.707ms | 3808 | 4890 | 1306.62 | 1429.32 | 0.076106 | 2.08149 | 6.90573 | 0.972689 | 0.00105273 | 3.63566e-05 | 1.07405e-05 | 2(Tie) | true |
| Glaze | 2378.69 | 0.0588737 | 867.402ms | 3808 | 2560 | 2068.24 | 1526.72 | 0.0286389 | 2.22051 | 8.4073 | 1.52153 | 0.000332462 | 4.81101e-05 | 2.40037e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1772.24 | 0.0829357 | 921.914ms | 3808 | 160 | 462.116 | 2049.15 | 0.00122 | 2.96668 | 9.45404 | 1.84296 | 0.000262605 | 7.87815e-05 | 1.96954e-05 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3390.91 | 0.0993329 | 832.081ms | 3808 | 2560 | 2897.26 | 1070.98 | 0.318129 | 1.56972 | 4.84297 | 0.777312 | 0.000264964 | 6.57538e-05 | 3.55953e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2821.89 | 0.0942107 | 851.856ms | 3808 | 4890 | 7188.23 | 1286.93 | 0.206309 | 1.88095 | 6.47505 | 0.859244 | 0.000265559 | 7.14243e-05 | 3.69473e-05 | 2(Loss) | true |
| simdjson (reflection) | 2761.71 | 0.194741 | 855.335ms | 3808 | 320 | 2098.48 | 1314.98 | 0.254929 | 1.9236 | 6.92883 | 0.894433 | 0.00026917 | 6.15481e-05 | 2.70811e-05 | 3(Loss) | true |
| Glaze | 2546.9 | 0.037881 | 865.63ms | 3808 | 4890 | 1426.66 | 1425.88 | 0.0557386 | 2.07488 | 8.01129 | 1.41439 | 0.000264431 | 4.02231e-05 | 1.93329e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1857.34 | 0.119404 | 922.483ms | 3808 | 1280 | 6976.81 | 1955.27 | 0.05641 | 2.82701 | 9.13997 | 1.76103 | 0.000268144 | 4.49301e-05 | 9.64253e-06 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11919.2 | 0.182026 | 750.565ms | 4300 | 160 | 62.7522 | 344.05 | 0 | 0.482275 | 1.10372 | 0.163721 | 0.000232558 | 1.88953e-05 | 7.26744e-06 | 1(Win) | true |
| Glaze | 3444.94 | 0.405991 | 841.065ms | 4300 | 320 | 7474.07 | 1190.38 | 0.429989 | 1.54537 | 3.58302 | 0.601628 | 0.000232558 | 4.86919e-05 | 7.26744e-07 | 2(Loss) | true |
| simdjson (reflection) | 525.157 | 0.0635798 | 1508.45ms | 4300 | 4890 | 120533 | 7808.71 | 0.0372412 | 9.83811 | 34.1151 | 7.53628 | 0.00983336 | 0.000184667 | 7.79474e-05 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13459.6 | 0.32851 | 745.717ms | 4300 | 40 | 40.0712 | 304.675 | 0.18292 | 0.432122 | 1.00349 | 0.139535 | 0.000232558 | 1.16279e-05 | 0 | 1(Win) | true |
| Glaze | 4048.26 | 0.240521 | 820.62ms | 4300 | 4890 | 29027.8 | 1012.98 | 0.307262 | 1.32233 | 3.03169 | 0.477221 | 0.000234128 | 5.0887e-05 | 3.15784e-05 | 2(Loss) | true |
| simdjson (reflection) | 522.497 | 0.0869872 | 1512.45ms | 4300 | 2560 | 119322 | 7848.46 | 0.0122222 | 9.871 | 34.1249 | 7.53861 | 0.0102487 | 0.000158249 | 7.71257e-05 | 3(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12894.2 | 0.0153286 | 4171.84ms | 466906 | 4890 | 137020 | 34533 | 0.224636 | 0.39264 | 2.01051 | 0.0761824 | 6.22687e-06 | 6.4e-05 | 4.72063e-06 | 1(Win) | true |
| simdjson (ondemand) | 9496.17 | 0.0320668 | 5442.04ms | 466906 | 1280 | 289390 | 46890.1 | 0.0801918 | 0.540206 | 2.07168 | 0.0435892 | 7.91229e-05 | 0.000572643 | 1.14082e-05 | 2(Loss) | true |
| Glaze | 2450.23 | 0.0400184 | 9624.91ms | 466906 | 640 | 3.38491e+06 | 181729 | 0.140682 | 2.07658 | 8.75457 | 1.96145 | 0.00242472 | 0.000748471 | 2.78161e-05 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12949.3 | 0.0297743 | 4177.56ms | 466906 | 2560 | 268343 | 34386.1 | 0.00194032 | 0.392219 | 2.00934 | 0.0759169 | 6.56081e-06 | 0.000109489 | 5.12516e-06 | 1(Win) | true |
| simdjson (ondemand) | 9499.91 | 0.0284791 | 5406.94ms | 466906 | 2560 | 456156 | 46871.6 | 0.18803 | 0.5362 | 2.07055 | 0.0433279 | 7.82612e-05 | 0.000498346 | 7.99729e-06 | 2(Loss) | true |
| Glaze | 2451.83 | 0.108436 | 9624.29ms | 466906 | 1280 | 4.96401e+07 | 181610 | 0.161223 | 2.07618 | 8.7534 | 1.96118 | 0.00245048 | 0.000904599 | 7.03551e-05 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4400.91 | 0.179746 | 8194.23ms | 699405 | 40 | 2.96862e+06 | 151561 | 0.0438906 | 1.16987 | 4.78342 | 1.21772 | 0.00266605 | 0.00110655 | 6.93447e-06 | 1(Win) | true |
| Glaze | 3158.14 | 0.0369734 | 5579.82ms | 699405 | 1280 | 7.80523e+06 | 211202 | 0.300973 | 1.61164 | 6.28763 | 1.35583 | 0.00204635 | 0.00104794 | 2.74809e-05 | 2(Loss) | true |
| simdjson (ondemand) | 2454.2 | 0.0891329 | 7819.09ms | 767297 | 1280 | 9.04051e+07 | 298163 | 0.0769934 | 2.05852 | 8.02276 | 1.07886 | 0.00375294 | 0.101354 | 0.000114707 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4382.16 | 0.0454349 | 8194.59ms | 699405 | 1280 | 6.12166e+06 | 152209 | 0.257665 | 1.1648 | 4.78292 | 1.21761 | 0.00262994 | 0.00115501 | 1.74724e-05 | 1(Win) | true |
| Glaze | 3170.94 | 0.106419 | 5567.14ms | 699405 | 160 | 8.01757e+06 | 210349 | 0.0115922 | 1.60612 | 6.28688 | 1.35566 | 0.00197845 | 0.000984221 | 2.69783e-05 | 2(Loss) | true |
| simdjson (ondemand) | 2459.53 | 0.0901297 | 7802.06ms | 767297 | 1280 | 9.20386e+07 | 297517 | 0.0747126 | 2.04978 | 8.02334 | 1.07902 | 0.0038652 | 0.0947756 | 0.00013095 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2770.01 | 0.319086 | 5779.53ms | 631514 | 40 | 1.92522e+07 | 217422 | 0.196542 | 1.8215 | 8.29542 | 1.35795 | 0.0101523 | 9.26345e-06 | 7.75913e-06 | 1(Win) | true |
| Glaze | 2179.39 | 0.0630501 | 7235.14ms | 631514 | 1280 | 3.88577e+07 | 276343 | 0.118323 | 2.31241 | 9.80782 | 1.64384 | 0.00943469 | 6.72738e-06 | 4.94595e-06 | 2(Loss) | true |
